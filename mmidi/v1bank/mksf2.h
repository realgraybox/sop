/*
 * mksf2.h - the mmidi v1 General MIDI bank as an in-memory .sf2
 *
 * Copyright (C) 2026 M. Glargaard, aka graybox. zlib license, see LICENSE.
 *
 * Builds the same bank as the mksf2 tool - all waves synthesized from the
 * tables in gm_tables.h, no recorded samples - and returns it as the bytes
 * of a SoundFont 2 file, so a program can use it as its built-in bank
 * without embedding an .sf2 (e.g. with mmidi v2's mm_load_bank_mem()).
 *
 * Compile mksf2.c with -DMKSF2_NO_MAIN and gm_tables.h on the include path.
 * The fitted families are chosen with the same MM_FIT_* switches as the
 * tool (see gm_tables.h); by default all are fitted.
 */
#ifndef MKSF2_H
#define MKSF2_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * rate:  sample rate of the waves, 8000-96000 (the tool's default is 44100)
 * split: 1 = band-limited versions for high notes (as the tool), 0 = not
 * size:  receives the size of the result in bytes
 * Returns the .sf2 file contents (free() them when done), or NULL. Takes
 * about 0.2 s and about 1.5 MB of memory while it runs on a 2 GHz PC.
 * Not thread-safe: it uses static working memory.
 */
unsigned char *mksf2_bank(int rate, int split, size_t *size);

#ifdef __cplusplus
}
#endif

#endif
