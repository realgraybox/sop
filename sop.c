/*
 * Copyright (C) M. Glargaard, aka graybox
 *
 * This software is provided "as-is", without any express or implied
 * warranty. In no event will the authors be held liable for any damages
 * arising from the use of this software.
 *
 * Permission is granted to anyone to use this software for any purpose,
 * including commercial applications, and to alter it and redistribute it
 * freely, subject to the following restrictions:
 *
 * 1. The origin of this software must not be misrepresented; you must not
 *    claim that you wrote the original software. If you use this software
 *    in a product, an acknowledgment in the product documentation would
 *    be appreciated but is not required.
 *
 * 2. Altered source versions must be plainly marked as such, and must not
 *    be misrepresented as being the original software.
 *
 * 3. This notice may not be removed or altered from any source distribution.
 */

/*
 * sop.c - small MIDI player for the command line
 *
 *   sop [-r N] [-s POS] [bank.sf2] file.mid
 *
 *   -r N    play N times, gapless; 0: until stopped
 *   -s POS  start at POS: seconds, m:ss or h:mm:ss (first time only)
 *
 * mmidi (v2) reads the song and plays it through a SoundFont 2 bank: the one
 * given, or the built-in General MIDI bank, which mmidi v1's generator makes
 * in memory at start-up. audio/ sends the sound to PulseAudio/PipeWire, OSS
 * or ALSA.
 */

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio.h"
#include "mksf2.h"
#include "mmidi.h"

#define SAMPLE_RATE 48000
#define BLOCK       1024        /* frames per audio write */

static volatile sig_atomic_t stop;

static void on_signal(int sig) {
    stop = 1;
    signal(sig, SIG_DFL);       /* a second Ctrl-C kills the program */
}

static int usage(void) {
    fprintf(stderr,
            "usage: sop [-r N] [-s POS] [bank.sf2] file.mid\n"
            "  -r N    play N times, gapless; 0: until stopped\n"
            "  -s POS  start at POS: seconds, m:ss or h:mm:ss\n");
    return 2;
}

/* "90", "1:30", "1:02:03", also with decimals, in seconds; -1 = not a time */
static double parse_time(const char *s) {
    double t = 0;
    int fields = 0;

    for (;;) {
        char *end;
        double v;

        if (*s < '0' || *s > '9')
            return -1;
        v = strtod(s, &end);
        t = t * 60 + v;
        if (*end == '\0')
            return t < 1e6 ? t : -1;
        if (*end != ':' || ++fields > 2)
            return -1;
        s = end + 1;
    }
}

/* the built-in bank: mmidi v1's instruments, made as an .sf2 in memory */
static int load_builtin_bank(mm_synth *s) {
    size_t size = 0;
    unsigned char *sf2 = mksf2_bank(44100, 1, &size);
    int r = sf2 ? mm_load_bank_mem(s, sf2, size) : -1;

    free(sf2);                  /* mmidi has copied the samples */
    return r;
}

static const char *backend_name(void) {
    switch (audio_get_backend()) {
    case AUDIO_BACKEND_PULSE:    return "PulseAudio/PipeWire";
    case AUDIO_BACKEND_OSS:      return "OSS";
    case AUDIO_BACKEND_TINYALSA: return "ALSA";
    default:                     return "audio";
    }
}

static int play(mm_synth *s, const char *bank, const char *song, long repeat, double start) {
    static short buf[BLOCK * 2];        /* stereo, interleaved */
    struct sigaction sa;
    int r, n, rc = 0;

    r = bank ? mm_load_bank(s, bank) : load_builtin_bank(s);
    if (r < 0) {
        if (!bank)
            fprintf(stderr, "sop: cannot make the built-in bank (out of memory?)\n");
        else if (r == -2)
            fprintf(stderr, "sop: %s: .sfm banks are not supported, only .sf2\n", bank);
        else
            fprintf(stderr, "sop: %s: cannot open or not a usable .sf2 bank\n", bank);
        return 1;
    }
    if (mm_load_file(s, song) < 0) {
        fprintf(stderr, "sop: %s: cannot open or not a usable MIDI file\n", song);
        return 1;
    }
    if (start > 0) {
        mm_skip(s, (long)(start * SAMPLE_RATE + 0.5));
        if (mm_ended(s)) {
            fprintf(stderr, "sop: %s: the song is over before the start position\n", song);
            return 1;
        }
    }
    mm_set_loop(s, repeat != 1);

    /* no SA_RESTART, so that a blocked write returns */
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_signal;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

    if (audio_init(SAMPLE_RATE, 2) < 0) {
        fprintf(stderr, "sop: no audio output\n");
        return 1;
    }
    printf("Playing via %s... Press Ctrl+C to stop.\n", backend_name());
    fflush(stdout);

    /* mm_render returns no more frames once the song and its tail are over */
    while (!stop && (n = mm_render(s, buf, BLOCK)) > 0) {
        if (audio_write(buf, n) < 0) {
            if (!stop) {
                fprintf(stderr, "sop: audio output failed\n");
                rc = 1;
            }
            break;
        }
        /* the last time through: let the song end, with its tail */
        if (repeat > 1 && mm_passes(s) >= repeat - 1)
            mm_set_loop(s, 0);
    }
    if (stop)
        audio_drop();           /* stopped: silent at once */
    else
        audio_close();          /* over: play out what is buffered */
    return rc;
}

int main(int argc, char **argv) {
    const char *file[2] = {NULL, NULL};
    long repeat = 1;
    double start = 0;
    int i, files = 0, rc;
    mm_synth *s;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-r") == 0 && i + 1 < argc) {
            char *end;

            repeat = strtol(argv[++i], &end, 10);
            if (end == argv[i] || *end != '\0' || repeat < 0)
                return usage();
        } else if (strcmp(argv[i], "-s") == 0 && i + 1 < argc) {
            start = parse_time(argv[++i]);
            if (start < 0)
                return usage();
        } else if (argv[i][0] != '-' && files < 2) {
            file[files++] = argv[i];
        } else {
            return usage();
        }
    }
    if (files == 0)
        return usage();

    s = mm_create(SAMPLE_RATE);
    if (!s) {
        fprintf(stderr, "sop: out of memory\n");
        return 1;
    }
    rc = play(s, files == 2 ? file[0] : NULL, file[files - 1], repeat, start);
    mm_free(s);
    return rc;
}
