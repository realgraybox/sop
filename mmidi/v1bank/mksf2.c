/* zlib License
 * 
 * Copyright (c) 2026 M.Glargaard aka realgraybox
 * 
 * This software is provided 'as-is', without any express or implied
 * warranty. In no event will the authors be held liable for any damages
 * arising from the use of this software.
 * 
 * Permission is granted to anyone to use this software for any purpose,
 * including commercial applications, and to alter it and redistribute it
 * freely, subject to the following restrictions:
 * 
 * 1. The origin of this software must not be misrepresented; you must not
 *    claim that you wrote the original software. If you use this software
 *    in a product, an acknowledgment in the product documentation would be
 *    appreciated but is not required.
 * 2. Altered source versions must be plainly marked as such, and must not be
 *    misrepresented as being the original software.
 * 3. This notice may not be removed or altered from any source distribution.
 */
 
/*
 * mksf2.c - generate a minimal General MIDI SoundFont (.sf2) from code.
 *
 * All waveforms are synthesized (additive single cycles + filtered noise);
 * the instrument/preset structure follows "HuaJi Minimum" (public domain):
 * 10 instruments covering the 128 GM programs plus a drum kit.
 *
 * Tonal waves are built band-limited in several versions; zones are split
 * automatically by key so that high notes use versions with fewer harmonics
 * (no aliasing), which the single-cycle samples of the original lacked.
 *
 * Build: cc -O2 -o mksf2 mksf2.c -lm
 * Use:   ./mksf2 [-r samplerate] [-n] out.sf2      (-n: no band-limit split)
 *
 * As a library (a program's built-in bank, made at start-up instead of
 * embedding an .sf2): compile with -DMKSF2_NO_MAIN and call mksf2_bank()
 * from mksf2.h. gm_tables.h must be on the include path.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#define GM_WANT_LOOPS
#include "gm_tables.h"
#include "mksf2.h"

/* ---------- growable byte buffer ---------- */
typedef struct { uint8_t *p; size_t n, cap; } Buf;
static void put(Buf *b, const void *d, size_t n) {
    if (b->n + n > b->cap) {
        b->cap = (b->n + n) * 2 + 256;
        b->p = realloc(b->p, b->cap);
        if (!b->p) { perror("realloc"); exit(1); }
    }
    memcpy(b->p + b->n, d, n);
    b->n += n;
}
static void u8(Buf *b, int v) { uint8_t x = v; put(b, &x, 1); }
static void u16(Buf *b, int v) { u8(b, v & 255); u8(b, (v >> 8) & 255); }
static void u32(Buf *b, uint32_t v) { u16(b, v & 0xffff); u16(b, v >> 16); }
static void name20(Buf *b, const char *s) {
    char t[20] = {0};
    memcpy(t, s, strlen(s) < 19 ? strlen(s) : 19);
    put(b, t, 20);
}
static void bfree(Buf *b) { free(b->p); b->p = NULL; b->n = b->cap = 0; }
static void chunk(Buf *out, const char *id, const Buf *body) {
    put(out, id, 4);
    u32(out, body->n);
    put(out, body->p, body->n);
    if (body->n & 1) u8(out, 0);
}
static void zstr(Buf *b, const char *s) {   /* even-padded zero-terminated */
    put(b, s, strlen(s) + 1);
    if ((strlen(s) + 1) & 1) u8(b, 0);
}

/* ---------- sample synthesis ---------- */
typedef struct {
    char name[20];
    uint32_t start, end, lstart, lend, rate;
    int root, corr;
} SampleHdr;

static Buf smpl;          /* 16-bit sample pool */
static SampleHdr shdr[1024];
static int nsamples;
static int variant[NWAVES][NBANDS];   /* sample index for wave & band */

static void add_sample(const char *name, const int16_t *d, int len, int ls, int le,
                       int rate, int corr) {
    if (nsamples >= (int)(sizeof shdr / sizeof *shdr)) { fprintf(stderr, "mksf2: too many samples\n"); exit(1); }
    SampleHdr *h = &shdr[nsamples++];
    uint32_t base = smpl.n / 2;
    snprintf(h->name, 20, "%s", name);
    h->start = base; h->end = base + len;
    h->lstart = base + ls; h->lend = base + le;
    h->rate = rate; h->root = 60; h->corr = corr;
    put(&smpl, d, len * 2);
    for (int i = 0; i < 46; i++) u16(&smpl, 0);   /* required zero padding */
}

static float clamp16(double v) { return v > 32767 ? 32767 : v < -32768 ? -32768 : (float)v; }

static void make_tonal(int w, int fs, int split) {
    const WaveDef wdv = gm_wave(w), *wd = &wdv;
    const double f60 = 261.6255653;
    int L = (int)gm_round(fs / f60);
    int corr = (int)gm_round(1200 * log(f60 * L / fs) / M_LN2);
    int A = wd->atk_cycles, len = (A + 1) * L + 8;
    double *x = calloc(len, sizeof *x);
    int16_t *s = malloc(len * sizeof *s);
    double scale = 0;
    int prev_h = -1, prev_idx = -1;

    for (int b = 0; b < NBANDS; b++) {
        if (!gm_band_used(w, b)) { variant[w][b] = -1; continue; }   /* no zone plays it */
        int nh = gm_band_harmonics(w, b, fs);
        if (!split) { nh = (int)(0.45 * fs / f60); if (nh > wd->nharm) nh = wd->nharm; }
        if (nh == prev_h) { variant[w][b] = prev_idx; continue; }
        for (int i = 0; i < len; i++)
            x[i] = gm_wave_point(w, nh, (double)i / L, i < A * L ? 1 - (double)i / (A * L) : 0);
        if (scale == 0) {         /* level set from the fullest version */
            double e = 0, pk = 0;
            for (int i = A * L; i < (A + 1) * L; i++) e += x[i] * x[i];
            for (int i = 0; i < len; i++) if (fabs(x[i]) > pk) pk = fabs(x[i]);
            scale = wd->rms > 0 ? wd->rms / sqrt(e / L) : -wd->rms;
            if (pk * scale > 32000) scale = 32000 / pk;
        }
        for (int i = 0; i < len; i++) s[i] = (int16_t)gm_round(clamp16(x[i] * scale));
        char nm[20];
        if (wd->name) snprintf(nm, 20, "%s_%d", wd->name, band_top[b]);
        else snprintf(nm, 20, "FIT%d_%d", w - W_FIT0, band_top[b]);
        variant[w][b] = prev_idx = nsamples;
        prev_h = nh;
        add_sample(nm, s, len, A * L, (A + 1) * L, fs, corr);
    }
    free(x); free(s);
}

static void make_noise(void) {
    int16_t s[GM_NOISE_LEN];
    gm_make_noise(s);
    add_sample("NOISE", s, GM_NOISE_LEN, GM_NOISE_LS, GM_NOISE_LE, GM_NOISE_RATE, 0);
    for (int b = 0; b < NBANDS; b++) variant[W_NOISE][b] = nsamples - 1;
}

/* the fitted noise colours that some zone uses, one looped sample each */
static void make_colours(void) {
    static int16_t s[GM_MT_LEN > GM_NZ_LEN ? GM_MT_LEN : GM_NZ_LEN];
    for (int w = W_NZ0; w < W_HISS; w++) {
        int used = 0;
        for (int b = 0; b < NBANDS; b++) used |= gm_band_used(w, b);
        if (!used) continue;
        char nm[20];
        if (w - W_NZ0 < GM_NZ_COUNT)
            snprintf(nm, sizeof nm, "NOISE%d_%d", gm_nz_hp[w - W_NZ0], gm_nz_floor[w - W_NZ0]);
        else snprintf(nm, sizeof nm, "METAL%d", w - W_NZ0 - GM_NZ_COUNT);
        gm_make_colour(w - W_NZ0, s);
        int np, kind = -1; double bw;
        if (w - W_NZ0 >= GM_NZ_COUNT) gm_metal(w - W_NZ0 - GM_NZ_COUNT, &np, &bw, &kind);
        if (kind == 2) add_sample(nm, s, GM_MT_LEN, 0, GM_MT_LOOP, GM_MT_RATE, 0);
        else add_sample(nm, s, GM_NZ_LEN, 0, GM_NZ_LOOP, GM_NZ_RATE, 0);
        for (int b = 0; b < NBANDS; b++) variant[w][b] = nsamples - 1;
    }
}

/* W_HISS: the player makes it while playing; a SoundFont needs a sample, so
   0.5 s of the same white noise at 11.025 kHz (same density below 5 kHz),
   played at a fixed pitch (scale tuning 0, see the zones).  Only written
   when an instrument uses it. */
static void make_hiss(void) {
    enum { R = 11025, N = R / 2 };
    static int16_t s[N];
    int used = 0;
    for (int b = 0; b < NBANDS; b++) used |= gm_band_used(W_HISS, b);
    if (!used) return;
    uint32_t seed = 1;
    double l = GM_HISS_LEVEL * sqrt(R / 44100.0) * 32767 / 2147483648.0;
    for (int i = 0; i < N; i++) { seed = seed * 1664525u + 1013904223u; s[i] = (int16_t)gm_round((int32_t)seed * l); }
    add_sample("HISS", s, N, 0, N, R, 0);
    for (int b = 0; b < NBANDS; b++) variant[W_HISS][b] = nsamples - 1;
}


/* emit one zone: keyRange first, sample/instrument last, as the spec wants;
   a velocity-to-cutoff amount (G_VELFC) becomes a zone modulator:
   note-on velocity, negative, unipolar, linear (0x0102) -> initialFilterFc */
static void emit_zone(Buf *bag, Buf *gen, int *ngen, Buf *mod, int *nmod,
                      const GmZone *z, int kr, int last_op, int last_val) {
    u16(bag, *ngen); u16(bag, *nmod);
    if (kr >= 0) { u16(gen, G_KEYRANGE); u16(gen, kr); (*ngen)++; }
    for (int i = 0; i < z->n; i++) {
        int op = z->g[i].op;
        if (op == G_KEYRANGE || op == G_SAMPLE || op == G_INST) continue;
        if (op == G_VELFC) {
            u16(mod, 0x0102); u16(mod, G_FC); u16(mod, -z->g[i].val & 0xffff);
            u16(mod, 0); u16(mod, 0); (*nmod)++;
            continue;
        }
        u16(gen, op); u16(gen, z->g[i].val & 0xffff); (*ngen)++;
    }
    /* the player's default reverb send, written into every instrument zone
       (no table sets one in a global zone) so other players match it */
    if (last_op == G_SAMPLE && !gm_zone_has(z, G_REVERB)) {
        u16(gen, G_REVERB); u16(gen, GM_REVERB_SEND); (*ngen)++;
    }
    if (last_op >= 0) { u16(gen, last_op); u16(gen, last_val); (*ngen)++; }
}


/* what the last mksf2_bank() made, for mksf2's own report */
static size_t st_points;
static int st_samples, st_inst, st_zones, st_drop_s, st_drop_i;

unsigned char *mksf2_bank(int fs, int split, size_t *size) {
    if (size) *size = 0;
    if (fs < 8000 || fs > 96000) return NULL;
    bfree(&smpl);
    nsamples = 0;

    for (int w = 0; w < W_NOISE; w++) make_tonal(w, fs, split);
    make_noise();
    make_colours();
    make_hiss();

    /* only what the presets use goes into the file: instruments a preset
       names, samples a written instrument zone names (renumbered) */
    static int imap[NINST], smap[1024], sorder[1024];
    int ninst = 0, nused = 0;
    for (int k = 0; k < NINST; k++) imap[k] = -1;
    for (int s = 0; s < nsamples; s++) smap[s] = -1;
    for (int p = 0; p <= 128; p++) {
        const PresetDef *pd = p < 128 ? &gm[p] : NULL;
        if (!pd) { imap[PERC] = 0; continue; }
        if (!pd->def) { imap[pd->inst] = 0; continue; }
        GmZone zs[8]; int nz = gm_parse_zones(pd->def, zs);
        for (int z = 0; z < nz; z++) { int iv; if (gm_zget(&zs[z], G_INST, &iv)) imap[iv] = 0; }
    }
    for (int k = 0; k < NINST; k++) if (!imap[k]) imap[k] = ninst++;

    /* instruments */
    Buf inst = {0}, ibag = {0}, igen = {0}, imod = {0};
    int nbag = 0, ngen = 0, nmod = 0;
    for (int k = 0; k < NINST; k++) {
        if (imap[k] < 0) continue;
        GmZone zs[GM_MAXZONES]; int nz = gm_parse_zones(insts[k].def, zs);
        name20(&inst, insts[k].name); u16(&inst, nbag);
        const GmZone *glob = gm_zone_has(&zs[0], G_SAMPLE) ? NULL : &zs[0];
        int gcoarse = 0, gfine = 0, gscale = 100;
        if (glob) {
            gm_zget(glob, G_COARSE, &gcoarse); gm_zget(glob, G_FINE, &gfine); gm_zget(glob, G_SCALE, &gscale);
            emit_zone(&ibag, &igen, &ngen, &imod, &nmod, glob, -1, -1, 0); nbag++;
        }
        for (int z = glob ? 1 : 0; z < nz; z++) {
            int w = W_NOISE, kr = 127 << 8, coarse = gcoarse, fine = gfine, scale = gscale;
            gm_zget(&zs[z], G_SAMPLE, &w); gm_zget(&zs[z], G_KEYRANGE, &kr);
            gm_zget(&zs[z], G_COARSE, &coarse); gm_zget(&zs[z], G_FINE, &fine); gm_zget(&zs[z], G_SCALE, &scale);
            int lo = kr & 255, hi = kr >> 8, runlo = lo, runb = -1;
            /* split the key range where the band-limited version or the
               drum choke group (SF2 exclusive class) changes */
            int runex = 0;
            for (int key = lo; key <= hi + 1; key++) {
                int b = -1;
                if (key <= hi) b = gm_band_for(60 + (key - 60) * scale / 100.0 + coarse + fine / 100.0);
                int smp = b >= 0 ? variant[w][b] : -1;
                int cur = runb >= 0 ? variant[w][runb] : -1;
                int ex = k == PERC && key <= hi ? gm_drum_excl[key] : 0;
                if (key == lo) { runb = b; runex = ex; continue; }
                if (smp != cur || ex != runex || key > hi) {
                    GmZone zc = zs[z];
                    if (runex) zc.g[zc.n++] = (GmGen){G_EXCL, runex};
                    if (w == W_HISS) zc.g[zc.n++] = (GmGen){G_SCALE, 0};
                    int has_kr = gm_zone_has(&zs[z], G_KEYRANGE) || runlo != lo || key - 1 != hi;
                    if (cur >= 0 && smap[cur] < 0) { smap[cur] = nused; sorder[nused++] = cur; }
                    emit_zone(&ibag, &igen, &ngen, &imod, &nmod, &zc, has_kr ? ((key - 1) << 8 | runlo) : -1,
                              G_SAMPLE, cur >= 0 ? smap[cur] : cur);
                    nbag++;
                    runlo = key; runb = b; runex = ex;
                }
            }
        }
    }
    name20(&inst, "EOI"); u16(&inst, nbag);
    u16(&ibag, ngen); u16(&ibag, nmod);
    u32(&igen, 0);
    for (int i = 0; i < 10; i++) u8(&imod, 0);

    /* presets: GM bank 0 programs 0-127, drum kit at bank 128 */
    Buf phdr = {0}, pbag = {0}, pgen = {0}, pmod = {0};
    nbag = ngen = nmod = 0;
    for (int p = 0; p <= 128; p++) {
        const PresetDef drum = {"Standard Kit", PERC, NULL};
        const PresetDef *pd = p < 128 ? &gm[p] : &drum;
        char nm[20];
        snprintf(nm, 20, "%s", pd->name);
        name20(&phdr, nm);
        u16(&phdr, p < 128 ? p : 0); u16(&phdr, p < 128 ? 0 : 128); u16(&phdr, nbag);
        u32(&phdr, 0); u32(&phdr, 0); u32(&phdr, 0);
        int trim = p < 128 ? GM_DB_TO_ATTEN(gm_vol_db[p]) : 0;
        if (!pd->def) {
            GmZone z = {.n = 0};
            if (trim) z.g[z.n++] = (GmGen){G_ATTEN, trim};
            emit_zone(&pbag, &pgen, &ngen, &pmod, &nmod, &z, -1, G_INST, imap[pd->inst]); nbag++;
        } else {
            GmZone zs[8]; int nz = gm_parse_zones(pd->def, zs);
            int glob = 0;
            if (!gm_zone_has(&zs[0], G_INST)) gm_zget(&zs[0], G_ATTEN, &glob);
            for (int z = 0; z < nz; z++) {
                int iv = 0, kr = -1, has = gm_zget(&zs[z], G_INST, &iv);
                gm_zget(&zs[z], G_KEYRANGE, &kr);
                if (trim && has) {      /* local attenuation replaces the global one, so fold both in */
                    int a = glob, i;
                    gm_zget(&zs[z], G_ATTEN, &a);
                    for (i = 0; i < zs[z].n && zs[z].g[i].op != G_ATTEN; i++) ;
                    if (i == zs[z].n) zs[z].n++;
                    zs[z].g[i] = (GmGen){G_ATTEN, a + trim};
                }
                emit_zone(&pbag, &pgen, &ngen, &pmod, &nmod, &zs[z], kr, has ? G_INST : -1, has ? imap[iv] : 0);
                nbag++;
            }
        }
    }
    name20(&phdr, "EOP"); u16(&phdr, 0); u16(&phdr, 0); u16(&phdr, nbag);
    u32(&phdr, 0); u32(&phdr, 0); u32(&phdr, 0);
    u16(&pbag, ngen); u16(&pbag, nmod);
    u32(&pgen, 0);
    for (int i = 0; i < 10; i++) u8(&pmod, 0);

    /* the used samples, in the order first used, into a new pool */
    Buf pool = {0};
    static SampleHdr used[1024];
    for (int i = 0; i < nused; i++) {
        const SampleHdr *o = &shdr[sorder[i]];
        uint32_t base = pool.n / 2;
        used[i] = *o;
        used[i].start = base; used[i].end = base + (o->end - o->start);
        used[i].lstart = base + (o->lstart - o->start); used[i].lend = base + (o->lend - o->start);
        put(&pool, smpl.p + 2 * o->start, (o->end - o->start + 46) * 2);   /* with its zero padding */
    }
    int dropped_s = nsamples - nused, dropped_i = NINST - ninst;
    bfree(&smpl);
    smpl = pool; nsamples = nused;
    Buf sh = {0};
    for (int i = 0; i <= nsamples; i++) {
        SampleHdr e = {"EOS"};
        const SampleHdr *h = i < nsamples ? &used[i] : &e;
        name20(&sh, h->name);
        u32(&sh, h->start); u32(&sh, h->end); u32(&sh, h->lstart); u32(&sh, h->lend);
        u32(&sh, h->rate); u8(&sh, h->root); u8(&sh, h->corr);
        u16(&sh, 0); u16(&sh, i < nsamples ? 1 : 0);   /* link, mono */
    }

    /* assemble */
    Buf info = {0}, t = {0};
    put(&info, "INFO", 4);
    t.n = 0; u16(&t, 2); u16(&t, 1); chunk(&info, "ifil", &t);
    t.n = 0; zstr(&t, "EMU8000"); chunk(&info, "isng", &t);
    t.n = 0; zstr(&t, GM_FIT_FAMILIES == GM_FIT_NFAM ? "mmidi v1 GM (fitted)" : GM_FIT_FAMILIES ?
                      "mmidi v1 GM (partly fitted)" : "mmidi v1 GM (hand-made)"); chunk(&info, "INAM", &t);
    t.n = 0; zstr(&t, "2026-12-06"); chunk(&info, "ICRD", &t);
    t.n = 0; zstr(&t, "M. Glargaard & Claude"); chunk(&info, "IENG", &t);
    t.n = 0; zstr(&t, "mmidi v1"); chunk(&info, "IPRD", &t);
    t.n = 0; zstr(&t, "Public domain"); chunk(&info, "ICOP", &t);
    t.n = 0; zstr(&t, "General MIDI bank of synthesized waves (no recorded samples), written by mksf2 "
                      "from the mmidi v1 player's tables. The fitted instrument families were matched "
                      "by ear and by measurement to the sound of TimGM6mb (Tim Brechbill), used as the "
                      "reference; the hand-made instruments' preset layout follows HuaJi Minimum. "
                      "Thanks to both for the inspiration."); chunk(&info, "ICMT", &t);
    t.n = 0; zstr(&t, "mksf2"); chunk(&info, "ISFT", &t);

    Buf sdta = {0}; put(&sdta, "sdta", 4); chunk(&sdta, "smpl", &smpl);
    Buf pdta = {0}; put(&pdta, "pdta", 4);
    chunk(&pdta, "phdr", &phdr); chunk(&pdta, "pbag", &pbag);
    chunk(&pdta, "pmod", &pmod); chunk(&pdta, "pgen", &pgen);
    chunk(&pdta, "inst", &inst); chunk(&pdta, "ibag", &ibag);
    chunk(&pdta, "imod", &imod); chunk(&pdta, "igen", &igen);
    chunk(&pdta, "shdr", &sh);

    Buf body = {0};
    put(&body, "sfbk", 4);
    chunk(&body, "LIST", &info); chunk(&body, "LIST", &sdta); chunk(&body, "LIST", &pdta);
    Buf file = {0};
    chunk(&file, "RIFF", &body);

    st_points = smpl.n / 2; st_samples = nsamples; st_inst = ninst; st_zones = nbag;
    st_drop_s = dropped_s; st_drop_i = dropped_i;
    /* everything but the file itself; the sample pool too, it is in the file */
    bfree(&inst); bfree(&ibag); bfree(&igen); bfree(&imod);
    bfree(&phdr); bfree(&pbag); bfree(&pgen); bfree(&pmod);
    bfree(&sh); bfree(&info); bfree(&t); bfree(&sdta); bfree(&pdta); bfree(&body);
    bfree(&smpl);
    nsamples = 0;
    {   /* give back the room the growing buffer kept spare */
        uint8_t *fit = realloc(file.p, file.n);
        if (fit) file.p = fit;
    }
    if (size) *size = file.n;
    return file.p;
}

#ifndef MKSF2_NO_MAIN
int main(int argc, char **argv) {
    int fs = 44100, split = 1;
    const char *out = NULL;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-r") && i + 1 < argc) fs = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-n")) split = 0;
        else out = argv[i];
    }
    if (!out || fs < 8000 || fs > 96000) {
        fprintf(stderr, "usage: %s [-r rate] [-n] out.sf2\n", argv[0]);
        return 1;
    }

    size_t n;
    unsigned char *data = mksf2_bank(fs, split, &n);
    if (!data) { fprintf(stderr, "mksf2: could not build the bank\n"); return 1; }
    FILE *f = fopen(out, "wb");
    if (!f || fwrite(data, 1, n, f) != n || fclose(f)) { perror(out); return 1; }
    printf("%s: %zu bytes, %d samples (%zu sample points), %d instruments, %d preset zones"
           " (unused left out: %d samples, %d instruments)\n",
           out, n, st_samples, st_points, st_inst, st_zones, st_drop_s, st_drop_i);
    free(data);
    return 0;
}
#endif
