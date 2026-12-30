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
 * gm_tables.h - the General MIDI instrument definitions, shared by the
 * soundfont generator (mksf2.c) and the embedded player (mmidi.c).
 *
 * Instruments and presets use SF2 generator semantics.  Layout after the
 * public-domain "HuaJi Minimum" bank; all waveforms are synthesized here.
 * Internal header: include it in one .c file only.
 */
#ifndef GM_TABLES_H
#define GM_TABLES_H
#include <math.h>
#include <stdint.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#ifndef M_LN2
#define M_LN2 0.69314718055994530942
#endif

/* round to nearest; plain C89 math, so old libms (uClibc) need no lrint/lround */
static long gm_round(double x) { return (long)floor(x + 0.5); }

/* ---------- SF2 generator operators used ---------- */
enum {
    G_MODLFO_PITCH = 5, G_VIBLFO_PITCH = 6, G_MODENV_PITCH = 7,
    G_FC = 8, G_Q = 9, G_MODLFO_FC = 10, G_MODENV_FC = 11, G_MODLFO_VOL = 13,
    G_CHORUS = 15, G_REVERB = 16, G_PAN = 17,
    G_MODLFO_DELAY = 21, G_MODLFO_FREQ = 22, G_VIBLFO_DELAY = 23, G_VIBLFO_FREQ = 24,
    G_MODENV_DELAY = 25, G_MODENV_ATK = 26, G_MODENV_HOLD = 27, G_MODENV_DEC = 28,
    G_MODENV_SUS = 29, G_MODENV_REL = 30,
    G_DLYV = 33, G_ATKV = 34, G_HOLDV = 35, G_DECV = 36, G_SUSV = 37, G_RELV = 38,
    G_INST = 41, G_KEYRANGE = 43, G_VELRANGE = 44, G_ATTEN = 48,
    G_COARSE = 51, G_FINE = 52, G_SAMPLE = 53, G_MODE = 54,
    G_SCALE = 56, G_EXCL = 57, G_ROOT = 58,
    /* not an SF2 generator: velocity-to-cutoff amount in cents (the cutoff
       at velocity 0 is this much lower, at 127 unchanged).  mksf2 writes it
       as a zone modulator: note-on velocity, negative linear -> cutoff. */
    G_VELFC = 59
};

/* table helpers: arrays of int, pairs (op,value); Z starts a zone, END ends */
#define Z    -1
#define END  -2
#define KR(lo,hi) G_KEYRANGE, ((hi) << 8 | (lo))
#define W(w)      G_SAMPLE, (w)
#define I(i)      G_INST, (i)
#define DECV  G_DECV
#define ATKV  G_ATKV
#define SUSV  G_SUSV
#define RELV  G_RELV
#define ATTEN G_ATTEN
#define COARSE G_COARSE
#define FINE  G_FINE
#define FC    G_FC
#define VIB   G_VIBLFO_PITCH
#define MLV   G_MODLFO_VOL
#define LOOP  G_MODE, 1
#define RESO  G_Q
#define VELFC G_VELFC
/* modulation envelope: times in timecents, sustain in 0.1 % below the peak,
   amounts to pitch and filter cutoff in cents */
#define MEATK G_MODENV_ATK
#define MEDEC G_MODENV_DEC
#define MESUS G_MODENV_SUS
#define MEREL G_MODENV_REL
#define MEFC  G_MODENV_FC
#define MEPITCH G_MODENV_PITCH
#define VIBDLY G_VIBLFO_DELAY
#define VIBFREQ G_VIBLFO_FREQ

/* ---------- waveforms ---------- */
/*<fit-switches>*/
/* Fitted instrument families: 1 = instruments fitted to TimGM6mb, 0 = the
   hand-made instruments.  Choose with -DMM_FIT_<FAMILY>=0 or 1; with
   -DMM_FIT_NONE every family not named is 0.  Written by mkbank.py. */
#ifdef MM_FIT_NONE
#define MM_FIT_DEFAULT 0
#else
#define MM_FIT_DEFAULT 1
#endif
#ifndef MM_FIT_PIANO
#define MM_FIT_PIANO MM_FIT_DEFAULT   /* Acoustic, bright, electric grand and honky-tonk piano */
#endif
#ifndef MM_FIT_GUITAR
#define MM_FIT_GUITAR MM_FIT_DEFAULT   /* Nylon, steel, jazz, clean, muted, overdriven and distortion guitar, banjo, shamisen, koto */
#endif
#ifndef MM_FIT_BASS
#define MM_FIT_BASS MM_FIT_DEFAULT   /* The eight GM basses */
#endif
#ifndef MM_FIT_STRINGS
#define MM_FIT_STRINGS MM_FIT_DEFAULT   /* Violin to contrabass, tremolo, pizzicato, harp, timpani, ensembles, choir aahs, orchestra hit and synth strings */
#endif
#ifndef MM_FIT_BRASS
#define MM_FIT_BRASS MM_FIT_DEFAULT   /* Trumpet, trombone, tuba, muted trumpet, French horn, brass section, synth brass */
#endif
#ifndef MM_FIT_REED
#define MM_FIT_REED MM_FIT_DEFAULT   /* Soprano, alto, tenor and baritone sax, oboe, English horn, bassoon, clarinet, bagpipe */
#endif
#ifndef MM_FIT_PIPE
#define MM_FIT_PIPE MM_FIT_DEFAULT   /* Piccolo, flute, recorder, pan flute, bottle, shakuhachi, whistle, ocarina */
#endif
#ifndef MM_FIT_ORGAN
#define MM_FIT_ORGAN MM_FIT_DEFAULT   /* drawbar, percussive, rock, church and reed organ, accordion, harmonica, bandoneon */
#endif
#ifndef MM_FIT_LEAD
#define MM_FIT_LEAD MM_FIT_DEFAULT   /* square, saw, calliope, chiff, charang, voice, fifths and bass+lead */
#endif
#ifndef MM_FIT_CHROM
#define MM_FIT_CHROM MM_FIT_DEFAULT   /* celesta, glockenspiel, music box, vibraphone, marimba, xylophone, tubular bells, dulcimer */
#endif
#ifndef MM_FIT_PADS
#define MM_FIT_PADS MM_FIT_DEFAULT   /* new age (fantasia), warm, polysynth, choir (space voice), bowed, metallic, halo and sweep pad, brightness */
#endif
#ifndef MM_FIT_PERC
#define MM_FIT_PERC MM_FIT_DEFAULT   /* tinkle bell, agogo, steel drums, woodblock, taiko, melodic tom, synth drum (the reverse cymbal is in DRUMS) */
#endif
#ifndef MM_FIT_SFX
#define MM_FIT_SFX MM_FIT_DEFAULT   /* fret noise, breath noise, seashore, bird, telephone, helicopter, applause, gunshot */
#endif
#ifndef MM_FIT_DRUMS
#define MM_FIT_DRUMS MM_FIT_DEFAULT   /* the core of the drum kit (channel 10): kicks, snares, hi-hats, toms, crashes, ride, splash, cowbell, cabasa */
#endif
#ifndef MM_FIT_DRUMS2
#define MM_FIT_DRUMS2 MM_FIT_DEFAULT   /* the rest of the fitted drum kit: china, ride bell, tambourine, maracas, shaker */
#endif
#define GM_FIT_NFAM 15   /* families */
#define GM_FIT_FAMILIES ((MM_FIT_PIANO != 0) + (MM_FIT_GUITAR != 0) + (MM_FIT_BASS != 0) + (MM_FIT_STRINGS != 0) + (MM_FIT_BRASS != 0) + (MM_FIT_REED != 0) + (MM_FIT_PIPE != 0) + (MM_FIT_ORGAN != 0) + (MM_FIT_LEAD != 0) + (MM_FIT_CHROM != 0) + (MM_FIT_PADS != 0) + (MM_FIT_PERC != 0) + (MM_FIT_SFX != 0) + (MM_FIT_DRUMS != 0) + (MM_FIT_DRUMS2 != 0))   /* how many are fitted */
/*</fit-switches>*/

enum { W_OBOE, W_SAW, W_PIANO, W_FLUTE,
/*<fit-wave-enum>*/
#if MM_FIT_PIANO
       W_GRAND_0, W_GRAND_0X, W_GRAND_39, W_GRAND_39X, W_GRAND_45, W_GRAND_45X, W_GRAND_52, W_GRAND_52X, W_GRAND_58, W_GRAND_58X, W_GRAND_65, W_GRAND_65X, W_GRAND_70, W_GRAND_70X, W_GRAND_81, W_GRAND_81X, W_GRAND_87, W_GRAND_87X, W_EPIANO1_0, W_EPIANO1_0B, W_EPIANO1_42, W_EPIANO1_52, W_EPIANO1_57, W_EPIANO1_62, W_EPIANO1_62B, W_EPIANO1_66, W_EPIANO1_69, W_EPIANO1_71, W_EPIANO1_91, W_EPIANO1_92, W_EPIANO2_0, W_EPIANO2_54, W_EPIANO2_64, W_EPIANO2_70, W_EPIANO2_79, W_EPIANO2_95, W_HARPSI_0, W_HARPSI_48, W_HARPSI_56, W_HARPSI_68, W_HARPSI_81, W_HARPSI_94, W_CLAVI_0, W_CLAVI_36, W_CLAVI_42, W_CLAVI_49, W_CLAVI_56, W_CLAVI_60, W_CLAVI_67, W_CLAVI_86,
#endif
#if MM_FIT_GUITAR
       W_NYLON_0, W_NYLON_54, W_NYLON_57, W_NYLON_63, W_NYLON_66, W_NYLON_70, W_NYLON_75, W_NYLON_98, W_CLEAN_0, W_CLEAN_48, W_CLEAN_60, W_CLEAN_64, W_CLEAN_69, W_CLEAN_94, W_OVERDRIVE_0, W_OVERDRIVE_45, W_OVERDRIVE_50, W_OVERDRIVE_55, W_OVERDRIVE_59, W_OVERDRIVE_64, W_OVERDRIVE_69, W_OVERDRIVE_75, W_OVERDRIVE_75B, W_OVERDRIVE_93, W_OVERDRIVE_94, W_DISTORT_0, W_DISTORT_43, W_DISTORT_48, W_DISTORT_53, W_DISTORT_57, W_DISTORT_62, W_DISTORT_67, W_SHAMISEN_0, W_SHAMISEN_0X, W_SHAMISEN_56, W_SHAMISEN_56X, W_SHAMISEN_60, W_SHAMISEN_60X, W_SHAMISEN_68, W_SHAMISEN_68X, W_SHAMISEN_92, W_SHAMISEN_101, W_KOTO_0, W_KOTO_0X, W_KOTO_59, W_KOTO_59X, W_KOTO_65, W_KOTO_65X, W_KOTO_97,
#endif
#if MM_FIT_BASS
       W_FINGER_0, W_FINGER_66, W_FINGER_88,
#endif
#if MM_FIT_STRINGS
       W_VIOLIN_0, W_VIOLIN_61, W_VIOLIN_67, W_VIOLIN_71, W_VIOLIN_76, W_VIOLIN_81, W_VIOLIN_86, W_VIOLIN_97, W_ENS_0, W_ENS_68, W_ENS_80, W_CELLOLOW_0, W_TIMPANI_0, W_TIMPANI_0P0, W_TIMPANI_0P1, W_TIMPANI_0P2, W_TIMPANI_0X, W_TIMPANI_0S0, W_TIMPANI_0S1, W_CHOIR_12, W_CHOIR_43, W_CHOIR_50, W_CHOIR_56, W_CHOIR_62, W_CHOIR_70, W_CHOIR_80, W_CHOIR_0, W_CHOIR_53, W_CHOIR_59, W_CHOIR_63, W_CHOIR_66, W_CHOIR_70B, W_CHOIR_74, W_CHOIR_97, W_ORCHHIT_0, W_ORCHHIT_0X,
#endif
#if MM_FIT_BRASS
       W_TROMBONE_0, W_TROMBONE_55, W_TROMBONE_60, W_TROMBONE_65, W_TROMBONE_70, W_TROMBONE_96, W_TRUMPET_12, W_TRUMPET_57, W_TRUMPET_64, W_TRUMPET_68, W_TRUMPET_72, W_TRUMPET_76, W_TRUMPET_82,
#endif
#if MM_FIT_REED
       W_TENORSAX_0, W_TENORSAX_50, W_TENORSAX_54, W_TENORSAX_60, W_TENORSAX_65, W_TENORSAX_70, W_TENORSAX_83, W_CLARINET_0, W_CLARINET_59, W_CLARINET_64, W_CLARINET_69, W_CLARINET_73, W_CLARINET_76, W_CLARINET_80, W_CLARINET_97, W_BARILOW_0, W_BAGPIPE_0, W_BAGPIPE_58, W_BAGPIPE_87, W_BAGPIPE_103, W_BAGPIPE_0B, W_BAGPIPE_58B, W_BAGPIPE_87B, W_BAGPIPE_103B,
#endif
#if MM_FIT_PIPE
       W_FLUTE_0, W_FLUTE_61, W_FLUTE_66, W_FLUTE_69, W_FLUTE_72, W_FLUTE_77, W_FLUTE_81, W_FLUTE_85, W_FLUTE_90, W_FLUTE_95, W_TWHISTLE_0, W_TWHISTLE_102,
#endif
#if MM_FIT_ORGAN
       W_DRAWBAR_0, W_DRAWBAR_92, W_DRAWBAR_105, W_PERCORG_0, W_PERCORG_81, W_ROCKORG_0, W_ROCKORG_0B, W_ROCKORG_59, W_ROCKORG_67, W_ROCKORG_77, W_ROCKORG_86, W_CHURCH_0, W_CHURCH_57, W_CHURCH_69, W_CHURCH_81, W_CHURCH_95, W_REEDORG_0, W_REEDORG_0B, W_REEDORG_56, W_REEDORG_59, W_REEDORG_61, W_REEDORG_62, W_REEDORG_68, W_REEDORG_69, W_REEDORG_73, W_REEDORG_74, W_REEDORG_77, W_REEDORG_80, W_REEDORG_81, W_REEDORG_85, W_REEDORG_99, W_REEDORG_106, W_ACCORD_0, W_HARMON_0, W_HARMON_60, W_HARMON_65, W_HARMON_71, W_HARMON_74, W_HARMON_91,
#endif
#if MM_FIT_LEAD
       W_SQUARE_0, W_SQUARE_55, W_SQUARE_67, W_SQUARE_79, W_SQUARE_91, W_SQUARE_103, W_SAWLEAD_0, W_SAWLEAD_42, W_SAWLEAD_55, W_SAWLEAD_67, W_SAWLEAD_79, W_SAWLEAD_91, W_SAWLEAD_101, W_CALLIOPE_0, W_CALLIOPE_77, W_CALLIOPE_98, W_CALLIOPE_0B, W_CALLIOPE_60, W_CALLIOPE_74, W_CALLIOPE_94, W_CHIFF_0, W_CHIFF_69, W_CHIFF_93, W_CHARANG_0, W_CHARANG_43, W_CHARANG_48, W_CHARANG_53, W_CHARANG_57, W_CHARANG_62, W_CHARANG_67, W_CHARANG_73, W_CHARANG_97, W_CHARANG_0B, W_CHARANG_48B, W_CHARANG_58, W_CHARANG_72, W_CHARANG_80, W_CHARANG_94, W_VOXLEAD_0, W_VOXLEAD_95, W_BASSLEAD_0, W_BASSLEAD_43, W_BASSLEAD_55, W_BASSLEAD_66, W_BASSLEAD_82,
#endif
#if MM_FIT_CHROM
       W_CELESTA_0, W_CELESTA_0P0, W_CELESTA_0X, W_CELESTA_0Y, W_CELESTA_0S0, W_CELESTA_0S1, W_CELESTA_97, W_GLOCK_0, W_GLOCK_0P0, W_GLOCK_0P1, W_GLOCK_0P2, W_GLOCK_0X, W_GLOCK_0Y, W_GLOCK_0S0, W_GLOCK_0S1, W_GLOCK_0S2, W_GLOCK_0S3, W_GLOCK_96, W_GLOCK_96P0, W_GLOCK_96P1, W_MUSICBOX_12, W_VIBRA_0, W_VIBRA_0X, W_VIBRA_0Y, W_VIBRA_70, W_VIBRA_70X, W_VIBRA_70Y, W_VIBRA_91, W_MARIMBA_0, W_MARIMBA_0X, W_MARIMBA_0Y, W_MARIMBA_55, W_MARIMBA_55X, W_MARIMBA_55Y, W_MARIMBA_90, W_XYLO_0, W_XYLO_0X, W_XYLO_0Y, W_XYLO_88, W_TUBEBELL_0, W_TUBEBELL_0P0, W_TUBEBELL_0P1, W_TUBEBELL_0P2, W_TUBEBELL_0X, W_TUBEBELL_0Y, W_TUBEBELL_0S0, W_TUBEBELL_0S1, W_DULCIMER_0, W_DULCIMER_67, W_DULCIMER_90, W_DULCIMER_0B, W_DULCIMER_86,
#endif
#if MM_FIT_PADS
       W_FANTASIA_0, W_FANTASIA_62, W_FANTASIA_74, W_FANTASIA_93, W_FANTASIA_0B, W_SPACEVOX_0, W_SPACEVOX_94, W_METALPAD_0, W_METALPAD_62, W_METALPAD_67, W_METALPAD_88, W_HALOPAD_0, W_HALOPAD_70, W_BRIGHT_0X, W_BRIGHT_95X, W_BRIGHT_0XB, W_BRIGHT_50X, W_BRIGHT_62X, W_BRIGHT_81X,
#endif
#if MM_FIT_PERC
       W_TINKLE_0, W_TINKLE_0P0, W_TINKLE_0P1, W_TINKLE_0X, W_TINKLE_0Y, W_TINKLE_0S0, W_AGOGO_0, W_AGOGO_0P0, W_AGOGO_0P1, W_AGOGO_0X, W_AGOGO_0Y, W_AGOGO_0S0, W_STEELDRUM_0, W_STEELDRUM_0P0, W_STEELDRUM_0X, W_STEELDRUM_0Y, W_STEELDRUM_0S0, W_STEELDRUM_0S1, W_STEELDRUM_0S2, W_STEELDRUM_0S3, W_STEELDRUM_0S4, W_STEELDRUM_91, W_STEELDRUM_91P0, W_STEELDRUM_91P1, W_STEELDRUM_91X, W_STEELDRUM_91Y, W_STEELDRUM_91S0, W_STEELDRUM_91S1, W_STEELDRUM_91S2, W_STEELDRUM_91S3, W_MELTOM_0, W_MELTOM_0P0, W_MELTOM_0P1, W_MELTOM_0X, W_MELTOM_0S0, W_MELTOM_0S1, W_MELTOM_0S2, W_WOODBLK_0, W_WOODBLK_0P0, W_WOODBLK_0P1, W_WOODBLK_0P2, W_WOODBLK_0X, W_TAIKO_0, W_TAIKO_0X, W_TAIKO_0S0, W_TAIKO_0S1, W_TAIKO_0S2, W_TAIKO_0S3, W_SYNDRUM_0, W_SYNDRUM_0X,
#endif
#if MM_FIT_SFX
       W_BREATHNZ_0, W_BREATHNZ_0P0, W_BREATHNZ_0P1, W_BREATHNZ_0P2, W_BREATHNZ_0X, W_BREATHNZ_0S0, W_BREATHNZ_0S1, W_BREATHNZ_0S2, W_BREATHNZ_0S3, W_BREATHNZ_0S4, W_BREATHNZ_0S5, W_BREATHNZ_0B, W_BREATHNZ_0S0B, W_BREATHNZ_72, W_BREATHNZ_72S0, W_BREATHNZ_100, W_SINE,
#endif
/*</fit-wave-enum>*/
       W_NOISE,
/*<fit-noise-enum>*/
#if MM_FIT_DRUMS
       W_NZ_300_0, W_NZ_1200_20, W_NZ_2500_20,
#endif
#if MM_FIT_DRUMS2
       W_NZ_6000_20,
#endif
#if MM_FIT_DRUMS
       W_MT_DCRASH, W_MT_DOHAT, W_MT_DRIDE,
#endif
#if MM_FIT_DRUMS2
       W_MT_BELL, W_MT_DCHINA,
#endif
/*</fit-noise-enum>*/
       W_HISS, NWAVES };
#define W_NZ0 (W_NOISE + 1)      /* fitted noise colours, then metals: W_NZ0 .. W_HISS - 1 */
#define GM_MT_MAX 48             /* partials per metal */
/* W_HISS: steady white noise made while playing (never repeats, does not
   follow the key), for breath and hammer noise under a tone.  Uniform in
   [-GM_HISS_LEVEL, GM_HISS_LEVEL] at 44.1 kHz; that matches the density of
   the NOISE sample's loop below 2 kHz at key 60. */
#define GM_HISS_LEVEL 0.132
/* reverb send of a zone that sets none (SF2 reverbEffectsSend, 0.1 %).  The
   send is this plus 20 % of CC 91, as in FluidSynth and the v2 player; 70 is
   TimGM6mb's usual value, so GM's default CC 91 of 40 gives about 0.13. */
#define GM_REVERB_SEND 70

typedef struct {
    const char *name;
    int nharm;              /* number of harmonics (0 = analytic saw) */
    const float *amp, *phase;
    int atk_cycles;         /* unlooped attack cycles before the loop */
    float atk_gain;         /* extra level at start of attack, decays to 0 */
    float atk_bright;       /* extra level of harmonics >1 at start */
    float rms;              /* loop RMS level (16-bit units); negative: the
                               absolute amplitude of a 0 dB harmonic of db[] */
    const unsigned char *db;/* compact spectrum instead of amp/phase (fitted
                               waves, see gm_wave) */
    int randph;             /* db waves: pseudo-random instead of quadratic phases */
    const unsigned char *ph8;   /* db waves: measured phases (1/256 turn), or NULL */
} WaveDef;

/* fitted waves: harmonic levels in 0.5 dB steps below 0 dB (255 = none) in
   fit_fam_db[fam], amp = absolute amplitude of a 0 dB harmonic (16-bit units).
   n = harmonics (up to 127, a cycle has 256 points); fam = family index
   (bits 0-5) and flags.  Phases are fixed by a rule, not stored: fam |
   GM_FIT_RANDPH gives fixed
   pseudo-random phases (even energy over the cycle, like a real string;
   needed for low notes), otherwise quadratic phases (low crest factor, but
   each cycle is a glide that low notes make audible as a warble). */
#define GM_FIT_RANDPH 0x80
/* fam | GM_FIT_PHASES: measured phases follow the n levels in fit_fam_db[fam]
   (1/256 of a turn each), for low notes where the cycle's shape is heard */
#define GM_FIT_PHASES 0x40
typedef struct { unsigned short off; unsigned char n, fam; unsigned short amp; } FitWave;   /* in fit_fam_db[fam] */

/* harmonic spectra (relative amplitude, cosine phase) measured from the
   single-cycle loops of the original bank */
static const float oboe_a[16] = {1, .306f, .232f, .178f, .093f, .009f, .008f, .010f,
                                 .005f, .004f, .005f, .008f, .004f, .004f, .003f, .002f};
static const float oboe_p[16] = {2.99f, -1.99f, -2.98f, 1.38f, .32f, -1.55f, -1.59f, -.32f};
static const float piano_a[16] = {1, .279f, .107f, .169f, .140f, .067f, .061f, .010f,
                                  .020f, .017f, .011f, .006f, .007f, .003f, .003f, .008f};
static const float piano_p[16] = {3.02f, -1.91f, -1.75f, 2.63f, 2.04f, -1.15f, -.14f, -1.22f};
static const float flute_a[16] = {1, .012f, .082f, .029f, .050f, .005f, .010f, .010f,
                                  .004f, .001f, .003f, .002f, .003f, .002f, .001f, .002f};
static const float flute_p[16] = {-.41f, -.97f, -1.94f, .53f, -.39f, 1.48f, -2.73f, -1.97f};

/*<fit-wave-data>*/
#if MM_FIT_PIANO
static const unsigned char fit_db_piano[1111] = {
    /* GRAND_0 */ 36, 79, 37, 59, 38, 53, 33, 83, 67, 85, 42, 87, 76, 62, 48, 97, 80, 78, 71, 62, 72, 76, 88, 64, 111, 94, 113, 85, 75, 75, 56, 56, 181, 165, 112, 227, 225, 125, 164, 102, 42, 31, 238, 25, 49, 129, 173, 231, 51, 78, 40, 1, 4, 184, 83, 33, 85, 15, 25, 45, 102, 102, 0, 0,
    /* GRAND_0X */ 18, 0, 11, 31, 19, 20, 41, 62, 24, 33, 17, 46, 30, 26, 28, 31, 56, 42, 57, 49, 35, 40, 56, 44, 47, 52, 60, 57, 61, 66, 255, 40, 181, 165, 112, 227, 225, 125, 164, 102, 42, 31, 238, 25, 49, 129, 173, 231, 51, 78, 40, 1, 4, 184, 83, 33, 85, 15, 25, 45, 102, 102, 0, 0,
    /* GRAND_39 */ 27, 61, 51, 52, 57, 43, 53, 111, 80, 62, 69, 97, 76, 53, 86, 83, 102, 95, 100, 255, 93, 80, 98, 104, 199, 233, 149, 188, 243, 50, 138, 68, 160, 208, 44, 130, 249, 129, 232, 250, 121, 195, 94, 128, 38, 110, 132, 181,
    /* GRAND_39X */ 7, 0, 6, 28, 24, 19, 24, 68, 31, 24, 49, 76, 47, 28, 37, 23, 63, 65, 66, 81, 53, 59, 60, 89, 87, 199, 233, 149, 188, 243, 50, 138, 68, 160, 208, 44, 130, 249, 129, 232, 250, 121, 195, 94, 128, 38, 110, 132, 181, 239,
    /* GRAND_45 */ 25, 35, 29, 47, 65, 56, 29, 68, 64, 56, 58, 70, 86, 67, 76, 72, 83, 78,
    /* GRAND_45X */ 1, 1, 10, 11, 36, 19, 2, 43, 65, 19, 21, 76, 39, 32, 31, 44, 38, 45,
    /* GRAND_52 */ 32, 41, 61, 66, 59, 112, 83, 101, 99, 66, 112, 105, 113, 99, 95, 102,
    /* GRAND_52X */ 0, 12, 22, 37, 9, 47, 22, 46, 38, 24, 54, 51, 48, 51, 57, 62, 63,
    /* GRAND_58 */ 33, 57, 68, 89, 93, 108, 95, 95, 255, 118,
    /* GRAND_58X */ 6, 0, 15, 29, 20, 27, 26, 39, 46, 33, 48, 58,
    /* GRAND_65 */ 55, 63, 84, 255, 112, 109, 255, 112,
    /* GRAND_65X */ 0, 10, 16, 28, 31, 19, 48, 39, 59, 54,
    /* GRAND_70 */ 66, 78, 77, 255, 93, 117,
    /* GRAND_70X */ 0, 14, 13, 35, 23, 31, 34, 57,
    /* GRAND_81 */ 54, 85,
    /* GRAND_81X */ 0, 47, 37, 55,
    /* GRAND_87 */ 52, 107,
    /* GRAND_87X */ 0, 44, 47,
    /* EPIANO1_0 */ 0, 6, 7, 60, 31, 58, 62, 74, 89, 101, 107, 255, 255, 255, 255, 255, 255, 104, 91, 91, 91, 91, 103,
    /* EPIANO1_0B */ 7, 17, 34, 42, 58, 97, 86, 99, 102, 107, 255, 255, 255, 255, 255, 102, 255, 101,
    /* EPIANO1_42 */ 1, 11, 22, 45, 63, 94, 92, 81, 92, 255, 255, 255, 255, 255, 255, 255, 255, 104, 86, 60, 60, 80, 99,
    /* EPIANO1_52 */ 1, 28, 47, 84, 85, 107, 255, 109, 118, 255, 255, 255, 255, 255, 255, 255, 255, 112, 102, 71, 71, 92, 116,
    /* EPIANO1_57 */ 7, 18, 30, 46, 70, 95, 255, 255, 255, 255, 255, 255, 255, 255, 255, 101, 255, 103,
    /* EPIANO1_62 */ 0, 49, 74, 255, 255, 255, 64, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 88,
    /* EPIANO1_62B */ 4, 22, 28, 48, 71, 99, 119, 255, 255, 255, 255, 255, 255, 255, 255, 85, 255, 85,
    /* EPIANO1_66 */ 4, 32, 36, 55, 77, 104, 255, 255, 255, 255, 255, 255, 255, 255, 255, 84, 255, 84,
    /* EPIANO1_69 */ 1, 4, 8, 28, 51, 78, 108, 120, 255, 255, 255, 255, 255, 110, 102, 55, 94, 97, 103,
    /* EPIANO1_71 */ 1, 59, 89, 255, 255, 118, 52, 111, 255, 255, 255, 255, 255, 255, 255, 255, 81,
    /* EPIANO1_91 */ 0, 3, 6, 28,
    /* EPIANO1_92 */ 0, 59, 88, 255, 106,
    /* EPIANO2_0 */ 4, 10, 8, 28, 65, 68, 80, 95, 113, 119, 255, 255, 27, 110, 26, 113, 119, 255, 255, 255, 255, 255, 255, 255, 255, 70, 70, 72, 72,
    /* EPIANO2_54 */ 1, 32, 43, 41, 56, 75, 96, 110, 255, 255, 255, 255, 37, 255, 38, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 92, 92, 93, 93,
    /* EPIANO2_64 */ 0, 8, 15, 32, 51, 73, 96, 255, 120, 255, 255, 255, 40, 255, 43, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 106, 106, 109, 109,
    /* EPIANO2_70 */ 3, 1, 15, 40, 62, 82, 117, 255, 255, 255, 255, 255, 42, 255, 46,
    /* EPIANO2_79 */ 12, 0, 14, 34, 61, 94, 255, 255, 255, 255, 255, 255, 63, 255, 68,
    /* EPIANO2_95 */ 12, 0, 14, 35,
    /* HARPSI_0 */ 19, 0, 13, 6, 52, 28, 62, 70, 53, 34, 51, 22, 28, 46, 62, 58, 33, 77, 31, 32, 51, 43, 43, 39, 32, 32, 32, 43, 43, 43, 45, 45, 45, 47, 47, 49, 51, 52, 48, 48, 48, 45, 45, 45, 63, 68, 78, 52, 43, 43, 43, 57, 61, 62, 73, 49, 49, 48, 46, 46, 46, 68, 61,
    /* HARPSI_48 */ 0, 16, 4, 9, 25, 32, 59, 69, 29, 57, 24, 21, 55, 95, 34, 46, 44, 28, 43, 47, 56, 42, 42, 28, 28, 28, 34, 41, 51, 51, 42, 42, 42, 45, 55, 38, 37, 37, 37, 40, 51, 51, 54, 42, 42, 42, 42, 42, 47, 53, 53, 51, 41, 33, 33, 33, 72, 44, 44, 44, 53, 53, 53,
    /* HARPSI_56 */ 0, 17, 17, 25, 63, 29, 42, 29, 33, 93, 49, 51, 18, 45, 44, 39, 60, 24, 45, 48, 48, 50, 48, 48, 65, 67, 42, 37, 37, 53, 54, 51, 33, 33, 33, 61, 56, 56, 56, 60,
    /* HARPSI_68 */ 7, 0, 33, 73, 33, 34, 43, 58, 28, 53, 58, 42, 31, 51, 77, 53, 44, 44, 50, 35, 35, 57, 47, 47,
    /* HARPSI_81 */ 2, 22, 16, 70, 4, 36, 16, 37, 36, 53, 25,
    /* HARPSI_94 */ 5, 26, 18, 60,
    /* CLAVI_0 */ 51, 12, 7, 4, 14, 42, 26, 21, 27, 31, 18, 7, 0, 0, 7, 32, 24, 19, 25, 30, 15, 9, 9, 10, 17, 5, 5, 5, 13, 13, 33, 37,
    /* CLAVI_36 */ 42, 13, 0, 2, 7, 25, 27, 20, 23, 29, 18, 13, 6, 6, 17, 36, 13, 9, 13, 25, 42, 34, 34, 39, 15, 6, 5, 5, 8, 8, 20, 48,
    /* CLAVI_42 */ 37, 6, 0, 3, 13, 28, 39, 56, 20, 5, 3, 9, 31, 24, 49, 19, 12, 14, 31, 31, 33, 33, 35, 26, 26, 27, 12, 12, 12, 13, 34, 36,
    /* CLAVI_49 */ 26, 5, 0, 5, 22, 53, 44, 33, 24, 13, 19, 52, 21, 30, 37, 22, 28, 46, 37, 43, 61, 63, 41, 31, 25, 25, 30, 30, 30, 51, 43, 43,
    /* CLAVI_56 */ 20, 4, 1, 10, 38, 45, 37, 20, 13, 22, 31, 18, 32, 38, 32, 28, 28, 28, 37, 67, 42, 30, 24, 24, 32, 61, 64, 36, 36, 43, 53, 52,
    /* CLAVI_60 */ 15, 2, 10, 34, 24, 35, 52, 36, 19, 26, 47, 43, 40, 39, 26, 26, 42, 54, 53, 53, 47, 42, 42, 52, 46, 44, 37, 37, 43, 43, 51, 72,
    /* CLAVI_67 */ 1, 1, 19, 13, 41, 49, 51, 34, 35, 85, 45, 35, 27, 37, 40, 45, 42, 42, 64, 64, 66, 65, 65, 72,
    /* CLAVI_86 */ 0, 0, 19, 13,
};
#endif
#if MM_FIT_GUITAR
static const unsigned char fit_db_guitar[1171] = {
    /* NYLON_0 */ 7, 1, 9, 54, 58, 85, 56, 77, 78, 75, 83, 78, 80, 83, 70, 78, 104, 76, 63, 87, 78, 73, 73, 94, 96, 88, 88, 88, 104, 104, 104,
    /* NYLON_54 */ 2, 12, 20, 99, 73, 33, 27, 64, 85, 44, 58, 64, 102, 85, 75, 91, 105, 108, 116, 77, 99, 108, 105, 105, 105, 117, 108, 108, 108, 119, 112, 112,
    /* NYLON_57 */ 9, 17, 60, 53, 27, 68, 44, 46, 57, 113, 60, 59, 90, 107, 68, 111, 75, 83, 113, 99, 99,
    /* NYLON_63 */ 0, 16, 12, 61, 50, 27, 45, 72, 91, 76, 62, 87, 255, 74, 88, 93, 109, 91, 91, 101, 255, 118, 118,
    /* NYLON_66 */ 4, 33, 23, 44, 59, 62, 64, 75, 105, 60, 69, 72, 97, 105, 86, 97, 107, 98, 92, 92, 106, 255, 255, 255, 117, 117,
    /* NYLON_70 */ 5, 2, 35, 38, 47, 67, 71, 59, 68, 96, 73, 79, 106, 94, 88, 106, 118, 115, 115, 116, 116, 119,
    /* NYLON_75 */ 5, 10, 31, 44, 67, 43, 91, 119, 73, 94, 104, 82, 104, 111, 97, 118, 119,
    /* NYLON_98 */ 0, 9, 22, 60, 37,
    /* CLEAN_0 */ 16, 23, 7, 8, 40, 38, 21, 33, 65, 59, 91, 68, 49, 25, 29, 58, 32, 74, 69, 40, 37, 53, 50, 50, 50, 51, 51, 51, 55, 64, 64, 64,
    /* CLEAN_48 */ 36, 29, 12, 6, 35, 53, 26, 55, 32, 41, 69, 49, 50, 71, 31, 51, 48, 78, 54, 67, 89, 49, 49, 51, 51, 51, 64, 64, 71, 77, 77, 85,
    /* CLEAN_60 */ 18, 35, 7, 33, 28, 27, 21, 26, 25, 42, 62, 20, 26, 42, 29, 92, 38, 38, 65, 36, 36, 52, 55, 65, 52, 52, 77, 77, 65, 65, 88, 75,
    /* CLEAN_64 */ 10, 25, 24, 24, 16, 45, 23, 14, 24, 32, 26, 23, 42, 56, 44, 56, 22, 35, 75, 70, 70, 64, 64, 86, 86, 95, 91, 83, 83, 61,
    /* CLEAN_69 */ 15, 19, 16, 33, 31, 35, 18, 24, 23, 49, 33, 33, 40, 56, 57, 79, 79, 72, 72, 83, 83,
    /* CLEAN_94 */ 0, 0, 19, 13,
    /* OVERDRIVE_0 */ 26, 15, 18, 6, 10, 7, 8, 0, 7, 29, 22, 9, 28, 23, 44, 51, 17, 38, 17, 21, 16, 16, 39, 29, 29, 27, 27, 36, 21, 21, 21, 38,
    /* OVERDRIVE_45 */ 17, 18, 4, 3, 5, 12, 34, 25, 14, 27, 20, 37, 41, 21, 64, 23, 13, 53, 36, 39, 39, 30, 30, 34, 34, 39, 39, 41, 37, 37, 37, 34,
    /* OVERDRIVE_50 */ 27, 11, 4, 15, 0, 30, 16, 24, 19, 14, 28, 16, 45, 15, 33, 7, 7, 19, 19, 36, 42, 39, 39, 38, 38, 29, 29, 47, 45, 37, 37, 52,
    /* OVERDRIVE_55 */ 27, 9, 3, 26, 17, 31, 22, 34, 17, 19, 31, 51, 22, 22, 27, 42, 42, 44, 49, 31, 31, 35, 35, 51, 54, 50, 50, 63, 76, 74, 74, 76,
    /* OVERDRIVE_59 */ 8, 30, 8, 12, 18, 19, 2, 21, 28, 19, 31, 26, 36, 29, 25, 25, 32, 46, 49, 55, 55, 55, 64, 66, 66, 69, 75, 75, 89, 79, 79, 104,
    /* OVERDRIVE_64 */ 19, 19, 0, 33, 14, 27, 39, 32, 38, 22, 35, 38, 29, 36, 36, 61, 61, 76, 82, 82, 93, 93, 99, 98, 98, 103, 116,
    /* OVERDRIVE_69 */ 2, 12, 20, 10, 37, 61, 22, 70, 28, 42, 88, 52, 48, 74, 81, 83, 83, 86, 93, 113,
    /* OVERDRIVE_75 */ 1, 0, 11, 22, 31, 27, 35, 32, 47, 55, 55, 61, 63, 64, 90, 109,
    /* OVERDRIVE_75B */ 46, 0, 39, 37, 31, 19, 50, 62, 66, 50, 70, 77, 79, 75, 81,
    /* OVERDRIVE_93 */ 46, 0, 39, 38,
    /* OVERDRIVE_94 */ 1, 0, 10, 22,
    /* DISTORT_0 */ 13, 23, 0, 11, 13, 26, 10, 10, 12, 35, 28, 25, 25, 44, 65, 44, 27, 39, 34, 28, 28, 36, 50, 40, 40, 50, 40, 32, 32, 43, 38, 38,
    /* DISTORT_43 */ 12, 30, 3, 25, 16, 10, 25, 40, 13, 31, 26, 26, 34, 34, 32, 32, 37, 33, 33, 42, 29, 29, 53, 42, 42, 60, 60, 49, 39, 39, 45, 45,
    /* DISTORT_48 */ 5, 57, 24, 18, 0, 27, 25, 38, 30, 32, 25, 25, 25, 25, 35, 16, 16, 21, 30, 42, 40, 38, 38, 40, 40, 33, 33, 54, 68, 47, 47, 59,
    /* DISTORT_53 */ 13, 42, 13, 2, 15, 47, 32, 32, 10, 10, 31, 24, 24, 29, 29, 30, 35, 35, 44, 54, 53, 42, 42, 46, 77, 45, 45, 73, 69, 68, 66, 61,
    /* DISTORT_57 */ 1, 71, 0, 29, 67, 20, 6, 41, 36, 13, 24, 33, 33, 73, 54, 43, 38, 47, 82, 47, 55, 55, 59, 56, 56, 62, 62, 67, 67, 70, 77, 71,
    /* DISTORT_62 */ 37, 32, 0, 22, 41, 20, 32, 29, 13, 19, 27, 29, 49, 82, 79, 57, 55, 65, 65, 65, 68, 73, 72, 72, 79, 79, 84, 97, 97, 98, 96,
    /* DISTORT_67 */ 25, 3, 9, 12, 29, 20, 18, 39, 32, 40, 55, 65, 49, 58, 71, 79, 70, 70, 80, 89, 102, 94, 94,
    /* SHAMISEN_0 */ 85, 56, 36, 19, 11, 50, 24, 31, 21, 29, 35, 67, 72, 59, 45, 42, 56, 55, 80, 105, 105, 107, 119, 119, 114, 114, 114, 255, 255, 111, 111, 111,
    /* SHAMISEN_0X */ 74, 60, 29, 1, 9, 14, 17, 9, 7, 9, 21, 41, 69, 45, 29, 51, 255, 43, 55, 27, 53, 34, 40, 45, 34, 44, 34, 35, 36, 38, 46, 42,
    /* SHAMISEN_56 */ 72, 39, 8, 9, 11, 28, 31, 27, 67, 69, 58, 67, 108, 112, 114, 255, 119, 117,
    /* SHAMISEN_56X */ 52, 35, 5, 12, 255, 8, 2, 7, 40, 35, 28, 38, 39, 48, 25, 52, 39, 35, 37, 52, 50, 38, 42, 40, 47, 46, 51, 60, 44, 65, 42, 39,
    /* SHAMISEN_60 */ 62, 10, 9, 24, 32, 29, 42, 54, 102, 108, 117, 255, 112, 255, 118,
    /* SHAMISEN_60X */ 60, 6, 4, 1, 255, 13, 22, 36, 47, 27, 50, 41, 42, 40, 47, 47, 53, 46, 60, 58, 56, 62, 79, 84, 63, 90, 78, 76, 75, 94, 85, 80,
    /* SHAMISEN_68 */ 39, 16, 38, 45, 57, 95, 107, 116, 255, 115,
    /* SHAMISEN_68X */ 37, 1, 6, 15, 8, 32, 53, 50, 44, 63, 66, 56, 48, 76, 63, 57, 63, 76, 78, 86, 82, 82, 88,
    /* SHAMISEN_92 */ 44, 16, 10, 37, 31, 19, 56,
    /* SHAMISEN_101 */ 37, 11, 0, 76,
    /* KOTO_0 */ 69, 38, 52, 20, 28, 20, 16, 12, 20, 30, 50, 39, 39, 38, 41, 48, 46, 46, 59, 59, 72, 72, 69, 69, 77, 71, 71, 77, 81, 81, 85, 85,
    /* KOTO_0X */ 43, 28, 41, 255, 33, 255, 2, 2, 255, 255, 26, 255, 32, 32, 50, 32, 41, 31, 77, 56, 255, 75, 65, 54, 51, 53, 44, 41, 40, 42, 39, 62,
    /* KOTO_59 */ 21, 57, 9, 15, 19, 25, 18, 20, 28, 67, 43, 52, 59, 71, 63, 63, 61, 61, 81, 84, 87, 87, 95, 93, 93, 115, 104, 104, 110,
    /* KOTO_59X */ 255, 36, 255, 11, 1, 23, 3, 14, 12, 13, 12, 30, 36, 51, 76, 51, 64, 58, 53, 63, 56, 71, 48, 76, 55, 65, 73, 68, 77, 86, 75, 86,
    /* KOTO_65 */ 29, 22, 27, 3, 46, 33, 26, 62, 55, 80, 87, 97, 105, 91, 100, 111, 98, 111, 111, 118, 118,
    /* KOTO_65X */ 28, 23, 23, 10, 11, 17, 16, 25, 9, 34, 57, 59, 62, 39, 50, 44, 55, 62, 61, 72, 79, 62, 81, 84, 70, 85, 76,
    /* KOTO_97 */ 30, 22, 27, 4, 43,
};
#endif
#if MM_FIT_BASS
static const unsigned char fit_db_bass[89] = {
    /* FINGER_0 */ 2, 2, 5, 5, 5, 6, 11, 18, 36, 71, 34, 33, 46, 46, 61, 53, 53, 60, 66, 59, 59, 52, 49, 49, 52, 57, 75, 102, 102, 100, 81, 68, 93, 220, 114, 1, 1, 144, 24, 167, 53, 104, 195, 99, 235, 235, 123, 81, 81, 247, 154, 15, 15, 181, 88, 88, 8, 172, 95, 35, 35, 106, 28, 241,
    /* FINGER_66 */ 0, 2, 5, 5, 7, 11, 19, 36, 60, 40, 34, 46, 56, 64, 52, 67, 67, 64, 59, 57, 51,
    /* FINGER_88 */ 0, 2, 6, 5,
};
#endif
#if MM_FIT_STRINGS
static const unsigned char fit_db_strings[841] = {
    /* VIOLIN_0 */ 0, 14, 26, 25, 19, 46, 34, 50, 38, 26, 58, 58, 63, 63, 65, 69, 70, 58, 44, 44, 64, 64, 80, 86, 87, 97, 97, 84, 84, 99, 92, 92,
    /* VIOLIN_61 */ 0, 5, 16, 25, 32, 56, 36, 40, 55, 40, 47, 61, 59, 59, 47, 47, 48, 57, 74, 67, 67, 81, 72, 72, 82, 97, 89, 89, 95, 98, 109, 92,
    /* VIOLIN_67 */ 0, 16, 24, 45, 45, 20, 58, 70, 47, 72, 62, 49, 49, 63, 66, 66, 93, 76, 76, 92, 78, 78, 82, 78, 78, 101, 106,
    /* VIOLIN_71 */ 0, 5, 30, 21, 13, 37, 42, 50, 78, 80, 64, 60, 53, 53, 53, 57, 56, 56, 66, 67,
    /* VIOLIN_76 */ 0, 23, 8, 26, 22, 39, 45, 39, 60, 76, 48, 59, 63, 81,
    /* VIOLIN_81 */ 0, 11, 27, 28, 42, 53, 55, 59, 72, 93,
    /* VIOLIN_86 */ 0, 7, 31, 35, 72, 72, 66, 72, 83,
    /* VIOLIN_97 */ 0, 14, 37, 43,
    /* ENS_0 */ 15, 37, 50, 43, 48, 63, 68, 61, 68, 68, 77, 83, 94, 89, 91, 104, 98, 104, 118,
    /* ENS_68 */ 0, 21, 32, 32, 38, 46, 45, 57, 66, 80,
    /* ENS_80 */ 0, 2, 13, 14, 26,
    /* CELLOLOW_0 */ 0, 10, 49, 50, 24, 41, 59, 63, 56, 56, 50, 74, 63, 98, 113, 82, 83, 96, 81, 81, 85, 77, 71, 71, 79, 78, 78, 78, 88, 96, 83, 80, 150, 241, 13, 208, 234, 3, 114, 175, 192, 113, 73, 158, 148, 222, 100, 91, 45, 168, 176, 176, 154, 141, 19, 19, 239, 152, 152, 152, 125, 211, 158, 128,
    /* TIMPANI_0 */ 29, 66, 94, 74, 88, 98, 100, 91, 104, 119,
    /* TIMPANI_0P0 */ 0,
    /* TIMPANI_0P1 */ 0,
    /* TIMPANI_0P2 */ 0,
    /* TIMPANI_0X */ 0,
    /* TIMPANI_0S0 */ 0,
    /* TIMPANI_0S1 */ 0,
    /* CHOIR_12 */ 12, 12, 25, 21, 11, 6, 0, 13, 12, 11, 15, 47, 51, 61, 67, 78, 68, 79, 84, 79, 81, 80, 68, 68, 63, 55, 58, 56, 62, 59, 56, 49, 49, 64, 65, 69, 77, 77, 72, 72, 79, 88, 90, 94, 94, 94, 94, 101, 105, 111, 111, 108, 108, 109, 109, 109, 109, 109, 113, 113, 107, 93, 93, 149, 10, 201, 201, 96, 227, 37, 34, 74, 211, 68, 81, 46, 213, 65, 169, 38, 139, 104, 146, 65, 77, 70, 70, 39, 85, 94, 69, 38, 171, 167, 250, 250, 12, 136, 22, 103, 83, 202, 202, 92, 117, 120, 109, 55, 55, 106, 88, 143, 132, 132, 125, 125, 103, 103, 160, 160, 160, 100, 100, 123, 133, 133,
    /* CHOIR_43 */ 32, 22, 27, 6, 17, 38, 34, 33, 47, 72, 77, 83, 93, 94, 95, 87, 81, 67, 65, 73, 63, 60, 56, 54, 60, 70, 67, 72, 77, 76, 86, 98, 99, 99, 108, 118, 118,
    /* CHOIR_50 */ 28, 21, 0, 15, 11, 30, 58, 70, 82, 83, 86, 82, 76, 53, 50, 48, 43, 47, 52, 62, 66, 75, 83, 88, 98, 105, 119, 255, 255, 255, 115, 255, 119, 119,
    /* CHOIR_56 */ 17, 0, 9, 28, 47, 59, 79, 87, 90, 70, 48, 42, 47, 55, 72, 77, 85, 102, 116, 105, 111, 103, 111, 110, 118,
    /* CHOIR_62 */ 0, 5, 12, 57, 62, 67, 48, 42, 51, 58, 82, 105, 115, 255, 111,
    /* CHOIR_70 */ 1, 19, 69, 83, 66, 71, 84, 112,
    /* CHOIR_80 */ 0, 20, 40, 52, 86, 101,
    /* CHOIR_0 */ 10, 26, 14, 16, 16, 21, 45, 40, 64, 79, 83, 83, 83, 76, 66, 60, 72, 73, 69, 80, 83, 89,
    /* CHOIR_53 */ 25, 26, 15, 39, 31, 39, 71, 85, 95, 98, 92, 81, 77, 76, 98,
    /* CHOIR_59 */ 24, 18, 10, 25, 30, 61, 67, 88, 81, 86, 83,
    /* CHOIR_63 */ 24, 37, 39, 60, 91, 104, 93, 97,
    /* CHOIR_66 */ 10, 11, 22, 39, 73, 72, 68,
    /* CHOIR_70B */ 19, 19, 52, 83, 83, 76,
    /* CHOIR_74 */ 16, 26, 88, 89,
    /* CHOIR_97 */ 14,
    /* ORCHHIT_0 */ 255, 0, 255, 255, 255, 14, 255, 7, 255, 255, 255, 255, 255, 34, 255, 12, 255, 255, 255, 255, 255, 255, 255, 38, 51, 255, 255, 255, 255, 46, 255, 255, 255, 255, 255, 52, 255, 255, 255, 45, 255, 255, 255, 58, 255, 255, 255, 47, 255, 255, 255, 255, 255, 255, 255, 50, 255, 255, 255, 255, 255, 255, 255, 255, 32, 37, 57, 255, 255, 255, 255, 255, 255, 255, 71, 255, 255, 255, 255, 255, 41, 255, 255, 255, 255, 255, 255, 54, 54, 255, 255, 255, 255, 255, 255, 52, 49, 255, 255, 255, 255, 255, 255, 75, 77, 255, 255, 255, 255, 74, 255, 59, 255, 66, 255, 255, 255, 255, 255, 75, 255, 255, 255, 255, 255, 255, 67,
    /* ORCHHIT_0X */ 255, 255, 255, 255, 255, 10, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 59, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 61, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 41, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 67, 255, 255, 255, 255, 255, 255, 83, 255, 255, 255, 255, 255, 255, 255, 46, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 74, 255, 46, 255, 62, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 68,
};
#endif
#if MM_FIT_BRASS
static const unsigned char fit_db_brass[284] = {
    /* TROMBONE_0 */ 26, 17, 0, 10, 10, 10, 15, 24, 23, 32, 31, 34, 38, 42, 43, 46, 51, 51, 53, 58, 60, 61, 64, 64, 65, 67, 68, 69, 70, 72, 74, 76,
    /* TROMBONE_55 */ 30, 6, 0, 8, 16, 17, 35, 43, 34, 37, 41, 43, 47, 52, 58, 59, 59, 63, 63, 68, 67, 72, 75, 73, 73, 73, 82, 82, 84, 88, 88, 88,
    /* TROMBONE_60 */ 22, 10, 5, 7, 13, 31, 23, 33, 34, 44, 48, 51, 56, 60, 60, 65, 66, 70, 73, 76, 77, 86, 89, 92, 99, 103, 103, 109, 109, 109, 113,
    /* TROMBONE_65 */ 11, 0, 8, 22, 21, 28, 39, 40, 50, 54, 56, 56, 60, 68, 71, 75, 77, 81, 86, 92, 96, 100, 100, 103, 103, 111, 114,
    /* TROMBONE_70 */ 0, 6, 19, 21, 27, 33, 39, 46, 47, 61, 61, 66, 70, 81, 89, 85, 90, 93, 97, 107, 115,
    /* TROMBONE_96 */ 0, 11,
    /* TRUMPET_12 */ 27, 5, 5, 17, 1, 3, 4, 8, 10, 14, 19, 30, 30, 38, 57, 60, 55, 55, 57, 55, 54, 54, 55, 63, 60, 65, 69, 80, 86, 91, 91, 93,
    /* TRUMPET_57 */ 13, 4, 1, 16, 8, 9, 16, 11, 21, 31, 46, 53, 68, 58, 62, 62, 65, 70, 73, 76, 83, 86, 93, 103, 111, 115, 120,
    /* TRUMPET_64 */ 15, 11, 5, 11, 16, 19, 16, 29, 44, 62, 64, 64, 63, 64, 67, 73, 79, 85, 96, 106, 111, 117, 119,
    /* TRUMPET_68 */ 26, 2, 0, 11, 9, 11, 22, 43, 51, 49, 41, 46, 53, 66, 69, 82, 87, 92, 100, 108, 117,
    /* TRUMPET_72 */ 26, 9, 14, 17, 20, 44, 68, 71, 71, 72, 72, 81, 100, 114, 117,
    /* TRUMPET_76 */ 19, 14, 17, 20, 37, 61, 71, 73, 75, 90, 96, 113,
    /* TRUMPET_82 */ 7, 0, 8, 14, 27, 36, 38, 60, 113,
};
#endif
#if MM_FIT_REED
static const unsigned char fit_db_reed[728] = {
    /* TENORSAX_0 */ 9, 0, 7, 4, 3, 24, 36, 25, 19, 17, 28, 52, 39, 30, 24, 23, 23, 23, 23, 23, 29, 34, 40, 44, 43, 42, 42, 45, 41, 41, 44, 44, 81, 248, 143, 78, 50, 218, 21, 232, 150, 91, 13, 254, 245, 186, 136, 69, 5, 5, 167, 167, 93, 22, 236, 182, 109, 50, 50, 236, 158, 158, 40, 40,
    /* TENORSAX_50 */ 8, 0, 11, 14, 36, 15, 25, 34, 42, 26, 24, 28, 28, 36, 33, 34, 27, 32, 49, 63, 35, 40, 44, 44, 44, 48, 52, 51, 51, 51, 65, 65,
    /* TENORSAX_54 */ 0, 5, 19, 57, 14, 22, 53, 27, 27, 27, 35, 34, 21, 28, 48, 49, 32, 44, 45, 43, 40, 40, 45, 45, 50, 49, 49, 63, 63, 74, 75, 77,
    /* TENORSAX_60 */ 1, 7, 12, 28, 14, 6, 11, 19, 25, 26, 34, 30, 25, 32, 33, 36, 55, 56, 55, 51, 47, 47, 51, 58, 53, 53, 53, 57, 57, 74, 76, 76,
    /* TENORSAX_65 */ 0, 26, 21, 15, 7, 9, 10, 16, 21, 42, 38, 29, 34, 45, 50, 75, 77, 63, 47, 81, 54, 54, 63, 63, 63, 64, 64, 77, 90,
    /* TENORSAX_70 */ 0, 20, 14, 14, 32, 17, 20, 37, 49, 63, 54, 62, 79, 79, 85, 101,
    /* TENORSAX_83 */ 7, 13, 2, 4, 12, 47, 24, 25, 24, 49, 37, 32, 40, 49, 40, 51, 52, 69, 69,
    /* CLARINET_0 */ 0, 58, 15, 48, 23, 32, 17, 33, 22, 55, 34, 63, 63, 49, 41, 42, 50, 83, 56, 59, 59, 79, 69, 69, 90, 90, 103, 101, 101, 101, 102, 93,
    /* CLARINET_59 */ 1, 62, 0, 39, 16, 33, 26, 44, 51, 57, 37, 97, 51, 59, 61, 57, 106, 108, 115, 102, 102, 106, 111, 97, 96, 88, 88, 88, 93, 94, 94, 94,
    /* CLARINET_64 */ 0, 73, 6, 63, 16, 55, 36, 65, 45, 62, 50, 55, 77, 74, 83, 109, 91, 91, 85, 81, 81, 72, 72, 74,
    /* CLARINET_69 */ 12, 42, 1, 22, 17, 70, 54, 73, 54, 83, 111, 99, 106, 106, 96, 91, 91, 100, 99, 99, 117, 117,
    /* CLARINET_73 */ 1, 19, 3, 28, 50, 38, 55, 61, 96, 120, 107, 110, 118, 103, 113, 115, 255, 116,
    /* CLARINET_76 */ 0, 24, 37, 67, 58, 57, 93, 99, 108, 118, 108, 255, 255, 255, 116,
    /* CLARINET_80 */ 1, 9, 36, 26, 115, 87, 73, 86, 91, 255, 98, 100, 99, 110,
    /* CLARINET_97 */ 2, 10, 37, 29,
    /* BARILOW_0 */ 3, 4, 12, 9, 16, 0, 10, 22, 58, 31, 24, 26, 32, 54, 48, 64, 47, 47, 34, 36, 29, 35, 32, 31, 36, 37, 34, 35, 33, 36, 36, 39, 195, 115, 6, 239, 142, 47, 149, 42, 198, 246, 175, 87, 244, 182, 112, 86, 255, 208, 151, 70, 250, 167, 71, 242, 149, 84, 30, 202, 126, 33, 240, 129,
    /* BAGPIPE_0 */ 6, 23, 14, 2, 17, 26, 42, 11, 23, 34, 38, 14, 39, 17, 47, 19, 43, 44, 19, 19, 33, 33, 30, 30, 37, 37, 62, 47, 44, 44, 58, 47, 47, 47, 50, 48, 35, 35, 35, 65, 65, 63, 48, 48, 47, 47, 42, 42, 42, 62, 53, 53, 53, 59, 59, 61, 61, 61, 61, 63, 63, 70, 64, 58, 58, 58, 58, 55, 55, 55, 55, 56, 49, 49, 49, 49, 61, 70, 61, 61, 61, 61, 64, 53, 53, 53, 53, 76, 76, 76, 76, 76, 80, 77,
    /* BAGPIPE_58 */ 49, 22, 10, 10, 6, 32, 55, 55, 35, 45, 56, 36, 67, 45, 54, 67, 52, 68, 63, 63, 79, 73, 73, 82, 82, 75,
    /* BAGPIPE_87 */ 46, 21, 9, 8, 6,
    /* BAGPIPE_103 */ 20, 0, 22, 42,
    /* BAGPIPE_0B */ 9, 17, 22, 16, 36, 0, 42, 11, 30, 19, 45, 17, 29, 48, 46, 33, 17, 17, 17, 17, 31, 31, 39, 39, 50, 50, 37, 37, 27, 27, 50, 50, 60, 60, 35, 35, 35, 46, 46, 55, 55, 76, 64, 64, 43, 43, 43, 52, 52, 65, 65, 68, 74, 69, 65, 65, 65, 65, 65, 75, 75, 75, 79, 70, 70, 70, 70, 81, 73, 73, 71, 71, 69, 69, 69, 65, 65, 65, 65, 66, 66, 80, 82, 55, 55, 55, 55, 83, 82, 78, 78, 78, 72, 72, 72, 72, 72, 78, 78, 78, 75, 75, 75, 75, 75, 75, 96, 104, 104, 104, 104, 101, 101, 101, 101,
    /* BAGPIPE_58B */ 26, 16, 9, 8, 0, 44, 50, 11, 39, 33, 34, 29, 37, 62, 33, 58, 57, 63, 63, 68, 69, 63, 61, 61, 71, 71,
    /* BAGPIPE_87B */ 22, 15, 5, 7, 0,
    /* BAGPIPE_103B */ 0, 21, 12, 69,
};
#endif
#if MM_FIT_PIPE
static const unsigned char fit_db_pipe[161] = {
    /* FLUTE_0 */ 10, 0, 26, 37, 33, 42, 51, 71, 87, 86, 74, 78, 92, 96, 99, 98, 111, 115, 112, 115, 115,
    /* FLUTE_61 */ 19, 0, 21, 40, 36, 41, 61, 74, 87, 83, 86, 86, 100, 99, 104, 101, 101, 108, 109, 112, 112, 112, 119,
    /* FLUTE_66 */ 0, 17, 34, 28, 60, 70, 78, 78, 93, 105, 103, 94, 111, 255, 120, 116,
    /* FLUTE_69 */ 0, 11, 21, 37, 46, 68, 75, 78, 83, 87, 91, 96, 104, 105, 112, 255, 120, 255, 115,
    /* FLUTE_72 */ 0, 19, 21, 46, 70, 81, 81, 88, 108, 96, 105, 118, 112, 115, 117,
    /* FLUTE_77 */ 0, 28, 59, 59, 72, 76, 89, 99, 118, 112, 115,
    /* FLUTE_81 */ 0, 22, 44, 62, 59, 75, 86, 102, 102, 105,
    /* FLUTE_85 */ 0, 59, 61, 68, 83, 98, 112,
    /* FLUTE_90 */ 0, 52, 67, 101, 96,
    /* FLUTE_95 */ 3, 65, 88,
    /* TWHISTLE_0 */ 0, 65, 76, 84, 88, 92, 95, 97, 99, 101, 102, 104, 105, 106, 107, 108, 109, 109, 110, 110, 111, 111, 112, 112, 112, 112, 113,
    /* TWHISTLE_102 */ 39, 51, 56, 59,
};
#endif
#if MM_FIT_ORGAN
static const unsigned char fit_db_organ[1029] = {
    /* DRAWBAR_0 */ 0, 2, 91, 8, 77, 90, 79, 22, 80, 95, 107, 87, 94, 83, 68, 20, 65, 81, 91, 91, 255, 255, 120, 120, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 109, 109, 109, 255, 96, 96, 96, 104, 104, 104, 104, 108, 108, 108, 108,
    /* DRAWBAR_92 */ 0, 1, 83, 8, 90, 102, 87, 13, 82, 112, 255, 87, 255, 102, 82, 19, 75, 107, 91, 91,
    /* DRAWBAR_105 */ 0, 2, 89, 10, 97, 255, 109, 30, 104,
    /* PERCORG_0 */ 0, 15, 13, 4, 107, 82, 255, 46, 46,
    /* PERCORG_81 */ 0, 19, 27, 26, 118, 66, 113, 86, 71,
    /* ROCKORG_0 */ 0, 15, 13, 4, 107, 82, 255, 46, 46, 63, 200, 148, 186, 90, 156, 123, 192, 171,
    /* ROCKORG_0B */ 3, 45, 51, 50, 84, 71, 96, 103, 99, 255, 101, 81, 114, 108, 116, 87, 114, 117, 117, 255, 107,
    /* ROCKORG_59 */ 2, 73, 63, 61, 91, 89, 92, 94, 112, 112, 116,
    /* ROCKORG_67 */ 0, 23, 38, 52, 66, 72, 81, 104,
    /* ROCKORG_77 */ 17, 64, 70, 67,
    /* ROCKORG_86 */ 41, 15, 1, 65, 71, 70, 77, 71, 76, 255, 109,
    /* CHURCH_0 */ 23, 22, 58, 0, 87, 49, 60, 45, 91, 109, 96, 33, 103, 101, 92, 22, 92, 113, 255, 57, 102, 112, 97, 30, 97, 118, 120, 63, 255, 255, 109, 50, 105, 255, 255, 78, 255, 255, 255, 81, 118, 255, 113, 84, 113, 111, 90, 36, 91, 113, 112, 91, 117, 255, 119, 85, 255, 255, 255, 95, 255, 255, 107, 58, 108, 255, 120, 255, 119, 255, 102, 55, 104, 255, 255, 255, 255, 255, 255, 90, 255, 255, 255, 100, 255, 255, 255, 104, 255, 255, 255, 105, 255, 255, 255, 82, 255, 255, 255, 92, 255, 255, 255, 115, 255, 255, 255, 93, 255, 255, 255, 114, 255, 255, 255, 255, 255, 255, 255, 103, 245, 223, 220, 135, 94, 200, 200, 57, 217, 102, 218, 121, 124, 149, 164, 45, 66, 88, 42, 250, 49, 64, 36, 185, 209, 217, 206, 110, 182, 13, 51, 192, 210, 226, 215, 152, 206, 219, 229, 196, 219, 220, 220, 112, 242, 241, 232, 124, 145, 137, 133, 112, 154, 155, 159, 60, 130, 159, 160, 133, 176, 179, 169, 64, 86, 80, 74, 190, 110, 105, 95, 241, 7, 4, 248, 10, 28, 30, 44, 207, 238, 248, 243, 125, 158, 85, 111, 10, 11, 11, 215, 62, 46, 20, 3, 145, 148, 145, 77, 215, 221, 198, 210, 250, 1, 244, 250, 145, 172, 176, 152, 24, 8, 247, 221, 137, 205, 206, 197, 94,
    /* CHURCH_57 */ 16, 20, 52, 0, 51, 28, 52, 7, 55, 44, 68, 32, 87, 49, 110, 16, 119, 46, 120, 72, 102, 64, 116, 19, 116, 88, 255, 65, 255, 76, 255, 59, 255, 111, 255, 39, 255, 110, 255, 108, 255, 106, 255, 89, 255, 255, 255, 59, 255, 97, 255, 104, 255, 98, 255, 106, 255, 255, 255, 81, 255, 255, 255, 95, 255, 103, 255, 255, 255, 119, 255, 68, 255, 255, 255, 119, 255, 84, 124, 153, 182, 211, 178, 206, 9, 183, 122, 222, 168, 117, 181, 89, 209, 105, 57, 116, 163, 233, 35, 16, 213, 218, 221, 57, 8, 234, 209, 8, 166, 132, 174, 35, 110, 85, 144, 148, 116, 29, 137, 81, 66, 101, 93, 107, 62, 201, 213, 64, 89, 46, 126, 89, 49, 22, 62, 93, 246, 89, 48, 227, 248, 103, 56, 41, 73, 94, 53, 105, 43, 61, 245, 122, 216, 164, 231, 198,
    /* CHURCH_69 */ 10, 11, 26, 23, 45, 19, 79, 0, 78, 38, 86, 16, 104, 41, 68, 14, 84, 69, 104, 66, 98, 91, 111, 38, 104, 101, 119, 94, 255, 95, 255, 77, 255, 114, 255, 103, 255, 117,
    /* CHURCH_81 */ 7, 1, 53, 13, 55, 14, 96, 6, 57, 54, 64, 35, 110,
    /* CHURCH_95 */ 8, 5, 19, 32, 34, 10, 64, 0, 53,
    /* REEDORG_0 */ 12, 7, 10, 5, 24, 0, 15, 16, 17, 4, 48, 56, 66, 23, 58, 54, 61, 65, 51, 51, 40, 40, 64, 69, 49, 49, 72, 72, 82, 82, 82, 88, 88, 110, 110, 120, 102, 102, 91, 91, 91, 100, 100, 114, 114,
    /* REEDORG_0B */ 6, 10, 0, 17, 9, 4, 9, 23, 33, 42, 42, 84, 40, 61, 39, 49, 40, 60, 75, 73, 67, 62, 62, 67, 71, 71, 78, 80,
    /* REEDORG_56 */ 28, 2, 0, 21, 18, 1, 53, 31, 42, 33, 58, 69, 53, 42, 77, 40, 54, 86, 82, 82, 98, 94, 83, 83, 86, 86, 106, 109, 106, 106, 106, 109, 114, 114, 114,
    /* REEDORG_59 */ 0, 2, 2, 3, 1, 14, 25, 35, 28, 58, 50, 46, 29, 55, 67, 49, 40, 50, 51, 61, 56, 56,
    /* REEDORG_61 */ 0, 26, 0, 18, 35, 47, 34, 68, 60, 41, 31, 52, 60, 96,
    /* REEDORG_62 */ 0, 8, 8, 15, 24, 20, 40, 47, 77, 42, 51, 52, 62, 50, 98, 76, 104, 89, 99, 101, 92, 92, 116, 116, 110, 110,
    /* REEDORG_68 */ 18, 13, 0, 38, 28, 41, 62, 87, 81, 61, 88, 91, 108, 89, 114, 106, 255, 107,
    /* REEDORG_69 */ 0, 29, 10, 26, 28, 51, 51, 54, 40, 85, 95,
    /* REEDORG_73 */ 0, 25, 8, 35, 50, 53, 37, 47, 51,
    /* REEDORG_74 */ 2, 0, 6, 18, 64, 58, 56, 60, 83, 84, 255, 101, 114,
    /* REEDORG_77 */ 0, 49, 32, 55, 69, 53, 61,
    /* REEDORG_80 */ 0, 29, 36, 62, 100, 81, 100, 117, 113, 115,
    /* REEDORG_81 */ 0, 31, 24, 39, 41,
    /* REEDORG_85 */ 0, 2, 25, 40, 26,
    /* REEDORG_99 */ 0, 30, 36, 63, 83, 67,
    /* REEDORG_106 */ 0, 24,
    /* ACCORD_0 */ 6, 10, 0, 17, 9, 4, 9, 23, 33, 42, 42, 84, 40, 61, 39, 49, 40, 60, 75, 73, 67, 62, 62, 67, 71, 71, 78, 80, 50, 55, 212, 141, 167, 102, 28, 0, 238, 177, 190, 80, 209, 168, 131, 94, 55, 236, 94, 245, 34, 221, 221, 206, 161, 161, 115, 106,
    /* HARMON_0 */ 0, 42, 15, 19, 1, 27, 40, 43, 46, 34, 34, 54, 54, 59, 59, 66, 66, 68, 72, 72, 59, 53, 53, 57, 58, 58, 64, 64, 70, 71,
    /* HARMON_60 */ 20, 25, 0, 86, 56, 71, 72, 50, 53, 71, 67, 83, 89, 65, 65, 74, 87,
    /* HARMON_65 */ 5, 5, 0, 60, 12, 35, 44, 67, 48, 77, 27, 40,
    /* HARMON_71 */ 26, 0, 50, 57, 33, 45, 53, 74, 45, 89,
    /* HARMON_74 */ 8, 5, 40, 36, 14, 57, 37, 48, 53,
    /* HARMON_91 */ 8, 11,
};
#endif
#if MM_FIT_LEAD
static const unsigned char fit_db_lead[2187] = {
    /* SQUARE_0 */ 0, 255, 22, 255, 32, 255, 38, 255, 42, 255, 46, 255, 49, 255, 51, 255, 53, 55, 55, 57, 57, 58, 58, 60, 60, 61, 61, 62, 62, 63, 63, 64, 64, 64, 65, 65, 66, 66, 67, 67, 67, 67, 68, 68, 69, 69, 69, 69, 70, 70, 70, 70, 70, 70, 71, 71, 71, 71, 71, 71, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 74, 74, 74, 74, 75, 75, 76, 76, 77, 77, 79, 79, 80, 80, 80, 82, 82, 84, 84, 87, 87, 90, 90, 93, 93, 96, 96, 100, 100, 104, 104, 109, 109, 114, 114, 120, 120, 119, 119, 117, 116,
    /* SQUARE_55 */ 0, 255, 21, 255, 30, 255, 36, 255, 40, 255, 44, 255, 47, 255, 49, 255, 51, 53, 53, 55, 55, 56, 56, 57, 57, 58, 58, 59, 59, 59, 59, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 61, 61, 62, 62, 65, 65, 68, 68, 72, 72, 76, 76, 80, 80, 83, 83, 85, 85, 86, 86, 86, 86, 85, 85, 85, 85, 86, 86, 87, 87, 89, 89, 92, 92,
    /* SQUARE_67 */ 0, 255, 19, 105, 28, 255, 34, 116, 38, 118, 41, 255, 43, 111, 45, 108, 45, 45, 45, 46, 46, 48, 48, 53, 53, 62, 62, 71, 71, 79, 79, 79, 72, 72, 68, 68, 68, 68, 68,
    /* SQUARE_79 */ 0, 255, 19, 255, 27, 120, 31, 119, 32, 114, 34, 107, 45, 255, 73, 99, 69, 69, 63,
    /* SQUARE_91 */ 0, 109, 18, 101, 21, 66,
    /* SQUARE_103 */ 0, 20, 33, 60,
    /* SAWLEAD_0 */ 0, 14, 23, 29, 34, 37, 40, 42, 45, 47, 48, 50, 51, 53, 54, 55, 56, 57, 58, 59, 60, 60, 61, 62, 63, 63, 64, 65, 65, 66, 67, 67, 68, 68, 68, 69, 69, 70, 71, 71, 71, 72, 72, 73, 73, 73, 74, 74, 74, 75, 75, 76, 76, 76, 77, 77, 77, 78, 78, 79, 79, 79, 80, 80, 80, 80, 80, 81, 81, 81, 81, 82, 82, 82, 82, 82, 83, 83, 83, 84, 84, 84, 84, 85, 85, 85, 85, 85, 86, 86, 86, 86, 86, 86, 87, 87, 87, 87, 88, 88, 88, 88, 88, 89, 89, 90, 90, 90, 91, 91, 91, 91, 92, 92, 92, 92, 93, 93, 93, 93, 94, 94, 94, 95, 95, 96, 96, 185, 34, 147, 6, 121, 236, 95, 210, 69, 184, 43, 158, 17, 132, 247, 106, 221, 80, 194, 53, 168, 27, 141, 0, 115, 230, 88, 203, 61, 176, 35, 149, 8, 8, 123, 238, 97, 211, 70, 185, 44, 159, 17, 132, 247, 106, 220, 79, 193, 52, 167, 25, 140, 254, 113, 228, 87, 202, 60, 175, 34, 149, 7, 122, 237, 96, 211, 69, 184, 42, 157, 15, 130, 244, 102, 217, 75, 190, 49, 163, 22, 136, 251, 110, 225, 83, 198, 56, 170, 143, 143, 116, 116, 230, 89, 203, 61, 175, 33, 147, 147, 6, 120, 235, 93, 207, 66, 181, 39, 153, 12, 126, 99, 99, 213, 72, 186, 44, 159, 16, 131, 245, 103, 217, 75, 189, 48,
    /* SAWLEAD_42 */ 0, 15, 23, 28, 32, 36, 38, 41, 43, 45, 46, 48, 49, 51, 52, 53, 54, 55, 56, 57, 58, 58, 59, 60, 61, 61, 62, 63, 64, 64, 65, 65, 66, 66, 67, 67, 68, 69, 69, 70, 70, 71, 71, 72, 72, 73, 73, 74, 74, 74, 75, 75, 76, 76, 76, 77, 77, 78, 78, 79, 79, 80, 80, 80, 81, 82, 82, 83, 83, 84, 84, 85, 86, 86, 87, 88, 89, 89, 90,
    /* SAWLEAD_55 */ 0, 14, 21, 27, 30, 34, 36, 39, 41, 43, 45, 47, 48, 50, 51, 53, 53, 55, 55, 57, 57, 59, 59, 61, 61, 62, 63, 64, 65, 66, 66, 68, 69, 69, 71, 72, 74, 75, 77,
    /* SAWLEAD_67 */ 0, 13, 20, 25, 29, 33, 35, 38, 40, 42, 44, 45, 47, 49, 52, 54, 59, 62, 68,
    /* SAWLEAD_79 */ 0, 13, 21, 26, 31, 33, 37, 41, 48,
    /* SAWLEAD_91 */ 0, 13, 18, 27, 49,
    /* SAWLEAD_101 */ 0, 12, 19, 25,
    /* CALLIOPE_0 */ 0, 73, 7, 58, 26, 63, 54, 85, 81, 109, 85, 115, 97, 115,
    /* CALLIOPE_77 */ 0, 51, 19, 58, 53, 68, 80, 98,
    /* CALLIOPE_98 */ 0, 58,
    /* CALLIOPE_0B */ 0, 25, 29, 30, 43, 50, 52, 51, 57, 59, 56, 63, 65, 68, 68, 68, 74, 72, 76, 76, 75, 76, 85, 84, 91, 93,
    /* CALLIOPE_60 */ 8, 23, 33, 37, 41, 43, 52, 58, 59, 63, 64, 71, 79,
    /* CALLIOPE_74 */ 13, 28, 31, 45, 54,
    /* CALLIOPE_94 */ 9,
    /* CHIFF_0 */ 6, 18, 22, 36, 37, 43, 43, 45, 51, 51, 54, 60, 57, 63, 67, 62, 71, 67, 71, 81, 72, 81, 78, 81, 85, 89, 95, 96,
    /* CHIFF_69 */ 17, 27, 34, 39, 45, 51, 59, 66, 75,
    /* CHIFF_93 */ 2, 0,
    /* CHARANG_0 */ 13, 23, 0, 11, 13, 26, 30, 10, 12, 35, 41, 28, 25, 44, 68, 65, 27, 27, 37, 34, 28, 28, 36, 50, 40, 40, 50, 40, 32, 32, 43, 38, 38, 38, 43, 48, 48, 52, 51, 51, 51, 51, 49, 49, 49, 69, 45, 45, 45, 51, 51, 51, 56, 58, 60, 60, 60, 63, 63, 63, 67, 67, 67, 70, 64, 64, 64, 64, 69, 69, 78, 78, 81, 81, 83, 89, 89, 89, 92, 89, 89, 84, 81, 81, 81, 81, 85, 102, 101, 101, 96, 96, 96, 96, 96, 98, 98, 99, 99, 99, 99, 95, 95, 95, 95, 95, 95, 100, 100, 103, 103, 105, 105, 105, 105, 105, 105, 110, 110, 110, 110, 110, 110, 119, 119, 44, 215, 197, 49, 131, 176, 55, 177, 112, 32, 156, 213, 76, 188, 114, 61, 123, 123, 124, 248, 198, 198, 6, 90, 45, 45, 106, 117, 5, 5, 73, 135, 135, 135, 232, 218, 218, 223, 54, 54, 54, 215, 171, 171, 171, 250, 70, 70, 70, 196, 196, 196, 152, 186, 100, 100, 100, 231, 231, 231, 208, 208, 208, 198, 226, 226, 226, 226, 74, 74, 46, 46, 100, 80, 146, 55, 55, 55, 105, 6, 6, 226, 139, 139, 139, 139, 47, 21, 210, 210, 209, 209, 209, 209, 209, 219, 219, 44, 44, 44, 44, 171, 171, 171, 171, 171, 171, 221, 221, 24, 24, 128, 128, 128, 128, 128, 128, 144, 144, 144, 144, 144, 144, 32, 32,
    /* CHARANG_43 */ 13, 30, 4, 25, 17, 11, 25, 41, 13, 34, 31, 26, 60, 35, 53, 32, 37, 33, 33, 42, 30, 30, 54, 42, 42, 60, 60, 50, 40, 40, 46, 46, 50, 50, 56, 56, 55, 52, 52, 52, 68, 56, 56, 56, 59, 59, 59, 67, 67, 67, 70, 75, 75, 72, 72, 72, 72, 72, 78, 78, 89, 89, 78, 78, 78, 78, 85, 86, 103, 93, 93, 93, 93, 103, 103, 106, 106, 99, 99, 99, 99, 99, 99, 104, 104, 104, 104, 104, 104, 111, 111, 120, 120, 120,
    /* CHARANG_48 */ 5, 57, 24, 18, 0, 27, 25, 38, 30, 32, 47, 25, 52, 25, 36, 35, 16, 21, 30, 42, 40, 38, 38, 40, 40, 33, 33, 54, 68, 47, 47, 59, 59, 59, 68, 68, 67, 62, 62, 62, 65, 64, 64, 64, 73, 78, 79, 72, 72, 72, 75, 75, 83, 83, 83, 83, 85, 85, 85, 85, 87, 87, 87, 87, 90, 100, 100, 100, 109, 109,
    /* CHARANG_53 */ 13, 42, 13, 2, 15, 47, 32, 32, 10, 10, 31, 34, 24, 54, 29, 30, 35, 35, 44, 54, 52, 42, 42, 46, 77, 45, 45, 73, 69, 68, 66, 61, 61, 61, 63, 65, 66, 78, 83, 87, 78, 78, 78, 87, 87, 87, 95, 91, 91, 91, 89, 89,
    /* CHARANG_57 */ 1, 71, 0, 29, 67, 20, 6, 41, 36, 13, 24, 33, 33, 73, 54, 43, 38, 47, 47, 47, 55, 59, 56, 56, 62, 62, 67, 67, 70, 77, 77, 71, 71, 71, 74, 74, 74, 74, 74, 94, 96,
    /* CHARANG_62 */ 37, 32, 0, 22, 41, 20, 32, 29, 13, 19, 27, 29, 49, 82, 79, 57, 55, 65, 65, 65, 68, 73, 72, 72, 79, 79, 84, 97, 98, 98, 96,
    /* CHARANG_67 */ 24, 2, 8, 11, 28, 19, 18, 39, 31, 39, 54, 65, 49, 58, 71, 99, 70, 70, 79, 89, 101, 93, 93,
    /* CHARANG_73 */ 46, 0, 39, 37, 31, 19, 50, 62, 66, 50, 70, 77, 79, 75, 81,
    /* CHARANG_97 */ 46, 0, 39, 38,
    /* CHARANG_0B */ 37, 6, 0, 3, 13, 28, 39, 56, 20, 5, 3, 9, 31, 24, 49, 19, 12, 14, 31, 33, 33, 35, 26, 26, 27, 16, 12, 12, 13, 34, 36, 36, 37, 32, 27, 27, 27, 36, 35, 28, 20, 19, 19, 19, 30, 43, 38, 38, 38, 40, 45, 45, 45, 45, 46, 42, 42, 42, 42, 51, 51, 55, 60, 62, 58, 58, 56, 56, 56, 56, 58, 63, 65, 65, 65, 65, 74, 74, 89, 89, 90, 77, 77, 77, 77, 82, 88, 88, 88, 88, 90, 90, 90, 90, 96, 96, 96, 96, 96, 100, 100, 100, 103, 103, 103, 103,
    /* CHARANG_48B */ 26, 5, 0, 5, 22, 53, 44, 33, 24, 13, 19, 52, 21, 30, 37, 22, 28, 37, 37, 43, 60, 63, 41, 31, 25, 25, 30, 30, 51, 52, 42, 42, 47, 47, 50, 52, 50, 36, 36, 36, 39, 42, 42, 51, 53, 78, 74, 73, 68, 68, 64, 64, 53, 53, 53, 53, 54, 54, 55, 73, 84, 83, 83, 76, 76, 76, 76, 79, 79, 79, 77, 77, 77, 77, 99, 99, 99, 99,
    /* CHARANG_58 */ 20, 4, 1, 10, 37, 45, 37, 20, 13, 22, 31, 18, 32, 38, 32, 55, 27, 27, 37, 67, 42, 30, 24, 24, 32, 61, 64, 36, 36, 43, 53, 52, 52, 52, 55, 55, 47, 43, 43, 43, 49, 59, 59, 59, 59, 63, 63, 65, 65, 72, 68, 68, 66, 66, 66, 66, 85, 85, 85,
    /* CHARANG_72 */ 15, 2, 10, 34, 24, 35, 52, 36, 18, 26, 47, 43, 40, 39, 35, 26, 42, 54, 53, 52, 47, 42, 42, 52, 46, 44, 37, 37, 43, 43, 50, 72, 68, 68, 68, 73, 73, 66, 66, 54, 54,
    /* CHARANG_80 */ 1, 1, 19, 13, 41, 49, 51, 34, 35, 85, 45, 35, 27, 37, 40, 67, 42, 42, 64, 64, 66, 65, 65, 72,
    /* CHARANG_94 */ 0, 0, 19, 13,
    /* VOXLEAD_0 */ 7, 24, 45, 96, 71, 108, 92, 255, 96, 120, 79, 255, 85, 110, 115, 119, 84,
    /* VOXLEAD_95 */ 9, 29,
    /* BASSLEAD_0 */ 0, 12, 19, 24, 28, 31, 34, 36, 38, 40, 42, 44, 45, 46, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 58, 59, 60, 61, 62, 62, 63, 64, 64, 64, 65, 66, 66, 67, 68, 68, 69, 70, 70, 71, 72, 72, 73, 73, 74, 75, 75, 76, 76, 77, 78, 78, 79, 79, 80, 80, 81, 81, 82, 83, 83, 84, 84, 85, 86, 86, 87, 87, 88, 88, 89, 89, 90, 90, 91, 91, 92, 93, 93, 94, 94, 95, 95, 96, 96, 97, 97, 98, 98, 99, 99, 100, 100, 101, 102, 102, 102, 102, 103, 103, 104, 104, 105, 105, 106, 106, 107, 107, 108, 108, 108, 109, 109, 110, 110, 111, 111, 112, 112, 113, 113, 113, 186, 48, 166, 29, 148, 11, 130, 249, 112, 231, 94, 213, 76, 195, 58, 177, 40, 159, 22, 141, 4, 123, 242, 105, 224, 87, 206, 69, 188, 52, 171, 34, 153, 153, 16, 135, 254, 117, 236, 100, 219, 82, 201, 64, 183, 46, 166, 29, 148, 11, 130, 250, 113, 232, 95, 215, 78, 197, 60, 180, 43, 162, 26, 145, 8, 127, 247, 110, 229, 93, 212, 75, 195, 58, 178, 41, 160, 24, 143, 7, 126, 246, 109, 229, 92, 212, 75, 195, 58, 178, 41, 161, 24, 144, 8, 127, 247, 110, 230, 93, 93, 213, 77, 196, 60, 180, 44, 163, 28, 147, 11, 130, 250, 114, 234, 97, 217, 81, 201, 65, 184, 47, 167, 32, 151, 135, 135,
    /* BASSLEAD_43 */ 1, 12, 20, 25, 29, 32, 35, 37, 39, 41, 43, 44, 46, 47, 49, 50, 51, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 64, 65, 66, 67, 67, 68, 69, 70, 71, 71, 72, 73, 74, 74, 75, 76, 77, 77, 78, 79, 80, 81, 81, 82, 82, 83, 83, 84, 85, 85, 86, 87, 88, 88, 89, 89, 90, 90, 91, 91, 91, 92, 92, 93, 94, 94, 95, 96, 96, 97, 97, 97, 97, 98, 98, 98, 99, 99, 100, 100, 101, 102, 103, 103, 104, 104, 104, 104, 104, 105, 105, 105, 105, 106, 107, 107, 108, 109, 110, 110, 111, 111, 111, 111, 112, 112, 113, 113, 114, 115, 116, 118, 118, 118, 118, 118,
    /* BASSLEAD_55 */ 0, 12, 19, 24, 28, 31, 34, 37, 39, 41, 43, 45, 46, 48, 49, 50, 52, 53, 54, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 92, 93, 95, 96, 97, 98, 100,
    /* BASSLEAD_66 */ 0, 12, 19, 24, 29, 32, 36, 38, 41, 43, 46, 48, 50, 52, 54, 56, 57, 59, 60, 62, 63, 64, 65, 67, 67, 68, 69, 70, 71, 72, 72, 73, 74, 74, 75,
    /* BASSLEAD_82 */ 0, 12, 19, 24, 28, 32, 35, 38, 40, 43,
};
#endif
#if MM_FIT_CHROM
static const unsigned char fit_db_chrom[455] = {
    /* CELESTA_0 */ 0, 108, 255, 82, 109, 255, 255, 255, 255, 255, 255, 255, 101,
    /* CELESTA_0P0 */ 0,
    /* CELESTA_0X */ 255, 62, 54,
    /* CELESTA_0Y */ 255, 255, 255, 255, 68, 65, 91, 83, 82, 108, 115, 68, 73,
    /* CELESTA_0S0 */ 0,
    /* CELESTA_0S1 */ 0,
    /* CELESTA_97 */ 5, 88,
    /* GLOCK_0 */ 14, 110, 255, 255, 118, 255, 44, 119, 255, 255, 40,
    /* GLOCK_0P0 */ 0,
    /* GLOCK_0P1 */ 0,
    /* GLOCK_0P2 */ 0,
    /* GLOCK_0X */ 5, 51, 95,
    /* GLOCK_0Y */ 255, 255, 255, 79, 30, 27, 9, 28, 19, 16, 0,
    /* GLOCK_0S0 */ 0,
    /* GLOCK_0S1 */ 0,
    /* GLOCK_0S2 */ 0,
    /* GLOCK_0S3 */ 0,
    /* GLOCK_96 */ 6, 99, 94, 114,
    /* GLOCK_96P0 */ 0,
    /* GLOCK_96P1 */ 0,
    /* MUSICBOX_12 */ 12, 21, 56, 37, 87, 77, 120, 102, 108, 110,
    /* VIBRA_0 */ 3, 111, 91, 45,
    /* VIBRA_0X */ 10, 99, 82,
    /* VIBRA_0Y */ 255, 255, 255, 33, 118, 117, 117, 255, 255, 93, 255, 255, 88, 255, 100, 255, 255, 255, 90, 255, 255, 66, 255, 255, 255, 255, 255, 255, 117, 70, 255, 105,
    /* VIBRA_70 */ 9, 105, 97, 60, 112,
    /* VIBRA_70X */ 4, 80, 82,
    /* VIBRA_70Y */ 255, 255, 255, 31, 255, 108, 255, 113, 96, 255, 255, 255, 68, 255, 114,
    /* VIBRA_91 */ 7, 85, 86, 43,
    /* MARIMBA_0 */ 8, 88, 58, 56, 71, 100, 96, 104, 86, 97, 115, 255, 255, 255, 255, 255, 98, 98, 255, 255, 255, 255, 255, 255, 255, 116, 116,
    /* MARIMBA_0X */ 4, 66, 34,
    /* MARIMBA_0Y */ 255, 255, 255, 8, 37, 81, 59, 61, 23, 39, 54, 89, 78, 95, 82, 91, 78, 49, 108, 88, 255, 255, 255, 255, 255, 103, 49, 85, 116, 112, 94, 255, 101, 117, 107, 104, 103, 84, 96, 255, 117, 255, 255, 107, 110, 94, 113, 255, 255, 98, 118, 104, 255, 255, 117, 255, 105, 111, 255, 102, 118, 255, 109,
    /* MARIMBA_55 */ 13, 87, 85, 71, 90, 120, 255, 255, 119, 255, 255, 255, 255, 255, 255, 114,
    /* MARIMBA_55X */ 2, 90, 48,
    /* MARIMBA_55Y */ 255, 255, 255, 8, 75, 105, 113, 94, 85, 77, 99, 255, 119, 104, 255, 58, 91, 255, 102, 111, 113, 110, 104, 113, 91, 255, 255, 255, 102, 102, 99, 255, 112, 111, 255, 255, 255, 99, 117,
    /* MARIMBA_90 */ 19, 95, 90, 77,
    /* XYLO_0 */ 11, 105, 119,
    /* XYLO_0X */ 3, 113, 54,
    /* XYLO_0Y */ 255, 255, 255, 92, 78, 57, 63, 85, 57, 59, 58, 40, 63, 53, 36, 73, 80, 67, 81, 114, 73, 80, 84, 82, 95,
    /* XYLO_88 */ 7, 94, 86, 119, 105,
    /* TUBEBELL_0 */ 255, 61, 255, 118,
    /* TUBEBELL_0P0 */ 0,
    /* TUBEBELL_0P1 */ 0,
    /* TUBEBELL_0P2 */ 0,
    /* TUBEBELL_0X */ 88, 46, 10,
    /* TUBEBELL_0Y */ 255, 255, 255, 0, 40, 73, 102, 87, 64,
    /* TUBEBELL_0S0 */ 0,
    /* TUBEBELL_0S1 */ 0,
    /* DULCIMER_0 */ 9, 14, 13, 27, 63, 10, 28, 29, 54, 39, 21, 31, 43, 67, 62, 27, 37, 37, 51, 42, 42, 55, 54, 54, 46, 46, 71, 84, 64, 64, 70, 89, 89,
    /* DULCIMER_67 */ 0, 8, 20, 59, 28, 25, 68, 30, 42, 74, 33, 38, 62, 32, 53, 82, 55, 52, 47, 47, 65, 76, 76, 80, 86,
    /* DULCIMER_90 */ 0, 9, 22, 60, 37,
    /* DULCIMER_0B */ 1, 18, 54, 38, 48, 74, 43, 46, 35, 77, 63, 81, 88, 60, 56, 70, 47, 44, 44, 56, 56, 59, 81, 81, 85, 85,
    /* DULCIMER_86 */ 2, 18, 59, 37, 49, 46,
};
#endif
#if MM_FIT_PADS
static const unsigned char fit_db_pads[313] = {
    /* FANTASIA_0 */ 0, 25, 29, 30, 43, 50, 52, 51, 57, 59, 56, 63, 65, 68, 68, 68, 74, 72, 76, 76, 75, 76, 85, 84, 91, 93,
    /* FANTASIA_62 */ 8, 23, 33, 37, 41, 43, 52, 58, 59, 63, 64, 71, 79,
    /* FANTASIA_74 */ 13, 28, 31, 45, 54,
    /* FANTASIA_93 */ 9,
    /* FANTASIA_0B */ 255, 255, 255, 255, 255, 255, 94, 13, 94, 100, 107, 111, 110, 94, 114, 73, 102, 87, 40, 255, 114,
    /* SPACEVOX_0 */ 7, 24, 45, 96, 71, 108, 92, 255, 96, 120, 79, 255, 85, 110, 115, 119, 84,
    /* SPACEVOX_94 */ 9, 29,
    /* METALPAD_0 */ 4, 31, 23, 33, 48, 77, 44, 34, 44, 68, 95, 61, 54, 39, 55, 78, 73, 64, 61, 61, 77, 92, 73, 69, 69, 64, 64, 88, 79, 65, 65, 72, 80, 78, 78, 78, 85, 85, 85, 107, 81, 81, 81, 99, 85,
    /* METALPAD_62 */ 9, 14, 13, 27, 63, 10, 28, 29, 54, 39, 21, 31, 43, 67, 62, 27, 37, 37, 51, 42, 42, 55, 54, 54, 46, 46, 71, 84, 64, 64, 70, 89, 89,
    /* METALPAD_67 */ 0, 8, 20, 59, 28, 25, 68, 30, 42, 74, 33, 38, 62, 32, 53, 82, 55, 52, 47, 47, 65, 76, 76, 80, 86,
    /* METALPAD_88 */ 0, 9, 22, 60, 37,
    /* HALOPAD_0 */ 0, 54, 70, 117,
    /* HALOPAD_70 */ 14, 42, 90, 255, 255, 102,
    /* BRIGHT_0X */ 5, 8, 26, 68, 47, 72, 62, 78, 69, 72, 60, 77, 50, 74, 73, 74, 58,
    /* BRIGHT_95X */ 4, 17,
    /* BRIGHT_0XB */ 47, 255, 57, 21, 46, 6, 62, 15, 62, 25, 58, 37, 82, 41, 73, 255, 71, 53, 65, 41, 65, 34, 67, 66, 79, 42, 255, 46, 255, 55, 255, 63, 81, 52, 255, 51, 83, 59, 255, 64, 255, 57, 255, 62, 83, 73, 255, 91, 255, 76, 85,
    /* BRIGHT_50X */ 62, 4, 64, 21, 60, 26, 64, 13, 62, 23, 62, 35, 65, 34, 60, 32, 68, 39, 67, 39, 74, 58, 81, 52, 88, 47, 81,
    /* BRIGHT_62X */ 73, 2, 59, 8, 61, 14, 56, 17, 54, 36, 66, 47,
    /* BRIGHT_81X */ 4,
};
#endif
#if MM_FIT_PERC
static const unsigned char fit_db_perc[151] = {
    /* TINKLE_0 */ 31, 105, 100, 107, 35,
    /* TINKLE_0P0 */ 0,
    /* TINKLE_0P1 */ 0,
    /* TINKLE_0X */ 28, 67, 33,
    /* TINKLE_0Y */ 255, 255, 255, 84, 0,
    /* TINKLE_0S0 */ 0,
    /* AGOGO_0 */ 255, 63, 255, 255, 102, 255, 255, 72, 107,
    /* AGOGO_0P0 */ 0,
    /* AGOGO_0P1 */ 0,
    /* AGOGO_0X */ 255, 0,
    /* AGOGO_0Y */ 255, 255, 255, 84, 86, 54, 73, 9, 32, 83, 74, 99, 41, 27, 65, 82, 91, 84, 58,
    /* AGOGO_0S0 */ 0,
    /* STEELDRUM_0 */ 31, 27, 86, 50, 255, 100, 255, 100,
    /* STEELDRUM_0P0 */ 0,
    /* STEELDRUM_0X */ 14, 0, 59,
    /* STEELDRUM_0Y */ 255, 255, 255, 14, 51, 49, 78, 77, 76, 98, 97, 99,
    /* STEELDRUM_0S0 */ 0,
    /* STEELDRUM_0S1 */ 0,
    /* STEELDRUM_0S2 */ 0,
    /* STEELDRUM_0S3 */ 0,
    /* STEELDRUM_0S4 */ 0,
    /* STEELDRUM_91 */ 26, 24, 82, 49, 114, 96,
    /* STEELDRUM_91P0 */ 0,
    /* STEELDRUM_91P1 */ 0,
    /* STEELDRUM_91X */ 2, 1, 40,
    /* STEELDRUM_91Y */ 255, 255, 255, 7, 58, 58, 69,
    /* STEELDRUM_91S0 */ 0,
    /* STEELDRUM_91S1 */ 0,
    /* STEELDRUM_91S2 */ 0,
    /* STEELDRUM_91S3 */ 0,
    /* MELTOM_0 */ 23, 74, 89,
    /* MELTOM_0P0 */ 0,
    /* MELTOM_0P1 */ 0,
    /* MELTOM_0X */ 1,
    /* MELTOM_0S0 */ 0,
    /* MELTOM_0S1 */ 0,
    /* MELTOM_0S2 */ 0,
    /* WOODBLK_0 */ 23, 76, 83, 88, 91, 83, 68, 105,
    /* WOODBLK_0P0 */ 0,
    /* WOODBLK_0P1 */ 0,
    /* WOODBLK_0P2 */ 0,
    /* WOODBLK_0X */ 1,
    /* TAIKO_0 */ 7, 83, 75, 81, 79, 85, 112, 102, 97, 108, 255, 113, 255, 255, 116, 115, 255, 255, 113, 255, 109,
    /* TAIKO_0X */ 5,
    /* TAIKO_0S0 */ 0,
    /* TAIKO_0S1 */ 0,
    /* TAIKO_0S2 */ 0,
    /* TAIKO_0S3 */ 0,
    /* SYNDRUM_0 */ 0, 87, 74,
    /* SYNDRUM_0X */ 28,
};
#endif
#if MM_FIT_SFX
static const unsigned char fit_db_sfx[61] = {
    /* BREATHNZ_0 */ 1, 52, 51, 64, 64, 66, 61, 46, 48, 69, 66, 75, 68, 61, 48, 69, 72, 89, 59, 80, 87, 91, 96, 90,
    /* BREATHNZ_0P0 */ 0,
    /* BREATHNZ_0P1 */ 0,
    /* BREATHNZ_0P2 */ 0,
    /* BREATHNZ_0X */ 24,
    /* BREATHNZ_0S0 */ 0,
    /* BREATHNZ_0S1 */ 0,
    /* BREATHNZ_0S2 */ 0,
    /* BREATHNZ_0S3 */ 0,
    /* BREATHNZ_0S4 */ 0,
    /* BREATHNZ_0S5 */ 0,
    /* BREATHNZ_0B */ 0, 73, 7, 58, 26, 63, 54, 85, 81, 109, 85, 115, 97, 115,
    /* BREATHNZ_0S0B */ 0,
    /* BREATHNZ_72 */ 0, 51, 19, 58, 53, 68, 80, 98,
    /* BREATHNZ_72S0 */ 0,
    /* BREATHNZ_100 */ 0, 58,
    /* SINE */ 0,
};
#endif
#if MM_FIT_DRUMS
static const unsigned char fit_db_drums[1] = {

};
#endif
#if MM_FIT_DRUMS2
static const unsigned char fit_db_drums2[1] = {

};
#endif
static const unsigned char *const fit_fam_db[] = {
#if MM_FIT_PIANO
    fit_db_piano,
#else
    NULL,
#endif
#if MM_FIT_GUITAR
    fit_db_guitar,
#else
    NULL,
#endif
#if MM_FIT_BASS
    fit_db_bass,
#else
    NULL,
#endif
#if MM_FIT_STRINGS
    fit_db_strings,
#else
    NULL,
#endif
#if MM_FIT_BRASS
    fit_db_brass,
#else
    NULL,
#endif
#if MM_FIT_REED
    fit_db_reed,
#else
    NULL,
#endif
#if MM_FIT_PIPE
    fit_db_pipe,
#else
    NULL,
#endif
#if MM_FIT_ORGAN
    fit_db_organ,
#else
    NULL,
#endif
#if MM_FIT_LEAD
    fit_db_lead,
#else
    NULL,
#endif
#if MM_FIT_CHROM
    fit_db_chrom,
#else
    NULL,
#endif
#if MM_FIT_PADS
    fit_db_pads,
#else
    NULL,
#endif
#if MM_FIT_PERC
    fit_db_perc,
#else
    NULL,
#endif
#if MM_FIT_SFX
    fit_db_sfx,
#else
    NULL,
#endif
#if MM_FIT_DRUMS
    fit_db_drums,
#else
    NULL,
#endif
#if MM_FIT_DRUMS2
    fit_db_drums2,
#else
    NULL,
#endif
};
static const FitWave fit_waves[] = {
#if MM_FIT_PIANO
    {0, 32, 0 | GM_FIT_PHASES, 7809},   /* GRAND_0 */
    {64, 32, 0 | GM_FIT_PHASES, 7809},   /* GRAND_0X */
    {128, 24, 0 | GM_FIT_PHASES, 9028},   /* GRAND_39 */
    {176, 25, 0 | GM_FIT_PHASES, 9028},   /* GRAND_39X */
    {226, 18, 0 | GM_FIT_RANDPH, 5702},   /* GRAND_45 */
    {244, 18, 0 | GM_FIT_RANDPH, 5702},   /* GRAND_45X */
    {262, 16, 0 | GM_FIT_RANDPH, 11505},   /* GRAND_52 */
    {278, 17, 0 | GM_FIT_RANDPH, 11505},   /* GRAND_52X */
    {295, 10, 0 | GM_FIT_RANDPH, 10483},   /* GRAND_58 */
    {305, 12, 0 | GM_FIT_RANDPH, 10483},   /* GRAND_58X */
    {317, 8, 0 | GM_FIT_RANDPH, 13898},   /* GRAND_65 */
    {325, 10, 0 | GM_FIT_RANDPH, 13898},   /* GRAND_65X */
    {335, 6, 0 | GM_FIT_RANDPH, 18128},   /* GRAND_70 */
    {341, 8, 0 | GM_FIT_RANDPH, 18128},   /* GRAND_70X */
    {349, 2, 0 | GM_FIT_RANDPH, 29502},   /* GRAND_81 */
    {351, 4, 0 | GM_FIT_RANDPH, 29502},   /* GRAND_81X */
    {355, 2, 0 | GM_FIT_RANDPH, 26352},   /* GRAND_87 */
    {357, 3, 0 | GM_FIT_RANDPH, 26352},   /* GRAND_87X */
    {360, 23, 0 | GM_FIT_RANDPH, 13736},   /* EPIANO1_0 */
    {383, 18, 0 | GM_FIT_RANDPH, 22168},   /* EPIANO1_0B */
    {401, 23, 0 | GM_FIT_RANDPH, 19254},   /* EPIANO1_42 */
    {424, 23, 0 | GM_FIT_RANDPH, 24531},   /* EPIANO1_52 */
    {447, 18, 0 | GM_FIT_RANDPH, 22025},   /* EPIANO1_57 */
    {465, 19, 0 | GM_FIT_RANDPH, 27032},   /* EPIANO1_62 */
    {484, 18, 0 | GM_FIT_RANDPH, 17895},   /* EPIANO1_62B */
    {502, 18, 0 | GM_FIT_RANDPH, 22536},   /* EPIANO1_66 */
    {520, 19, 0 | GM_FIT_RANDPH, 10275},   /* EPIANO1_69 */
    {539, 17, 0 | GM_FIT_RANDPH, 26959},   /* EPIANO1_71 */
    {556, 4, 0 | GM_FIT_RANDPH, 9893},   /* EPIANO1_91 */
    {560, 5, 0 | GM_FIT_RANDPH, 28549},   /* EPIANO1_92 */
    {565, 29, 0 | GM_FIT_RANDPH, 12074},   /* EPIANO2_0 */
    {594, 29, 0 | GM_FIT_RANDPH, 14110},   /* EPIANO2_54 */
    {623, 29, 0 | GM_FIT_RANDPH, 13516},   /* EPIANO2_64 */
    {652, 15, 0 | GM_FIT_RANDPH, 8497},   /* EPIANO2_70 */
    {667, 15, 0 | GM_FIT_RANDPH, 10630},   /* EPIANO2_79 */
    {682, 4, 0 | GM_FIT_RANDPH, 14450},   /* EPIANO2_95 */
    {686, 63, 0 | GM_FIT_RANDPH, 10499},   /* HARPSI_0 */
    {749, 63, 0 | GM_FIT_RANDPH, 10537},   /* HARPSI_48 */
    {812, 40, 0 | GM_FIT_RANDPH, 13449},   /* HARPSI_56 */
    {852, 24, 0 | GM_FIT_RANDPH, 15738},   /* HARPSI_68 */
    {876, 11, 0 | GM_FIT_RANDPH, 10551},   /* HARPSI_81 */
    {887, 4, 0 | GM_FIT_RANDPH, 16928},   /* HARPSI_94 */
    {891, 32, 0 | GM_FIT_RANDPH, 3745},   /* CLAVI_0 */
    {923, 32, 0 | GM_FIT_RANDPH, 4870},   /* CLAVI_36 */
    {955, 32, 0 | GM_FIT_RANDPH, 5328},   /* CLAVI_42 */
    {987, 32, 0 | GM_FIT_RANDPH, 8419},   /* CLAVI_49 */
    {1019, 32, 0 | GM_FIT_RANDPH, 12346},   /* CLAVI_56 */
    {1051, 32, 0 | GM_FIT_RANDPH, 15069},   /* CLAVI_60 */
    {1083, 24, 0 | GM_FIT_RANDPH, 16072},   /* CLAVI_67 */
    {1107, 4, 0 | GM_FIT_RANDPH, 14791},   /* CLAVI_86 */
#endif
#if MM_FIT_GUITAR
    {0, 31, 1, 14985},   /* NYLON_0 */
    {31, 32, 1, 12766},   /* NYLON_54 */
    {63, 21, 1, 18304},   /* NYLON_57 */
    {84, 23, 1, 13025},   /* NYLON_63 */
    {107, 26, 1, 16711},   /* NYLON_66 */
    {133, 22, 1, 14472},   /* NYLON_70 */
    {155, 17, 1, 13252},   /* NYLON_75 */
    {172, 5, 1, 16753},   /* NYLON_98 */
    {177, 32, 1, 8311},   /* CLEAN_0 */
    {209, 32, 1, 7488},   /* CLEAN_48 */
    {241, 32, 1, 6068},   /* CLEAN_60 */
    {273, 30, 1, 5641},   /* CLEAN_64 */
    {303, 21, 1, 7919},   /* CLEAN_69 */
    {324, 4, 1, 14791},   /* CLEAN_94 */
    {328, 32, 1, 4909},   /* OVERDRIVE_0 */
    {360, 32, 1, 6567},   /* OVERDRIVE_45 */
    {392, 32, 1, 7672},   /* OVERDRIVE_50 */
    {424, 32, 1, 9524},   /* OVERDRIVE_55 */
    {456, 32, 1, 7005},   /* OVERDRIVE_59 */
    {488, 27, 1, 12308},   /* OVERDRIVE_64 */
    {515, 20, 1, 13385},   /* OVERDRIVE_69 */
    {535, 16, 1, 9686},   /* OVERDRIVE_75 */
    {551, 15, 1, 22588},   /* OVERDRIVE_75B */
    {566, 4, 1, 24422},   /* OVERDRIVE_93 */
    {570, 4, 1, 8941},   /* OVERDRIVE_94 */
    {574, 32, 1, 12470},   /* DISTORT_0 */
    {606, 32, 1, 13568},   /* DISTORT_43 */
    {638, 32, 1, 9941},   /* DISTORT_48 */
    {670, 32, 1, 10659},   /* DISTORT_53 */
    {702, 32, 1, 15575},   /* DISTORT_57 */
    {734, 31, 1, 13577},   /* DISTORT_62 */
    {765, 23, 1, 16901},   /* DISTORT_67 */
    {788, 32, 1, 4220},   /* SHAMISEN_0 */
    {820, 32, 1, 4220},   /* SHAMISEN_0X */
    {852, 18, 1, 6322},   /* SHAMISEN_56 */
    {870, 32, 1, 6322},   /* SHAMISEN_56X */
    {902, 15, 1, 7811},   /* SHAMISEN_60 */
    {917, 32, 1, 7811},   /* SHAMISEN_60X */
    {949, 10, 1, 7919},   /* SHAMISEN_68 */
    {959, 23, 1, 7919},   /* SHAMISEN_68X */
    {982, 7, 1, 11065},   /* SHAMISEN_92 */
    {989, 4, 1, 9522},   /* SHAMISEN_101 */
    {993, 32, 1, 10072},   /* KOTO_0 */
    {1025, 32, 1, 10072},   /* KOTO_0X */
    {1057, 29, 1, 6796},   /* KOTO_59 */
    {1086, 32, 1, 6796},   /* KOTO_59X */
    {1118, 21, 1, 10570},   /* KOTO_65 */
    {1139, 27, 1, 10570},   /* KOTO_65X */
    {1166, 5, 1, 16787},   /* KOTO_97 */
#endif
#if MM_FIT_BASS
    {0, 32, 2 | GM_FIT_PHASES, 6261},   /* FINGER_0 */
    {64, 21, 2 | GM_FIT_RANDPH, 6437},   /* FINGER_66 */
    {85, 4, 2 | GM_FIT_RANDPH, 9084},   /* FINGER_88 */
#endif
#if MM_FIT_STRINGS
    {0, 32, 3 | GM_FIT_RANDPH, 16513},   /* VIOLIN_0 */
    {32, 32, 3 | GM_FIT_RANDPH, 15049},   /* VIOLIN_61 */
    {64, 27, 3 | GM_FIT_RANDPH, 18110},   /* VIOLIN_67 */
    {91, 20, 3 | GM_FIT_RANDPH, 16515},   /* VIOLIN_71 */
    {111, 14, 3 | GM_FIT_RANDPH, 16763},   /* VIOLIN_76 */
    {125, 10, 3 | GM_FIT_RANDPH, 22618},   /* VIOLIN_81 */
    {135, 9, 3 | GM_FIT_RANDPH, 17090},   /* VIOLIN_86 */
    {144, 4, 3 | GM_FIT_RANDPH, 19880},   /* VIOLIN_97 */
    {148, 19, 3 | GM_FIT_RANDPH, 6678},   /* ENS_0 */
    {167, 10, 3 | GM_FIT_RANDPH, 1646},   /* ENS_68 */
    {177, 5, 3 | GM_FIT_RANDPH, 646},   /* ENS_80 */
    {182, 32, 3 | GM_FIT_PHASES, 21128},   /* CELLOLOW_0 */
    {246, 10, 3 | GM_FIT_RANDPH, 20022},   /* TIMPANI_0 */
    {256, 1, 3, 1013},   /* TIMPANI_0P0 */
    {257, 1, 3, 375},   /* TIMPANI_0P1 */
    {258, 1, 3, 302},   /* TIMPANI_0P2 */
    {259, 1, 3 | GM_FIT_RANDPH, 20022},   /* TIMPANI_0X */
    {260, 1, 3, 14202},   /* TIMPANI_0S0 */
    {261, 1, 3, 2184},   /* TIMPANI_0S1 */
    {262, 63, 3 | GM_FIT_PHASES, 1038},   /* CHOIR_12 */
    {388, 37, 3 | GM_FIT_RANDPH, 3742},   /* CHOIR_43 */
    {425, 34, 3 | GM_FIT_RANDPH, 1742},   /* CHOIR_50 */
    {459, 25, 3 | GM_FIT_RANDPH, 2290},   /* CHOIR_56 */
    {484, 15, 3 | GM_FIT_RANDPH, 1588},   /* CHOIR_62 */
    {499, 8, 3 | GM_FIT_RANDPH, 3083},   /* CHOIR_70 */
    {507, 6, 3 | GM_FIT_RANDPH, 1912},   /* CHOIR_80 */
    {513, 22, 3 | GM_FIT_RANDPH, 5588},   /* CHOIR_0 */
    {535, 15, 3 | GM_FIT_RANDPH, 13071},   /* CHOIR_53 */
    {550, 11, 3 | GM_FIT_RANDPH, 7430},   /* CHOIR_59 */
    {561, 8, 3 | GM_FIT_RANDPH, 6928},   /* CHOIR_63 */
    {569, 7, 3 | GM_FIT_RANDPH, 6355},   /* CHOIR_66 */
    {576, 6, 3 | GM_FIT_RANDPH, 13558},   /* CHOIR_70B */
    {582, 4, 3 | GM_FIT_RANDPH, 14996},   /* CHOIR_74 */
    {586, 1, 3 | GM_FIT_RANDPH, 9316},   /* CHOIR_97 */
    {587, 127, 3, 14309},   /* ORCHHIT_0 */
    {714, 127, 3, 14309},   /* ORCHHIT_0X */
#endif
#if MM_FIT_BRASS
    {0, 32, 4 | GM_FIT_RANDPH, 6929},   /* TROMBONE_0 */
    {32, 32, 4 | GM_FIT_RANDPH, 8079},   /* TROMBONE_55 */
    {64, 31, 4 | GM_FIT_RANDPH, 8647},   /* TROMBONE_60 */
    {95, 27, 4 | GM_FIT_RANDPH, 10718},   /* TROMBONE_65 */
    {122, 21, 4 | GM_FIT_RANDPH, 10661},   /* TROMBONE_70 */
    {143, 2, 4 | GM_FIT_RANDPH, 14046},   /* TROMBONE_96 */
    {145, 32, 4 | GM_FIT_RANDPH, 2582},   /* TRUMPET_12 */
    {177, 27, 4 | GM_FIT_RANDPH, 3004},   /* TRUMPET_57 */
    {204, 23, 4 | GM_FIT_RANDPH, 4160},   /* TRUMPET_64 */
    {227, 21, 4 | GM_FIT_RANDPH, 4506},   /* TRUMPET_68 */
    {248, 15, 4 | GM_FIT_RANDPH, 9447},   /* TRUMPET_72 */
    {263, 12, 4 | GM_FIT_RANDPH, 7917},   /* TRUMPET_76 */
    {275, 9, 4 | GM_FIT_RANDPH, 8074},   /* TRUMPET_82 */
#endif
#if MM_FIT_REED
    {0, 32, 5 | GM_FIT_PHASES, 7554},   /* TENORSAX_0 */
    {64, 32, 5 | GM_FIT_RANDPH, 5979},   /* TENORSAX_50 */
    {96, 32, 5 | GM_FIT_RANDPH, 12263},   /* TENORSAX_54 */
    {128, 32, 5 | GM_FIT_RANDPH, 8649},   /* TENORSAX_60 */
    {160, 29, 5 | GM_FIT_RANDPH, 10113},   /* TENORSAX_65 */
    {189, 16, 5 | GM_FIT_RANDPH, 13346},   /* TENORSAX_70 */
    {205, 19, 5 | GM_FIT_RANDPH, 10240},   /* TENORSAX_83 */
    {224, 32, 5 | GM_FIT_RANDPH, 14886},   /* CLARINET_0 */
    {256, 32, 5 | GM_FIT_RANDPH, 12685},   /* CLARINET_59 */
    {288, 24, 5 | GM_FIT_RANDPH, 17555},   /* CLARINET_64 */
    {312, 22, 5 | GM_FIT_RANDPH, 18415},   /* CLARINET_69 */
    {334, 18, 5 | GM_FIT_RANDPH, 15373},   /* CLARINET_73 */
    {352, 15, 5 | GM_FIT_RANDPH, 25266},   /* CLARINET_76 */
    {367, 14, 5 | GM_FIT_RANDPH, 16490},   /* CLARINET_80 */
    {381, 4, 5 | GM_FIT_RANDPH, 17463},   /* CLARINET_97 */
    {385, 32, 5 | GM_FIT_PHASES, 4230},   /* BARILOW_0 */
    {449, 94, 5 | GM_FIT_RANDPH, 8542},   /* BAGPIPE_0 */
    {543, 26, 5 | GM_FIT_RANDPH, 11299},   /* BAGPIPE_58 */
    {569, 5, 5 | GM_FIT_RANDPH, 11315},   /* BAGPIPE_87 */
    {574, 4, 5 | GM_FIT_RANDPH, 20813},   /* BAGPIPE_103 */
    {578, 115, 5 | GM_FIT_RANDPH, 11975},   /* BAGPIPE_0B */
    {693, 26, 5 | GM_FIT_RANDPH, 12071},   /* BAGPIPE_58B */
    {719, 5, 5 | GM_FIT_RANDPH, 16231},   /* BAGPIPE_87B */
    {724, 4, 5 | GM_FIT_RANDPH, 17796},   /* BAGPIPE_103B */
#endif
#if MM_FIT_PIPE
    {0, 21, 6 | GM_FIT_RANDPH, 10423},   /* FLUTE_0 */
    {21, 23, 6 | GM_FIT_RANDPH, 13714},   /* FLUTE_61 */
    {44, 16, 6 | GM_FIT_RANDPH, 15734},   /* FLUTE_66 */
    {60, 19, 6 | GM_FIT_RANDPH, 14170},   /* FLUTE_69 */
    {79, 15, 6 | GM_FIT_RANDPH, 11862},   /* FLUTE_72 */
    {94, 11, 6 | GM_FIT_RANDPH, 18871},   /* FLUTE_77 */
    {105, 10, 6 | GM_FIT_RANDPH, 16686},   /* FLUTE_81 */
    {115, 7, 6 | GM_FIT_RANDPH, 21373},   /* FLUTE_85 */
    {122, 5, 6 | GM_FIT_RANDPH, 18375},   /* FLUTE_90 */
    {127, 3, 6 | GM_FIT_RANDPH, 17134},   /* FLUTE_95 */
    {130, 27, 6 | GM_FIT_RANDPH, 17952},   /* TWHISTLE_0 */
    {157, 4, 6 | GM_FIT_RANDPH, 2888},   /* TWHISTLE_102 */
#endif
#if MM_FIT_ORGAN
    {0, 61, 7 | GM_FIT_RANDPH, 11837},   /* DRAWBAR_0 */
    {61, 20, 7 | GM_FIT_RANDPH, 10342},   /* DRAWBAR_92 */
    {81, 9, 7 | GM_FIT_RANDPH, 11332},   /* DRAWBAR_105 */
    {90, 9, 7 | GM_FIT_RANDPH, 6690},   /* PERCORG_0 */
    {99, 9, 7 | GM_FIT_RANDPH, 10969},   /* PERCORG_81 */
    {108, 9, 7 | GM_FIT_PHASES, 6690},   /* ROCKORG_0 */
    {126, 21, 7 | GM_FIT_RANDPH, 8333},   /* ROCKORG_0B */
    {147, 11, 7 | GM_FIT_RANDPH, 13804},   /* ROCKORG_59 */
    {158, 8, 7 | GM_FIT_RANDPH, 6227},   /* ROCKORG_67 */
    {166, 4, 7 | GM_FIT_RANDPH, 13283},   /* ROCKORG_77 */
    {170, 11, 7 | GM_FIT_RANDPH, 17877},   /* ROCKORG_86 */
    {181, 120, 7 | GM_FIT_PHASES, 15147},   /* CHURCH_0 */
    {421, 78, 7 | GM_FIT_PHASES, 11039},   /* CHURCH_57 */
    {577, 38, 7 | GM_FIT_RANDPH, 8496},   /* CHURCH_69 */
    {615, 13, 7 | GM_FIT_RANDPH, 8783},   /* CHURCH_81 */
    {628, 9, 7 | GM_FIT_RANDPH, 9103},   /* CHURCH_95 */
    {637, 45, 7 | GM_FIT_RANDPH, 8181},   /* REEDORG_0 */
    {682, 28, 7 | GM_FIT_RANDPH, 6934},   /* REEDORG_0B */
    {710, 35, 7 | GM_FIT_RANDPH, 10314},   /* REEDORG_56 */
    {745, 22, 7 | GM_FIT_RANDPH, 7501},   /* REEDORG_59 */
    {767, 14, 7 | GM_FIT_RANDPH, 13995},   /* REEDORG_61 */
    {781, 26, 7 | GM_FIT_RANDPH, 11839},   /* REEDORG_62 */
    {807, 18, 7 | GM_FIT_RANDPH, 18695},   /* REEDORG_68 */
    {825, 11, 7 | GM_FIT_RANDPH, 16861},   /* REEDORG_69 */
    {836, 9, 7 | GM_FIT_RANDPH, 16246},   /* REEDORG_73 */
    {845, 13, 7 | GM_FIT_RANDPH, 13210},   /* REEDORG_74 */
    {858, 7, 7 | GM_FIT_RANDPH, 24276},   /* REEDORG_77 */
    {865, 10, 7 | GM_FIT_RANDPH, 26294},   /* REEDORG_80 */
    {875, 5, 7 | GM_FIT_RANDPH, 21323},   /* REEDORG_81 */
    {880, 5, 7 | GM_FIT_RANDPH, 15364},   /* REEDORG_85 */
    {885, 6, 7 | GM_FIT_RANDPH, 25301},   /* REEDORG_99 */
    {891, 2, 7 | GM_FIT_RANDPH, 24011},   /* REEDORG_106 */
    {893, 28, 7 | GM_FIT_PHASES, 6934},   /* ACCORD_0 */
    {949, 30, 7 | GM_FIT_RANDPH, 10638},   /* HARMON_0 */
    {979, 17, 7 | GM_FIT_RANDPH, 18771},   /* HARMON_60 */
    {996, 12, 7 | GM_FIT_RANDPH, 13163},   /* HARMON_65 */
    {1008, 10, 7 | GM_FIT_RANDPH, 24491},   /* HARMON_71 */
    {1018, 9, 7 | GM_FIT_RANDPH, 15850},   /* HARMON_74 */
    {1027, 2, 7 | GM_FIT_RANDPH, 18797},   /* HARMON_91 */
#endif
#if MM_FIT_LEAD
    {0, 127, 8 | GM_FIT_RANDPH, 28899},   /* SQUARE_0 */
    {127, 78, 8 | GM_FIT_RANDPH, 32675},   /* SQUARE_55 */
    {205, 39, 8 | GM_FIT_RANDPH, 29129},   /* SQUARE_67 */
    {244, 19, 8 | GM_FIT_RANDPH, 26554},   /* SQUARE_79 */
    {263, 6, 8 | GM_FIT_RANDPH, 28015},   /* SQUARE_91 */
    {269, 4, 8 | GM_FIT_RANDPH, 22615},   /* SQUARE_103 */
    {273, 127, 8 | GM_FIT_PHASES, 24046},   /* SAWLEAD_0 */
    {527, 79, 8 | GM_FIT_RANDPH, 20761},   /* SAWLEAD_42 */
    {606, 39, 8 | GM_FIT_RANDPH, 17148},   /* SAWLEAD_55 */
    {645, 19, 8 | GM_FIT_RANDPH, 16910},   /* SAWLEAD_67 */
    {664, 9, 8 | GM_FIT_RANDPH, 18707},   /* SAWLEAD_79 */
    {673, 5, 8 | GM_FIT_RANDPH, 15484},   /* SAWLEAD_91 */
    {678, 4, 8 | GM_FIT_RANDPH, 19566},   /* SAWLEAD_101 */
    {682, 14, 8 | GM_FIT_RANDPH, 16075},   /* CALLIOPE_0 */
    {696, 8, 8 | GM_FIT_RANDPH, 24046},   /* CALLIOPE_77 */
    {704, 2, 8 | GM_FIT_RANDPH, 25982},   /* CALLIOPE_98 */
    {706, 26, 8 | GM_FIT_RANDPH, 9586},   /* CALLIOPE_0B */
    {732, 13, 8 | GM_FIT_RANDPH, 8486},   /* CALLIOPE_60 */
    {745, 5, 8 | GM_FIT_RANDPH, 12037},   /* CALLIOPE_74 */
    {750, 1, 8 | GM_FIT_RANDPH, 10673},   /* CALLIOPE_94 */
    {751, 28, 8 | GM_FIT_RANDPH, 14208},   /* CHIFF_0 */
    {779, 9, 8 | GM_FIT_RANDPH, 17542},   /* CHIFF_69 */
    {788, 2, 8 | GM_FIT_RANDPH, 12725},   /* CHIFF_93 */
    {790, 125, 8 | GM_FIT_PHASES, 12470},   /* CHARANG_0 */
    {1040, 94, 8 | GM_FIT_RANDPH, 13963},   /* CHARANG_43 */
    {1134, 70, 8 | GM_FIT_RANDPH, 9941},   /* CHARANG_48 */
    {1204, 52, 8 | GM_FIT_RANDPH, 10584},   /* CHARANG_53 */
    {1256, 41, 8 | GM_FIT_RANDPH, 15575},   /* CHARANG_57 */
    {1297, 31, 8 | GM_FIT_RANDPH, 13577},   /* CHARANG_62 */
    {1328, 23, 8 | GM_FIT_RANDPH, 16353},   /* CHARANG_67 */
    {1351, 15, 8 | GM_FIT_RANDPH, 22588},   /* CHARANG_73 */
    {1366, 4, 8 | GM_FIT_RANDPH, 24422},   /* CHARANG_97 */
    {1370, 106, 8 | GM_FIT_RANDPH, 5328},   /* CHARANG_0B */
    {1476, 78, 8 | GM_FIT_RANDPH, 8386},   /* CHARANG_48B */
    {1554, 59, 8 | GM_FIT_RANDPH, 12318},   /* CHARANG_58 */
    {1613, 41, 8 | GM_FIT_RANDPH, 14938},   /* CHARANG_72 */
    {1654, 24, 8 | GM_FIT_RANDPH, 16025},   /* CHARANG_80 */
    {1678, 4, 8 | GM_FIT_RANDPH, 14791},   /* CHARANG_94 */
    {1682, 17, 8 | GM_FIT_RANDPH, 16431},   /* VOXLEAD_0 */
    {1699, 2, 8 | GM_FIT_RANDPH, 20012},   /* VOXLEAD_95 */
    {1701, 127, 8 | GM_FIT_PHASES, 16317},   /* BASSLEAD_0 */
    {1955, 125, 8 | GM_FIT_RANDPH, 16004},   /* BASSLEAD_43 */
    {2080, 62, 8 | GM_FIT_RANDPH, 11680},   /* BASSLEAD_55 */
    {2142, 35, 8 | GM_FIT_RANDPH, 14414},   /* BASSLEAD_66 */
    {2177, 10, 8 | GM_FIT_RANDPH, 17868},   /* BASSLEAD_82 */
#endif
#if MM_FIT_CHROM
    {0, 13, 9 | GM_FIT_RANDPH, 19627},   /* CELESTA_0 */
    {13, 1, 9, 2152},   /* CELESTA_0P0 */
    {14, 3, 9 | GM_FIT_RANDPH, 19627},   /* CELESTA_0X */
    {17, 13, 9 | GM_FIT_RANDPH, 19627},   /* CELESTA_0Y */
    {30, 1, 9, 4687},   /* CELESTA_0S0 */
    {31, 1, 9, 8059},   /* CELESTA_0S1 */
    {32, 2, 9 | GM_FIT_RANDPH, 26201},   /* CELESTA_97 */
    {34, 11, 9 | GM_FIT_RANDPH, 1300},   /* GLOCK_0 */
    {45, 1, 9, 109},   /* GLOCK_0P0 */
    {46, 1, 9, 71},   /* GLOCK_0P1 */
    {47, 1, 9, 70},   /* GLOCK_0P2 */
    {48, 3, 9 | GM_FIT_RANDPH, 1300},   /* GLOCK_0X */
    {51, 11, 9 | GM_FIT_RANDPH, 1300},   /* GLOCK_0Y */
    {62, 1, 9, 10032},   /* GLOCK_0S0 */
    {63, 1, 9, 7169},   /* GLOCK_0S1 */
    {64, 1, 9, 592},   /* GLOCK_0S2 */
    {65, 1, 9, 401},   /* GLOCK_0S3 */
    {66, 4, 9 | GM_FIT_RANDPH, 5709},   /* GLOCK_96 */
    {70, 1, 9, 1607},   /* GLOCK_96P0 */
    {71, 1, 9, 1483},   /* GLOCK_96P1 */
    {72, 10, 9 | GM_FIT_RANDPH, 17191},   /* MUSICBOX_12 */
    {82, 4, 9 | GM_FIT_RANDPH, 27258},   /* VIBRA_0 */
    {86, 3, 9 | GM_FIT_RANDPH, 27258},   /* VIBRA_0X */
    {89, 32, 9 | GM_FIT_RANDPH, 27258},   /* VIBRA_0Y */
    {121, 5, 9 | GM_FIT_RANDPH, 35779},   /* VIBRA_70 */
    {126, 3, 9 | GM_FIT_RANDPH, 35779},   /* VIBRA_70X */
    {129, 15, 9 | GM_FIT_RANDPH, 35779},   /* VIBRA_70Y */
    {144, 4, 9 | GM_FIT_RANDPH, 38090},   /* VIBRA_91 */
    {148, 27, 9 | GM_FIT_RANDPH, 6231},   /* MARIMBA_0 */
    {175, 3, 9 | GM_FIT_RANDPH, 6231},   /* MARIMBA_0X */
    {178, 63, 9 | GM_FIT_RANDPH, 6231},   /* MARIMBA_0Y */
    {241, 16, 9 | GM_FIT_RANDPH, 14653},   /* MARIMBA_55 */
    {257, 3, 9 | GM_FIT_RANDPH, 14653},   /* MARIMBA_55X */
    {260, 39, 9 | GM_FIT_RANDPH, 14653},   /* MARIMBA_55Y */
    {299, 4, 9 | GM_FIT_RANDPH, 32380},   /* MARIMBA_90 */
    {303, 3, 9 | GM_FIT_RANDPH, 5848},   /* XYLO_0 */
    {306, 3, 9 | GM_FIT_RANDPH, 5848},   /* XYLO_0X */
    {309, 25, 9 | GM_FIT_RANDPH, 5848},   /* XYLO_0Y */
    {334, 5, 9 | GM_FIT_RANDPH, 23534},   /* XYLO_88 */
    {339, 4, 9 | GM_FIT_RANDPH, 17781},   /* TUBEBELL_0 */
    {343, 1, 9, 398},   /* TUBEBELL_0P0 */
    {344, 1, 9, 245},   /* TUBEBELL_0P1 */
    {345, 1, 9, 19},   /* TUBEBELL_0P2 */
    {346, 3, 9 | GM_FIT_RANDPH, 17781},   /* TUBEBELL_0X */
    {349, 9, 9 | GM_FIT_RANDPH, 17781},   /* TUBEBELL_0Y */
    {358, 1, 9, 8755},   /* TUBEBELL_0S0 */
    {359, 1, 9, 1833},   /* TUBEBELL_0S1 */
    {360, 33, 9 | GM_FIT_RANDPH, 9424},   /* DULCIMER_0 */
    {393, 25, 9 | GM_FIT_RANDPH, 11545},   /* DULCIMER_67 */
    {418, 5, 9 | GM_FIT_RANDPH, 16753},   /* DULCIMER_90 */
    {423, 26, 9 | GM_FIT_RANDPH, 17502},   /* DULCIMER_0B */
    {449, 6, 9 | GM_FIT_RANDPH, 18902},   /* DULCIMER_86 */
#endif
#if MM_FIT_PADS
    {0, 26, 10 | GM_FIT_RANDPH, 9586},   /* FANTASIA_0 */
    {26, 13, 10 | GM_FIT_RANDPH, 8486},   /* FANTASIA_62 */
    {39, 5, 10 | GM_FIT_RANDPH, 12037},   /* FANTASIA_74 */
    {44, 1, 10 | GM_FIT_RANDPH, 10673},   /* FANTASIA_93 */
    {45, 21, 10 | GM_FIT_RANDPH, 16145},   /* FANTASIA_0B */
    {66, 17, 10 | GM_FIT_RANDPH, 16431},   /* SPACEVOX_0 */
    {83, 2, 10 | GM_FIT_RANDPH, 20012},   /* SPACEVOX_94 */
    {85, 45, 10 | GM_FIT_RANDPH, 13240},   /* METALPAD_0 */
    {130, 33, 10 | GM_FIT_RANDPH, 9424},   /* METALPAD_62 */
    {163, 25, 10 | GM_FIT_RANDPH, 11545},   /* METALPAD_67 */
    {188, 5, 10 | GM_FIT_RANDPH, 16753},   /* METALPAD_88 */
    {193, 4, 10 | GM_FIT_RANDPH, 12889},   /* HALOPAD_0 */
    {197, 6, 10 | GM_FIT_RANDPH, 17726},   /* HALOPAD_70 */
    {203, 17, 10 | GM_FIT_RANDPH, 16431},   /* BRIGHT_0X */
    {220, 2, 10 | GM_FIT_RANDPH, 20012},   /* BRIGHT_95X */
    {222, 51, 10 | GM_FIT_RANDPH, 9586},   /* BRIGHT_0XB */
    {273, 27, 10 | GM_FIT_RANDPH, 8466},   /* BRIGHT_50X */
    {300, 12, 10 | GM_FIT_RANDPH, 11834},   /* BRIGHT_62X */
    {312, 1, 10 | GM_FIT_RANDPH, 10673},   /* BRIGHT_81X */
#endif
#if MM_FIT_PERC
    {0, 5, 11 | GM_FIT_RANDPH, 2890},   /* TINKLE_0 */
    {5, 1, 11, 6267},   /* TINKLE_0P0 */
    {6, 1, 11, 61},   /* TINKLE_0P1 */
    {7, 3, 11 | GM_FIT_RANDPH, 2890},   /* TINKLE_0X */
    {10, 5, 11 | GM_FIT_RANDPH, 2890},   /* TINKLE_0Y */
    {15, 1, 11, 9589},   /* TINKLE_0S0 */
    {16, 9, 11 | GM_FIT_RANDPH, 9209},   /* AGOGO_0 */
    {25, 1, 11, 186},   /* AGOGO_0P0 */
    {26, 1, 11, 60},   /* AGOGO_0P1 */
    {27, 2, 11 | GM_FIT_RANDPH, 9209},   /* AGOGO_0X */
    {29, 19, 11 | GM_FIT_RANDPH, 9209},   /* AGOGO_0Y */
    {48, 1, 11, 1058},   /* AGOGO_0S0 */
    {49, 8, 11 | GM_FIT_RANDPH, 15028},   /* STEELDRUM_0 */
    {57, 1, 11, 216},   /* STEELDRUM_0P0 */
    {58, 3, 11 | GM_FIT_RANDPH, 15028},   /* STEELDRUM_0X */
    {61, 12, 11 | GM_FIT_RANDPH, 15028},   /* STEELDRUM_0Y */
    {73, 1, 11, 8873},   /* STEELDRUM_0S0 */
    {74, 1, 11, 3613},   /* STEELDRUM_0S1 */
    {75, 1, 11, 7126},   /* STEELDRUM_0S2 */
    {76, 1, 11, 2227},   /* STEELDRUM_0S3 */
    {77, 1, 11, 2557},   /* STEELDRUM_0S4 */
    {78, 6, 11 | GM_FIT_RANDPH, 11712},   /* STEELDRUM_91 */
    {84, 1, 11, 209},   /* STEELDRUM_91P0 */
    {85, 1, 11, 177},   /* STEELDRUM_91P1 */
    {86, 3, 11 | GM_FIT_RANDPH, 11712},   /* STEELDRUM_91X */
    {89, 7, 11 | GM_FIT_RANDPH, 11712},   /* STEELDRUM_91Y */
    {96, 1, 11, 1142},   /* STEELDRUM_91S0 */
    {97, 1, 11, 1708},   /* STEELDRUM_91S1 */
    {98, 1, 11, 974},   /* STEELDRUM_91S2 */
    {99, 1, 11, 648},   /* STEELDRUM_91S3 */
    {100, 3, 11 | GM_FIT_RANDPH, 8621},   /* MELTOM_0 */
    {103, 1, 11, 410},   /* MELTOM_0P0 */
    {104, 1, 11, 123},   /* MELTOM_0P1 */
    {105, 1, 11 | GM_FIT_RANDPH, 8621},   /* MELTOM_0X */
    {106, 1, 11, 11710},   /* MELTOM_0S0 */
    {107, 1, 11, 196},   /* MELTOM_0S1 */
    {108, 1, 11, 538},   /* MELTOM_0S2 */
    {109, 8, 11 | GM_FIT_RANDPH, 11600},   /* WOODBLK_0 */
    {117, 1, 11, 1608},   /* WOODBLK_0P0 */
    {118, 1, 11, 1388},   /* WOODBLK_0P1 */
    {119, 1, 11, 1372},   /* WOODBLK_0P2 */
    {120, 1, 11 | GM_FIT_RANDPH, 11600},   /* WOODBLK_0X */
    {121, 21, 11 | GM_FIT_RANDPH, 20027},   /* TAIKO_0 */
    {142, 1, 11 | GM_FIT_RANDPH, 20027},   /* TAIKO_0X */
    {143, 1, 11, 7421},   /* TAIKO_0S0 */
    {144, 1, 11, 2931},   /* TAIKO_0S1 */
    {145, 1, 11, 2569},   /* TAIKO_0S2 */
    {146, 1, 11, 1316},   /* TAIKO_0S3 */
    {147, 3, 11 | GM_FIT_RANDPH, 17967},   /* SYNDRUM_0 */
    {150, 1, 11 | GM_FIT_RANDPH, 17967},   /* SYNDRUM_0X */
#endif
#if MM_FIT_SFX
    {0, 24, 12 | GM_FIT_RANDPH, 7614},   /* BREATHNZ_0 */
    {24, 1, 12, 2807},   /* BREATHNZ_0P0 */
    {25, 1, 12, 2491},   /* BREATHNZ_0P1 */
    {26, 1, 12, 1736},   /* BREATHNZ_0P2 */
    {27, 1, 12 | GM_FIT_RANDPH, 7614},   /* BREATHNZ_0X */
    {28, 1, 12, 3989},   /* BREATHNZ_0S0 */
    {29, 1, 12, 969},   /* BREATHNZ_0S1 */
    {30, 1, 12, 1136},   /* BREATHNZ_0S2 */
    {31, 1, 12, 897},   /* BREATHNZ_0S3 */
    {32, 1, 12, 1002},   /* BREATHNZ_0S4 */
    {33, 1, 12, 968},   /* BREATHNZ_0S5 */
    {34, 14, 12 | GM_FIT_RANDPH, 16075},   /* BREATHNZ_0B */
    {48, 1, 12, 1263},   /* BREATHNZ_0S0B */
    {49, 8, 12 | GM_FIT_RANDPH, 24046},   /* BREATHNZ_72 */
    {57, 1, 12, 1764},   /* BREATHNZ_72S0 */
    {58, 2, 12 | GM_FIT_RANDPH, 25982},   /* BREATHNZ_100 */
    {60, 1, 12, 8192},   /* SINE */
#endif
    {0, 0, 0, 0}   /* keeps the table non-empty */
};
/*</fit-wave-data>*/
#define W_FIT0 (W_FLUTE + 1)
static const WaveDef waves[W_FIT0] = {
    {"OBOE",  16, oboe_a,  oboe_p,  4, .10f, .30f, 10668},
    {"SAW",   64, NULL,    NULL,    3, .35f, .00f,  6354},
    {"PIANO", 16, piano_a, piano_p, 3, .35f, .60f,  8167},
    {"FLUTE", 16, flute_a, flute_p, 1, .12f, 2.0f, 15427, NULL},
};

/* the definition of tonal wave w (name NULL for fitted waves) */
static WaveDef gm_wave(int w) {
    if (w < W_FIT0) return waves[w];
    const FitWave *f = &fit_waves[w - W_FIT0];
    int n = f->n, fam = f->fam & 0x3f;
    WaveDef d = {NULL, n, NULL, NULL, 0, 0, 0, -(float)f->amp, fit_fam_db[fam] + f->off, f->fam & GM_FIT_RANDPH,
                 f->fam & GM_FIT_PHASES ? fit_fam_db[fam] + f->off + n : NULL};
    return d;
}

/* band tops: a wave version is valid for effective notes up to this key */
static const int band_top[] = {40, 52, 64, 76, 88, 100, 112, 127};   /* (40, 52: fitted waves with > 60 harmonics) */
#define NBANDS (int)(sizeof band_top / sizeof band_top[0])

/* ---------- instruments ---------- */
static const short inst_piano[] = {
    Z, SUSV, 600, RELV, -884, LOOP,
    VELFC, 2400, MEDEC, 1200, MESUS, 1000, MEFC, 2400, MEREL, -884,
    Z, KR(0, 71), FC, 9300, DECV, 2786, W(W_PIANO),
    Z, KR(72, 95), FC, 10500, DECV, 1200, W(W_PIANO),
    Z, KR(72, 127), DECV, -884, W(W_FLUTE),
    Z, KR(0, 47), FC, 9000, DECV, 3986, ATTEN, 175, W(W_SAW),
    Z, KR(0, 35), FC, 9000, DECV, 0, W(W_SAW),
    /* hammer brightness: a saw that only gets through on hard notes, early */
    Z, KR(48, 108), FC, 8000, VELFC, 3600, MEFC, 3600, MEDEC, 702, DECV, 1902, ATTEN, 250, W(W_SAW),
    END};
static const short inst_organ[] = {
    Z, ATKV, -6773, RELV, -1200, LOOP,
    Z, KR(0, 71), FC, 8321, W(W_SAW),
    Z, KR(41, 127), ATTEN, 250, COARSE, -12, W(W_SAW),
    Z, KR(72, 127), FC, 10223, W(W_OBOE),
    END};
static const short inst_vibes[] = {
    Z, MLV, 20, DECV, 702, SUSV, 1440, RELV, 0, LOOP,
    Z, FC, 9521, W(W_FLUTE),
    Z, KR(0, 95), ATTEN, 119, COARSE, 24, W(W_FLUTE),
    END};
static const short inst_guitar[] = {
    Z, SUSV, 1440, RELV, -1200, LOOP,
    Z, DECV, -3986, W(W_SAW),
    Z, DECV, 2400, W(W_SAW),
    Z, KR(0, 95), DECV, 1200, ATTEN, 175, COARSE, 12, W(W_SAW),
    END};
static const short inst_brass[] = {
    Z, DECV, 0, SUSV, 50, RELV, -1200, LOOP,
    Z, DECV, -2084, SUSV, 1440, COARSE, -12, W(W_SAW),
    Z, FINE, 10, W(W_SAW),
    Z, FINE, -10, W(W_SAW),
    END};
/* drum kit: all keys same pitch (scale tuning 0), coarse tune picks pitch;
   kick, snare and toms drop in pitch with the modulation envelope */
#define KICK  MEPITCH, 2400, MEDEC, -4500, MESUS, 1000, DECV, -1586, SUSV, 1440
#define SNARE MEPITCH, 500, MEDEC, -5186, MESUS, 1000, SUSV, 1440
#define TOM   MEPITCH, 700, MEDEC, -3300, MESUS, 1000, DECV, 0, SUSV, 1440
#define CRASH MLV, 30, DECV, -1200, SUSV, 1440, ATTEN, 425, COARSE, 57, W(W_FLUTE)
/* inst_perc, the drum kit: written by mkbank.py (fit-insts) from fitbank.json */
static const short inst_strings[] = {
    Z, ATKV, -6773, RELV, 0, ATTEN, 75, LOOP,
    Z, VIB, 10, FC, 11108, MLV, 20, RELV, -1586, FINE, -3, W(W_OBOE),
    Z, VIB, 10, FC, 11108, MLV, 20, RELV, -1586, FINE, 3, W(W_OBOE),
    Z, KR(0, 95), VIB, 10, MLV, 20, ATTEN, 250, W(W_SAW),
    Z, KR(0, 59), VIB, 10, FC, 9521, MLV, 20, ATTEN, 250, W(W_SAW),
    END};
static const short inst_drums[] = {   /* tonal percussion: timpani, taiko, fx */
    Z, RELV, 1200, LOOP,
    Z, VIB, -200, FC, 8321, DECV, -3671, SUSV, 1440, ATTEN, 500, W(W_FLUTE),
    Z, FC, 12308, DECV, 1200, SUSV, 200, COARSE, -23, W(W_NOISE),
    END};
static const short inst_woodwind[] = {
    Z, RELV, -884, ATTEN, 75, LOOP,
    Z, ATKV, -6773, W(W_OBOE),
    Z, FC, 9521, ATKV, -7973, FINE, 3, W(W_FLUTE),
    END};
static const short inst_whistle[] = {
    Z, ATKV, -7973, RELV, -884, LOOP,
    Z, FC, 10721, W(W_FLUTE),
    END};
/* plucked bass: saw through a lowpass that closes after the attack, with a
   sine-like body */
static const short inst_bass[] = {
    Z, RELV, -3986, LOOP, VELFC, 1800, MEREL, -3986,
    Z, FC, 7400, RESO, 30, MEDEC, -2084, MESUS, 1000, MEFC, 3600, DECV, 1902, SUSV, 500, W(W_SAW),
    Z, KR(0, 71), DECV, 2400, SUSV, 300, ATTEN, 150, W(W_FLUTE),
    END};
/* plucked string (guitars, harp, koto): bright attack that darkens */
static const short inst_pluck[] = {
    Z, RELV, -2084, LOOP, VELFC, 2400, MEREL, -2084,
    Z, FC, 8000, RESO, 40, MEDEC, -1586, MESUS, 800, MEFC, 4200, DECV, 3300, SUSV, 1440, W(W_SAW),
    Z, DECV, 1200, SUSV, 1440, ATTEN, 200, FINE, 4, W(W_PIANO),
    END};
/* acoustic brass: two detuned saws, the filter opens with the attack and
   with velocity, delayed vibrato */
static const short inst_horn[] = {
    Z, ATKV, -5186, RELV, -2084, LOOP, VELFC, 2400, FC, 7600, RESO, 20,
    MEATK, -4500, MEDEC, -1200, MESUS, 400, MEFC, 3200, MEREL, -2084,
    VIB, 8, VIBDLY, -1200, VIBFREQ, -800,
    Z, FINE, -4, W(W_SAW),
    Z, FINE, 4, W(W_SAW),
    END};
/* analog pad: slow attack, slow filter sweep, detuned saws */
static const short inst_pad[] = {
    Z, ATKV, -1586, RELV, 0, LOOP, FC, 7800, RESO, 30,
    MEATK, 702, MEDEC, 1902, MESUS, 500, MEFC, 2400, MEREL, 0, VELFC, 1200,
    VIB, 6, VIBFREQ, -1200,
    Z, FINE, -7, W(W_SAW),
    Z, FINE, 7, W(W_SAW),
    Z, KR(48, 127), COARSE, -12, ATTEN, 250, W(W_SAW),
    END};

/*<fit-insts>*/
#if MM_FIT_PIANO
/* Grand: fitted to TimGM6mb program 0 "Piano 1" by timfit.py */
static const short inst_fit_grand[] = {
    Z, LOOP, FC, 6900, MEFC, 3009, G_MODENV_HOLD, -4786, MEDEC, 5160, MESUS, 1000, MEREL, 2804, DECV, 5781, SUSV, 1000, ATTEN, 118,
    Z, KR(0, 38), MEDEC, 5781, G_HOLDV, -887, RELV, 68, ATTEN, 170, W(W_GRAND_0),
    Z, KR(0, 38), MEDEC, 5781, DECV, 4385, SUSV, 1440, ATTEN, 170, W(W_GRAND_0X),
    Z, KR(39, 44), MEDEC, 5254, G_HOLDV, -473, DECV, 5573, RELV, 68, ATTEN, 162, W(W_GRAND_39),
    Z, KR(39, 44), MEDEC, 5254, DECV, 3042, SUSV, 1440, ATTEN, 162, W(W_GRAND_39X),
    Z, KR(45, 51), G_HOLDV, -803, DECV, 5254, RELV, 68, W(W_GRAND_45),
    Z, KR(45, 51), DECV, 2782, SUSV, 1440, W(W_GRAND_45X),
    Z, KR(52, 57), MEDEC, 5051, G_HOLDV, 0, DECV, 5160, RELV, 68, W(W_GRAND_52),
    Z, KR(52, 57), MEDEC, 5051, DECV, 2905, SUSV, 1440, W(W_GRAND_52X),
    Z, KR(58, 64), G_HOLDV, 0, DECV, 4955, RELV, 68, W(W_GRAND_58),
    Z, KR(58, 64), DECV, 2777, SUSV, 1440, W(W_GRAND_58X),
    Z, KR(65, 69), MEDEC, 5051, G_HOLDV, 0, DECV, 4853, RELV, 68, W(W_GRAND_65),
    Z, KR(65, 69), MEDEC, 5051, DECV, 2176, SUSV, 1440, W(W_GRAND_65X),
    Z, KR(70, 80), MEDEC, 4756, MESUS, 706, G_HOLDV, 0, DECV, 4756, RELV, 68, W(W_GRAND_70),
    Z, KR(70, 80), MEDEC, 4756, MESUS, 706, DECV, 1827, SUSV, 1440, W(W_GRAND_70X),
    Z, KR(81, 86), MEDEC, 4454, MESUS, 559, G_HOLDV, -72, DECV, 4454, RELV, 68, W(W_GRAND_81),
    Z, KR(81, 86), MEDEC, 4454, MESUS, 559, DECV, 1556, SUSV, 1440, W(W_GRAND_81X),
    Z, KR(87, 93), MEFC, 3122, MEDEC, 3964, MESUS, 317, G_HOLDV, -637, DECV, 4167, RELV, 68, W(W_GRAND_87),
    Z, KR(87, 93), MEFC, 3122, MEDEC, 3964, MESUS, 317, DECV, 1313, SUSV, 1440, W(W_GRAND_87X),
    Z, KR(94, 108), MEFC, 3122, MEDEC, 3093, MESUS, 170, G_HOLDV, -719, DECV, 2995, RELV, 2612, W(W_GRAND_87),
    Z, KR(94, 108), MEFC, 3122, MEDEC, 3093, MESUS, 170, DECV, 199, SUSV, 1440, W(W_GRAND_87X),
    END};
/* EPiano1: fitted to TimGM6mb program 4 "E.Piano 1" by timfit.py */
static const short inst_fit_epiano1[] = {
    Z, LOOP, FC, 10147, MEFC, 2025, MEDEC, 3203, MESUS, 1000, MEREL, 101, DECV, 5169, SUSV, 1000, RELV, -2143, ATTEN, 152,
    Z, KR(0, 41), MEFC, 1800, MEDEC, -3429, G_HOLDV, -3429, DECV, 5781, ATTEN, 182, W(W_EPIANO1_0),
    Z, KR(0, 41), FC, 9915, MEREL, -943, DECV, 2986, RELV, -765, ATTEN, 340, W(W_EPIANO1_0B),
    Z, KR(42, 51), MEFC, 1800, MEDEC, -3506, MESUS, 979, G_HOLDV, -3429, ATTEN, 190, W(W_EPIANO1_42),
    Z, KR(42, 51), FC, 9915, MEREL, -943, DECV, 2790, RELV, -765, ATTEN, 347, W(W_EPIANO1_0B),
    Z, KR(52, 56), MEFC, 1800, MEDEC, -3573, MESUS, 958, G_HOLDV, -3429, ATTEN, 227, W(W_EPIANO1_52),
    Z, KR(52, 56), FC, 9915, MEREL, -943, DECV, 2615, RELV, -765, ATTEN, 377, W(W_EPIANO1_0B),
    Z, KR(57, 61), MEFC, 1800, MEDEC, -3642, MESUS, 926, G_HOLDV, -3429, DECV, 4556, ATTEN, 227, W(W_EPIANO1_52),
    Z, KR(57, 61), FC, 9915, MEREL, -943, DECV, 2460, RELV, -765, ATTEN, 422, W(W_EPIANO1_57),
    Z, KR(62, 65), MEFC, 1800, MEDEC, -3715, MESUS, 895, G_HOLDV, -3429, DECV, 4556, W(W_EPIANO1_62),
    Z, KR(62, 65), FC, 9915, MEREL, -943, DECV, 2316, RELV, -765, ATTEN, 437, W(W_EPIANO1_62B),
    Z, KR(66, 70), MEFC, 1800, MEDEC, -3790, MESUS, 863, G_HOLDV, -3429, DECV, 4103, W(W_EPIANO1_62),
    Z, KR(66, 68), FC, 9915, MEREL, -943, DECV, 2179, RELV, -765, ATTEN, 445, W(W_EPIANO1_66),
    Z, KR(69, 78), FC, 9091, MEREL, 5781, DECV, 2056, RELV, -765, ATTEN, 475, W(W_EPIANO1_69),
    Z, KR(71, 78), FC, 9377, MEFC, 1800, MEDEC, -3715, MESUS, 821, G_HOLDV, -3429, DECV, 3747, ATTEN, 197, W(W_EPIANO1_71),
    Z, KR(79, 91), FC, 9091, MEFC, 1687, MEDEC, -3790, MESUS, 821, G_HOLDV, -3429, DECV, 3203, W(W_EPIANO1_71),
    Z, KR(79, 90), FC, 8438, MEREL, 5781, DECV, 1942, RELV, -765, ATTEN, 490, W(W_EPIANO1_69),
    Z, KR(91, 108), FC, 8965, MEDEC, 2615, MEREL, 5781, DECV, 1831, RELV, -765, ATTEN, 512, W(W_EPIANO1_91),
    Z, KR(92, 108), FC, 9969, MEFC, 1800, MEDEC, -3853, MESUS, 779, DECV, 2790, W(W_EPIANO1_92),
    END};
/* EPiano2: fitted to TimGM6mb program 5 "E.Piano 2" by timfit.py */
static const short inst_fit_epiano2[] = {
    Z, LOOP, FC, 9733, MEFC, 1575, MEDEC, 2056, MESUS, 464, MEREL, 101, G_HOLDV, -3429, DECV, 5169, SUSV, 1000, RELV, -1386, ATTEN, 116,
    Z, KR(0, 53), MEDEC, 2179, W(W_EPIANO2_0),
    Z, KR(54, 63), MESUS, 359, DECV, 4103, ATTEN, 106, W(W_EPIANO2_54),
    Z, KR(64, 69), MESUS, 307, DECV, 3747, ATTEN, 134, W(W_EPIANO2_64),
    Z, KR(70, 78), MEFC, 1525, MEDEC, 1942, MESUS, 265, DECV, 3453, ATTEN, 72, W(W_EPIANO2_70),
    Z, KR(79, 94), FC, 9678, MEFC, 1375, MEDEC, 1831, MESUS, 244, MEREL, 181, DECV, 2986, ATTEN, 62, W(W_EPIANO2_79),
    Z, KR(95, 108), FC, 9678, MEFC, 1025, MEDEC, -3573, MESUS, 433, DECV, 2615, ATTEN, 70, W(W_EPIANO2_95),
    END};
/* Harpsi: fitted to TimGM6mb program 6 "Harpsichord" by timfit.py */
static const short inst_fit_harpsi[] = {
    Z, LOOP, FC, 8608, MEFC, 2925, MEDEC, 3747, MESUS, 1000, MEREL, 101, DECV, 5169, SUSV, 1000, RELV, -2379,
    Z, KR(0, 41), G_HOLDV, -3429, ATTEN, 34, W(W_HARPSI_0),
    Z, KR(42, 47), MEDEC, 2056, G_HOLDV, -3429, DECV, 4556, ATTEN, 28, W(W_HARPSI_0),
    Z, KR(48, 55), MEDEC, 1732, G_HOLDV, -3429, DECV, 4103, ATTEN, 28, W(W_HARPSI_48),
    Z, KR(56, 67), G_MODENV_HOLD, -3429, MEDEC, 1373, DECV, 3747, ATTEN, 28, W(W_HARPSI_56),
    Z, KR(68, 80), G_MODENV_HOLD, -3429, MEDEC, 888, DECV, 3203, W(W_HARPSI_68),
    Z, KR(81, 93), MEFC, 2812, G_MODENV_HOLD, -3429, MEDEC, 532, DECV, 2790, ATTEN, -10, W(W_HARPSI_81),
    Z, KR(94, 108), FC, 8708, MEFC, 2812, G_MODENV_HOLD, -3429, MEDEC, -314, DECV, 2179, ATTEN, -38, W(W_HARPSI_94),
    END};
/* Clavi: fitted to TimGM6mb program 7 "Clavinet" by timfit.py */
static const short inst_fit_clavi[] = {
    Z, LOOP, FC, 7434, MEFC, 4162, MEDEC, 2460, MESUS, 937, G_HOLDV, -3429, DECV, 5781, SUSV, 1000, ATTEN, 27,
    Z, KR(0, 35), FC, 7375, W(W_CLAVI_0),
    Z, KR(36, 39), FC, 7375, MEDEC, 2179, MESUS, 884, W(W_CLAVI_36),
    Z, KR(40, 41), MEFC, 3600, MEDEC, 2056, MESUS, 811, DECV, 5169, W(W_CLAVI_36),
    Z, KR(42, 48), MEDEC, 1942, MESUS, 790, DECV, 5169, W(W_CLAVI_42),
    Z, KR(49, 55), MEDEC, 1732, MESUS, 748, DECV, 4556, W(W_CLAVI_49),
    Z, KR(56, 59), MEFC, 3937, MEDEC, 1634, MESUS, 706, DECV, 4103, W(W_CLAVI_56),
    Z, KR(60, 66), MEFC, 3825, MEDEC, 1544, MESUS, 653, DECV, 3747, W(W_CLAVI_60),
    Z, KR(67, 78), MEDEC, 1373, MESUS, 643, DECV, 3453, W(W_CLAVI_67),
    Z, KR(79, 85), FC, 7375, MEFC, 3937, MEDEC, 1147, MESUS, 622, DECV, 2460, W(W_CLAVI_67),
    Z, KR(86, 108), FC, 7317, MEFC, 3712, MEDEC, 770, MESUS, 611, DECV, 1942, W(W_CLAVI_86),
    END};
#endif
#if MM_FIT_GUITAR
/* Nylon: fitted to TimGM6mb program 24 "Nylon Guitar" by timfit.py */
static const short inst_fit_nylon[] = {
    Z, LOOP, FC, 7375, MEFC, 4050, MEDEC, -1514, MESUS, 737, MEREL, 101, DECV, 4556, SUSV, 1000, RELV, -856, ATTEN, 40,
    Z, KR(0, 43), MEDEC, -1386, G_HOLDV, -3429, DECV, 5169, ATTEN, 47, W(W_NYLON_0),
    Z, KR(44, 53), MEDEC, -1386, MESUS, 716, G_HOLDV, -3429, ATTEN, 47, W(W_NYLON_0),
    Z, KR(54, 56), MEDEC, -1386, MESUS, 685, G_HOLDV, -3429, ATTEN, 47, W(W_NYLON_54),
    Z, KR(57, 62), MEDEC, -1453, MESUS, 664, G_HOLDV, -3429, DECV, 4103, W(W_NYLON_57),
    Z, KR(63, 65), MESUS, 601, G_HOLDV, -3429, DECV, 4103, W(W_NYLON_63),
    Z, KR(66, 69), MESUS, 569, G_HOLDV, -3429, DECV, 3747, W(W_NYLON_66),
    Z, KR(70, 74), MESUS, 506, G_HOLDV, -3429, DECV, 3453, W(W_NYLON_70),
    Z, KR(75, 97), MEFC, 3825, MESUS, 464, DECV, 2986, ATTEN, 55, W(W_NYLON_75),
    Z, KR(98, 108), MEFC, 3725, MESUS, 554, DECV, 2213, ATTEN, 32, W(W_NYLON_98),
    END};
/* Clean: fitted to TimGM6mb program 27 "Clean Guitar" by timfit.py */
static const short inst_fit_clean[] = {
    Z, LOOP, FC, 7375, MEFC, 5062, MEDEC, -1453, MESUS, 779, MEREL, 949, DECV, 3747, SUSV, 1000, RELV, -1253, ATTEN, -2,
    Z, KR(0, 47), MEDEC, -1221, DECV, 4556, ATTEN, 4, W(W_CLEAN_0),
    Z, KR(48, 59), MEDEC, -1386, MESUS, 758, DECV, 4103, W(W_CLEAN_48),
    Z, KR(60, 63), MESUS, 737, W(W_CLEAN_60),
    Z, KR(64, 68), MESUS, 706, W(W_CLEAN_64),
    Z, KR(69, 93), MEFC, 4987, MEDEC, -1630, MESUS, 713, DECV, 2986, ATTEN, -20, W(W_CLEAN_69),
    Z, KR(94, 108), RESO, 25, MEFC, 4875, MEDEC, -1689, MESUS, 751, DECV, 2460, RELV, -1453, ATTEN, 102, W(W_CLEAN_94),
    END};
/* Overdrive: fitted to TimGM6mb program 29 "Overdrive Guitar" by timfit.py */
static const short inst_fit_overdrive[] = {
    Z, LOOP, FC, 7022, MEFC, 4050, G_MODENV_HOLD, -3429, MEDEC, 3747, MESUS, 989, MEREL, 101, DECV, 5781, RELV, -2456, ATTEN, 120,
    Z, KR(0, 44), FC, 7375, G_MODENV_HOLD, -642, G_HOLDV, -1962, SUSV, 34, W(W_OVERDRIVE_0),
    Z, KR(45, 49), G_MODENV_HOLD, -1962, MESUS, 1000, G_HOLDV, -1962, W(W_OVERDRIVE_45),
    Z, KR(50, 54), G_MODENV_HOLD, -2544, G_HOLDV, -2544, W(W_OVERDRIVE_50),
    Z, KR(55, 58), G_MODENV_HOLD, -2544, MESUS, 937, G_HOLDV, -2544, W(W_OVERDRIVE_55),
    Z, KR(59, 63), G_MODENV_HOLD, -2544, MESUS, 916, G_HOLDV, -2544, ATTEN, 105, W(W_OVERDRIVE_59),
    Z, KR(64, 68), MEFC, 3937, MESUS, 895, G_HOLDV, -2544, W(W_OVERDRIVE_64),
    Z, KR(69, 74), MESUS, 874, G_HOLDV, -3429, W(W_OVERDRIVE_69),
    Z, KR(75, 85), MESUS, 853, ATTEN, 94, W(W_OVERDRIVE_75),
    Z, KR(75, 92), FC, 6080, MEFC, 4837, MEDEC, 3453, MESUS, 653, G_HOLDV, -2544, ATTEN, 216, W(W_OVERDRIVE_75B),
    Z, KR(86, 93), MESUS, 832, G_HOLDV, -3429, ATTEN, 91, W(W_OVERDRIVE_75),
    Z, KR(93, 99), FC, 6080, MEFC, 4837, MEDEC, 3203, MESUS, 622, G_HOLDV, -3429, ATTEN, 281, W(W_OVERDRIVE_93),
    Z, KR(94, 108), MEDEC, 3203, MESUS, 800, G_HOLDV, -3429, SUSV, 23, ATTEN, 94, W(W_OVERDRIVE_94),
    Z, KR(100, 108), FC, 6080, MEFC, 4837, MEDEC, 2615, MESUS, 496, G_HOLDV, -3429, ATTEN, 210, W(W_OVERDRIVE_93),
    END};
/* Distort: fitted to TimGM6mb program 30 "DistortionGuitar" by timfit.py */
static const short inst_fit_distort[] = {
    Z, LOOP, FC, 7138, MEFC, 4050, MEDEC, 3747, MESUS, 895, MEREL, 101, G_HOLDV, -1962, DECV, 5781, RELV, -2866, ATTEN, 177,
    Z, KR(0, 42), MEDEC, 4103, MESUS, 1000, W(W_DISTORT_0),
    Z, KR(43, 47), MESUS, 968, ATTEN, 162, W(W_DISTORT_43),
    Z, KR(48, 52), MESUS, 947, ATTEN, 117, W(W_DISTORT_48),
    Z, KR(53, 56), MESUS, 926, ATTEN, 125, W(W_DISTORT_53),
    Z, KR(57, 61), MESUS, 916, ATTEN, 147, W(W_DISTORT_57),
    Z, KR(62, 66), ATTEN, 117, W(W_DISTORT_62),
    Z, KR(67, 74), MEFC, 3937, MESUS, 884, ATTEN, 125, W(W_DISTORT_67),
    Z, KR(75, 82), MEDEC, 3453, MESUS, 874, RELV, -3151, ATTEN, 102, W(W_OVERDRIVE_75),
    Z, KR(75, 82), FC, 7375, MEDEC, 3453, MESUS, 905, SUSV, 2, RELV, -3239, W(W_OVERDRIVE_75B),
    Z, KR(83, 92), FC, 7079, MEDEC, 3453, MESUS, 853, RELV, -3239, ATTEN, 106, W(W_OVERDRIVE_75),
    Z, KR(83, 93), FC, 7375, MEDEC, 3453, SUSV, 2, RELV, -3239, ATTEN, 185, W(W_OVERDRIVE_75B),
    Z, KR(93, 97), FC, 7079, MEDEC, 3203, MESUS, 842, RELV, -3239, ATTEN, 102, W(W_OVERDRIVE_94),
    Z, KR(94, 101), FC, 7375, MEFC, 3712, MEDEC, 3453, MESUS, 863, SUSV, 2, RELV, -3239, ATTEN, 222, W(W_OVERDRIVE_93),
    Z, KR(98, 108), FC, 7079, MEDEC, 3203, MESUS, 832, RELV, -3319, ATTEN, 110, W(W_OVERDRIVE_94),
    Z, KR(102, 108), FC, 7375, MEFC, 3712, MEDEC, 3453, MESUS, 842, SUSV, 2, RELV, -3239, ATTEN, 230, W(W_OVERDRIVE_93),
    END};
/* Shamisen: fitted to TimGM6mb program 106 "Shamisen" by timfit.py */
static const short inst_fit_shamisen[] = {
    Z, LOOP, FC, 10500, MEFC, 1350, MEDEC, 2790, MESUS, 1000, MEREL, 101, DECV, 3453, SUSV, 1000,
    Z, KR(0, 55), MEATK, -8857, G_HOLDV, -3429, RELV, 101, W(W_SHAMISEN_0),
    Z, KR(0, 55), MEATK, -8857, DECV, 1618, SUSV, 1440, W(W_SHAMISEN_0X),
    Z, KR(56, 59), MEATK, -8857, MEDEC, 2316, G_HOLDV, -3429, DECV, 2615, RELV, 101, ATTEN, 30, W(W_SHAMISEN_56),
    Z, KR(56, 59), MEATK, -8857, MEDEC, 2316, DECV, -709, SUSV, 1440, ATTEN, 30, W(W_SHAMISEN_56X),
    Z, KR(60, 67), MEATK, -8857, MEDEC, 1634, MESUS, 559, G_HOLDV, -3429, DECV, 2460, RELV, 101, ATTEN, 15, W(W_SHAMISEN_60),
    Z, KR(60, 67), MEATK, -8857, MEDEC, 1634, MESUS, 559, DECV, -1647, SUSV, 1440, ATTEN, 15, W(W_SHAMISEN_60X),
    Z, KR(68, 91), MEATK, -8857, MEDEC, 1544, MESUS, 496, G_HOLDV, -3429, DECV, 2056, RELV, 101, ATTEN, 15, W(W_SHAMISEN_68),
    Z, KR(68, 91), MEATK, -8857, MEDEC, 1544, MESUS, 496, DECV, -2593, SUSV, 1440, ATTEN, 15, W(W_SHAMISEN_68X),
    Z, KR(92, 100), FC, 8965, MEDEC, -3573, MESUS, 401, G_HOLDV, -3429, DECV, 1942, RELV, 101, W(W_SHAMISEN_92),
    Z, KR(101, 108), FC, 8965, MEFC, 1575, MEDEC, -3642, MESUS, 401, G_HOLDV, -3429, DECV, 1732, RELV, 101, ATTEN, 7, W(W_SHAMISEN_101),
    END};
/* Koto: fitted to TimGM6mb program 107 "Koto" by timfit.py */
static const short inst_fit_koto[] = {
    Z, LOOP, FC, 10324, MEFC, 1125, MEDEC, -1179, MESUS, 1000, MEREL, 101, DECV, 3254, SUSV, 1000, ATTEN, 70,
    Z, KR(0, 58), G_HOLDV, -3429, RELV, 1861, W(W_KOTO_0),
    Z, KR(0, 58), DECV, 1985, SUSV, 1440, W(W_KOTO_0X),
    Z, KR(59, 64), MEDEC, -1253, MESUS, 853, MEREL, 17, G_HOLDV, -3429, DECV, 3004, RELV, 1713, ATTEN, 65, W(W_KOTO_59),
    Z, KR(59, 64), MEDEC, -1253, MESUS, 853, MEREL, 17, DECV, -926, SUSV, 1440, ATTEN, 65, W(W_KOTO_59X),
    Z, KR(65, 96), FC, 10206, MEFC, 1150, G_MODENV_HOLD, -3429, MEDEC, -1552, MEREL, -53, G_HOLDV, -3429, DECV, 2592, RELV, 1457, ATTEN, 72, W(W_KOTO_65),
    Z, KR(65, 96), FC, 10206, MEFC, 1150, G_MODENV_HOLD, -3429, MEDEC, -1552, MEREL, -53, DECV, 724, SUSV, 1440, ATTEN, 72, W(W_KOTO_65X),
    Z, KR(97, 108), FC, 10170, MEFC, 1137, MEDEC, -1873, MESUS, 620, MEREL, -122, DECV, 1634, RELV, 856, ATTEN, 55, W(W_KOTO_97),
    END};
#endif
#if MM_FIT_BASS
/* Finger: fitted to TimGM6mb program 33 "Fingered Bass" by timfit.py */
static const short inst_fit_finger[] = {
    Z, LOOP, FC, 7965, MEFC, 3150, MEDEC, 532, MESUS, 880, MEREL, 101, G_HOLDV, -3429, DECV, 5169, SUSV, 328, RELV, -3140,
    Z, KR(0, 34), MEDEC, 770, W(W_FINGER_0),
    Z, KR(35, 65), MEDEC, 631, MESUS, 765, DECV, 4103, ATTEN, 2, W(W_FINGER_0),
    Z, KR(66, 87), FC, 7832, MESUS, 762, DECV, 3453, ATTEN, 2, W(W_FINGER_66),
    Z, KR(88, 108), MESUS, 803, DECV, 2986, ATTEN, 2, W(W_FINGER_88),
    END};
/* Hbass: hand-written (fitbank.json) */
static const short inst_fit_hbass[] = {
    Z, RELV, -3986, LOOP, VELFC, 1800, MEREL, -3986,
    Z, FC, 7400, RESO, 30, MEDEC, -2084, MESUS, 1000, MEFC, 3600, DECV, 1902, SUSV, 500, W(W_SAW),
    Z, KR(0, 71), DECV, 2400, SUSV, 300, ATTEN, 150, W(W_FLUTE),
    END};
#endif
#if MM_FIT_STRINGS
/* Violin: fitted to TimGM6mb program 40 "Violin" by timfit.py */
static const short inst_fit_violin[] = {
    Z, LOOP, FC, 10563, MEFC, 1914, MEDEC, 2615, MESUS, 1000, MEREL, 101, ATKV, -7271, G_HOLDV, -1527, DECV, 5781, SUSV, 2, RELV, -2267, G_MODLFO_PITCH, 10, G_MODLFO_VOL, 3, G_MODLFO_DELAY, -1698, G_MODLFO_FREQ, -793,
    Z, KR(0, 60), MEREL, -1386, SUSV, 13, ATTEN, 8, W(W_VIOLIN_0),
    Z, KR(61, 66), MEREL, -1386, ATKV, -6608, SUSV, 13, ATTEN, 8, W(W_VIOLIN_61),
    Z, KR(67, 70), MEDEC, 2460, ATKV, -5369, SUSV, 13, G_MODLFO_VOL, 1, ATTEN, 8, W(W_VIOLIN_67),
    Z, KR(71, 75), MEDEC, 2460, ATKV, -7973, W(W_VIOLIN_71),
    Z, KR(76, 80), MEDEC, 2179, ATKV, -6386, G_MODLFO_FREQ, -797, ATTEN, 12, W(W_VIOLIN_76),
    Z, KR(81, 85), MEDEC, 1942, MESUS, 979, ATKV, -6688, G_HOLDV, -1179, ATTEN, -26, W(W_VIOLIN_81),
    Z, KR(86, 96), FC, 10760, MEDEC, 1373, MESUS, 863, ATKV, -6531, ATTEN, -52, W(W_VIOLIN_86),
    Z, KR(97, 108), FC, 10760, MEDEC, 1293, MESUS, 727, ATKV, -6190, G_MODLFO_FREQ, -780, ATTEN, -48, W(W_VIOLIN_97),
    END};
/* Ens: fitted to TimGM6mb program 48 "Strings CLP" by timfit.py */
static const short inst_fit_ens[] = {
    Z, LOOP, ATKV, -6071, RELV, 1501, ATTEN, 30,
    Z, KR(0, 67), ATTEN, 70, W(W_ENS_0),
    Z, KR(68, 79), W(W_ENS_68),
    Z, KR(80, 127), W(W_ENS_80),
    END};
/* Cellolow: fitted to TimGM6mb program 42 "Cello" by timfit.py */
static const short inst_fit_cellolow[] = {
    Z, LOOP, FC, 7132, MEFC, 4413, MEDEC, 2179, MESUS, 296, MEREL, 101, ATKV, -8857, G_HOLDV, -2544, DECV, 5781, SUSV, 13, RELV, -1253, G_MODLFO_PITCH, 10, G_MODLFO_DELAY, -1698, G_MODLFO_FREQ, -793, ATTEN, 100,
    Z, KR(0, 44), W(W_CELLOLOW_0),
    END};
/* Timpani: fitted to TimGM6mb program 47 "Timpani" by timfit.py */
static const short inst_fit_timpani[] = {
    Z, LOOP, FC, 7907, DECV, 4103, SUSV, 1000, RELV, 2790, ATTEN, 78,
    Z, KR(0, 45), MEFC, 4025, MEDEC, -1035, MESUS, 1000, MEREL, -352, G_HOLDV, -3429, COARSE, 7, ATTEN, 88, W(W_TIMPANI_0),
    Z, KR(0, 45), MEFC, 4025, MEDEC, -1035, MESUS, 1000, MEREL, -352, G_HOLDV, -3429, ATTEN, 88, COARSE, 0, FINE, -2, W(W_TIMPANI_0P0),
    Z, KR(0, 45), MEFC, 4025, MEDEC, -1035, MESUS, 1000, MEREL, -352, G_HOLDV, -3429, ATTEN, 88, COARSE, 22, FINE, -33, W(W_TIMPANI_0P1),
    Z, KR(0, 45), MEFC, 4025, MEDEC, -1035, MESUS, 1000, MEREL, -352, G_HOLDV, -3429, ATTEN, 88, COARSE, 13, FINE, 37, W(W_TIMPANI_0P2),
    Z, KR(0, 45), FC, 9733, RESO, 0, ATKV, -12000, G_HOLDV, -12000, DECV, -408, SUSV, 1440, RELV, -408, ATTEN, -50, W(W_HISS),
    Z, KR(0, 45), MEFC, 4025, MEDEC, -1035, MESUS, 1000, MEREL, -352, RELV, 1241, COARSE, 7, DECV, 1665, SUSV, 1440, ATTEN, 88, W(W_TIMPANI_0X),
    Z, KR(0, 45), MEFC, 4025, MEDEC, -1035, MESUS, 1000, MEREL, -352, RELV, 1020, COARSE, 0, FINE, -2, DECV, 1387, SUSV, 1440, ATTEN, 88, W(W_TIMPANI_0S0),
    Z, KR(0, 45), MEFC, 4025, MEDEC, -1035, MESUS, 1000, MEREL, -352, RELV, 1757, COARSE, 34, FINE, 10, DECV, 2357, SUSV, 1440, ATTEN, 88, W(W_TIMPANI_0S1),
    Z, KR(46, 56), FC, 8082, MEFC, 3937, MEDEC, -1406, MESUS, 1000, MEREL, -369, G_HOLDV, -3429, DECV, 3453, RELV, 2460, COARSE, 7, W(W_TIMPANI_0),
    Z, KR(46, 56), FC, 8082, MEFC, 3937, MEDEC, -1406, MESUS, 1000, MEREL, -369, G_HOLDV, -3429, DECV, 3453, RELV, 2460, COARSE, 0, FINE, -2, W(W_TIMPANI_0P0),
    Z, KR(46, 56), FC, 8082, MEFC, 3937, MEDEC, -1406, MESUS, 1000, MEREL, -369, G_HOLDV, -3429, DECV, 3453, RELV, 2460, COARSE, 22, FINE, -33, W(W_TIMPANI_0P1),
    Z, KR(46, 56), FC, 8082, MEFC, 3937, MEDEC, -1406, MESUS, 1000, MEREL, -369, G_HOLDV, -3429, DECV, 3453, RELV, 2460, COARSE, 13, FINE, 37, W(W_TIMPANI_0P2),
    Z, KR(46, 56), FC, 10783, RESO, 0, ATKV, -12000, G_HOLDV, -12000, DECV, -408, SUSV, 1440, RELV, -408, ATTEN, 5, W(W_HISS),
    Z, KR(46, 56), FC, 8082, MEFC, 3937, MEDEC, -1406, MESUS, 1000, MEREL, -369, RELV, 450, COARSE, 7, DECV, 705, SUSV, 1440, W(W_TIMPANI_0X),
    Z, KR(46, 56), FC, 8082, MEFC, 3937, MEDEC, -1406, MESUS, 1000, MEREL, -369, RELV, 196, COARSE, 0, FINE, -2, DECV, 413, SUSV, 1440, W(W_TIMPANI_0S0),
    Z, KR(46, 56), FC, 8082, MEFC, 3937, MEDEC, -1406, MESUS, 1000, MEREL, -369, RELV, 1067, COARSE, 34, FINE, 10, DECV, 1443, SUSV, 1440, W(W_TIMPANI_0S1),
    Z, KR(57, 74), FC, 8260, MEFC, 3550, MEDEC, -2119, MESUS, 899, MEREL, -873, G_HOLDV, -3429, DECV, 2790, RELV, 1634, COARSE, 7, W(W_TIMPANI_0),
    Z, KR(57, 74), FC, 8260, MEFC, 3550, MEDEC, -2119, MESUS, 899, MEREL, -873, G_HOLDV, -3429, DECV, 2790, RELV, 1634, COARSE, 0, FINE, -2, W(W_TIMPANI_0P0),
    Z, KR(57, 74), FC, 8260, MEFC, 3550, MEDEC, -2119, MESUS, 899, MEREL, -873, G_HOLDV, -3429, DECV, 2790, RELV, 1634, COARSE, 22, FINE, -33, W(W_TIMPANI_0P1),
    Z, KR(57, 74), FC, 8260, MEFC, 3550, MEDEC, -2119, MESUS, 899, MEREL, -873, G_HOLDV, -3429, DECV, 2790, RELV, 1634, COARSE, 13, FINE, 37, W(W_TIMPANI_0P2),
    Z, KR(57, 74), FC, 12233, RESO, 0, ATKV, -12000, G_HOLDV, -12000, DECV, -408, SUSV, 1440, RELV, -408, ATTEN, 96, W(W_HISS),
    Z, KR(57, 74), FC, 8260, MEFC, 3550, MEDEC, -2119, MESUS, 899, MEREL, -873, RELV, -827, COARSE, 7, DECV, -611, SUSV, 1440, W(W_TIMPANI_0X),
    Z, KR(57, 74), FC, 8260, MEFC, 3550, MEDEC, -2119, MESUS, 899, MEREL, -873, RELV, -1107, COARSE, 0, FINE, -2, DECV, -925, SUSV, 1440, W(W_TIMPANI_0S0),
    Z, KR(57, 74), FC, 8260, MEFC, 3550, MEDEC, -2119, MESUS, 899, MEREL, -873, RELV, -131, COARSE, 34, FINE, 10, DECV, 203, SUSV, 1440, W(W_TIMPANI_0S1),
    Z, KR(75, 108), FC, 8502, MEFC, 3350, MEDEC, -2090, MESUS, 1000, MEREL, -1156, G_HOLDV, -3429, DECV, 1942, RELV, 1293, COARSE, 7, W(W_TIMPANI_0),
    Z, KR(75, 108), FC, 8502, MEFC, 3350, MEDEC, -2090, MESUS, 1000, MEREL, -1156, G_HOLDV, -3429, DECV, 1942, RELV, 1293, COARSE, 0, FINE, -2, W(W_TIMPANI_0P0),
    Z, KR(75, 108), FC, 8502, MEFC, 3350, MEDEC, -2090, MESUS, 1000, MEREL, -1156, G_HOLDV, -3429, DECV, 1942, RELV, 1293, COARSE, 22, FINE, -33, W(W_TIMPANI_0P1),
    Z, KR(75, 108), FC, 8502, MEFC, 3350, MEDEC, -2090, MESUS, 1000, MEREL, -1156, G_HOLDV, -3429, DECV, 1942, RELV, 1293, COARSE, 13, FINE, 37, W(W_TIMPANI_0P2),
    Z, KR(75, 108), FC, 13494, RESO, 0, ATKV, -12000, G_HOLDV, -12000, DECV, -2122, SUSV, 1440, RELV, -2122, ATTEN, 175, W(W_HISS),
    Z, KR(75, 108), FC, 8502, MEFC, 3350, MEDEC, -2090, MESUS, 1000, MEREL, -1156, RELV, -2548, COARSE, 7, DECV, -2488, SUSV, 1440, W(W_TIMPANI_0X),
    Z, KR(75, 108), FC, 8502, MEFC, 3350, MEDEC, -2090, MESUS, 1000, MEREL, -1156, RELV, -2657, COARSE, 0, FINE, -2, DECV, -2601, SUSV, 1440, W(W_TIMPANI_0S0),
    Z, KR(75, 100), FC, 8502, MEFC, 3350, MEDEC, -2090, MESUS, 1000, MEREL, -1156, RELV, -1696, COARSE, 34, FINE, 10, DECV, -1597, SUSV, 1440, W(W_TIMPANI_0S1),
    END};
/* Choir: fitted to TimGM6mb program 52 "Choir Aahs" by timfit.py */
static const short inst_fit_choir[] = {
    Z, LOOP, RELV, 316, ATTEN, -175,
    Z, KR(12, 42), ATKV, -8857, G_PAN, 300, FINE, -16, W(W_CHOIR_12),
    Z, KR(43, 49), G_PAN, 300, FINE, -16, W(W_CHOIR_43),
    Z, KR(50, 55), G_PAN, 300, FINE, -16, W(W_CHOIR_50),
    Z, KR(56, 61), G_PAN, 300, FINE, -16, W(W_CHOIR_56),
    Z, KR(62, 69), G_PAN, 300, FINE, -16, W(W_CHOIR_62),
    Z, KR(70, 79), G_PAN, 300, FINE, -16, W(W_CHOIR_70),
    Z, KR(80, 127), G_PAN, 300, FINE, -16, W(W_CHOIR_80),
    Z, KR(12, 42), ATKV, -8857, G_PAN, -300, W(W_CHOIR_12),
    Z, KR(43, 49), G_PAN, -300, W(W_CHOIR_43),
    Z, KR(50, 55), G_PAN, -300, W(W_CHOIR_50),
    Z, KR(56, 61), G_PAN, -300, W(W_CHOIR_56),
    Z, KR(62, 69), G_PAN, -300, W(W_CHOIR_62),
    Z, KR(70, 79), G_PAN, -300, W(W_CHOIR_70),
    Z, KR(80, 127), G_PAN, -300, W(W_CHOIR_80),
    Z, KR(0, 52), FC, 7317, MEFC, 3937, MEDEC, 5169, MESUS, 55, MEREL, 101, ATKV, -6071, G_HOLDV, 242, DECV, 5781, SUSV, 2, RELV, 257, ATTEN, -20, W(W_CHOIR_0),
    Z, KR(53, 58), FC, 7317, MEFC, 3937, MEDEC, 5169, MESUS, 55, MEREL, 101, ATKV, -6071, G_HOLDV, 242, DECV, 5781, SUSV, 2, RELV, 181, ATTEN, -13, W(W_CHOIR_53),
    Z, KR(59, 62), FC, 7375, MEFC, 3937, MEDEC, 5169, MESUS, 55, MEREL, 101, ATKV, -6071, G_HOLDV, 242, DECV, 5781, SUSV, 2, RELV, 181, ATTEN, -13, W(W_CHOIR_59),
    Z, KR(63, 65), FC, 7375, MEFC, 4050, MEDEC, 5169, MESUS, 55, MEREL, 101, ATKV, -6071, G_HOLDV, 242, DECV, 5781, SUSV, 2, RELV, 181, COARSE, 1, ATTEN, -13, W(W_CHOIR_63),
    Z, KR(66, 69), FC, 7375, MEFC, 4050, MEDEC, 5169, MESUS, 55, MEREL, 101, ATKV, -6071, G_HOLDV, 242, DECV, 5781, SUSV, 2, RELV, 181, ATTEN, -13, W(W_CHOIR_66),
    Z, KR(70, 73), FC, 7375, MEFC, 4050, MEDEC, 5169, MESUS, 55, MEREL, 101, ATKV, -6071, G_HOLDV, 242, DECV, 5781, SUSV, 2, RELV, 181, ATTEN, -13, W(W_CHOIR_70B),
    Z, KR(74, 96), FC, 7375, MEFC, 4050, MEDEC, 5169, MESUS, 55, MEREL, 101, ATKV, -6071, G_HOLDV, 242, DECV, 5781, SUSV, 2, RELV, 181, ATTEN, -13, W(W_CHOIR_74),
    Z, KR(97, 108), FC, 7551, MEFC, 4050, MEDEC, 5169, MESUS, 55, MEREL, 101, ATKV, -6071, G_HOLDV, 242, DECV, 5781, SUSV, 2, RELV, 181, ATTEN, 40, W(W_CHOIR_97),
    END};
/* Orchhit: fitted to TimGM6mb program 55 "Orchestra Hit" by timfit.py */
static const short inst_fit_orchhit[] = {
    Z, LOOP, MEATK, -6773, MEREL, 6043, RELV, 1449, COARSE, -48, FINE, 1, ATTEN, 82, DECV, 2666, SUSV, 1440,
    Z, KR(0, 108), G_PAN, 4, W(W_ORCHHIT_0),
    Z, KR(0, 108), RELV, 1092, W(W_ORCHHIT_0X),
    Z, KR(0, 108), RELV, 959, G_PAN, 4, COARSE, -60, DECV, 3866, W(W_ORCHHIT_0),
    Z, KR(0, 108), RELV, 816, COARSE, -60, DECV, 3866, W(W_ORCHHIT_0X),
    END};
/* Hstrings: hand-written (fitbank.json) */
static const short inst_fit_hstrings[] = {
    Z, ATKV, -6773, RELV, 0, ATTEN, 75, LOOP,
    Z, VIB, 10, FC, 11108, MLV, 20, RELV, -1586, FINE, -3, W(W_OBOE),
    Z, VIB, 10, FC, 11108, MLV, 20, RELV, -1586, FINE, 3, W(W_OBOE),
    Z, KR(0, 95), VIB, 10, MLV, 20, ATTEN, 250, W(W_SAW),
    Z, KR(0, 59), VIB, 10, FC, 9521, MLV, 20, ATTEN, 250, W(W_SAW),
    END};
#endif
#if MM_FIT_BRASS
/* Trombone: fitted to TimGM6mb program 57 "Trombone" by timfit.py */
static const short inst_fit_trombone[] = {
    Z, LOOP, FC, 9023, MEFC, 1687, MEDEC, 2179, MESUS, 1000, MEREL, 101, RELV, -2143, G_MODLFO_PITCH, 10, G_MODLFO_DELAY, -1019, G_MODLFO_FREQ, -897, ATTEN, 50,
    Z, KR(0, 54), MEFC, 1575, G_MODENV_HOLD, -2544, W(W_TROMBONE_0),
    Z, KR(55, 59), G_MODENV_HOLD, -2544, W(W_TROMBONE_55),
    Z, KR(60, 64), FC, 9091, MEFC, 2025, G_MODENV_HOLD, -3429, MEDEC, 2460, W(W_TROMBONE_60),
    Z, KR(65, 69), MEFC, 2025, W(W_TROMBONE_65),
    Z, KR(70, 95), FC, 8916, MEFC, 1800, MEDEC, 1293, W(W_TROMBONE_70),
    Z, KR(96, 108), FC, 8815, MEDEC, 888, MEREL, -2143, W(W_TROMBONE_96),
    END};
/* Trumpet: fitted to TimGM6mb program 56 "SoloTrumpet" by timfit.py */
static const short inst_fit_trumpet[] = {
    Z, LOOP, ATKV, -10057, DECV, 4767, SUSV, 13, RELV, -1060, ATTEN, -82,
    Z, KR(12, 56), W(W_TRUMPET_12),
    Z, KR(57, 63), W(W_TRUMPET_57),
    Z, KR(64, 67), W(W_TRUMPET_64),
    Z, KR(68, 71), W(W_TRUMPET_68),
    Z, KR(72, 75), W(W_TRUMPET_72),
    Z, KR(76, 81), W(W_TRUMPET_76),
    Z, KR(82, 119), W(W_TRUMPET_82),
    END};
/* Mutehorn: hand-written (fitbank.json) */
static const short inst_fit_mutehorn[] = {
    Z, ATKV, -5186, RELV, -2084, LOOP, VELFC, 2400, FC, 7600, RESO, 20,
        MEATK, -4500, MEDEC, -1200, MESUS, 400, MEFC, 3200, MEREL, -2084,
    Z, W(W_SAW),
    END};
/* Hhorn: hand-written (fitbank.json) */
static const short inst_fit_hhorn[] = {
    Z, ATKV, -5186, RELV, -2084, LOOP, VELFC, 2400, FC, 7600, RESO, 20, MEATK, -4500, MEDEC, -1200, MESUS, 400, MEFC, 3200, MEREL, -2084, VIB, 8, VIBDLY, -1200, VIBFREQ, -800,
    Z, FINE, -4, W(W_SAW),
    Z, FINE, 4, W(W_SAW),
    END};
#endif
#if MM_FIT_REED
/* Tenorsax: fitted to TimGM6mb program 66 "Tenor Sax (TB) v2.3" by timfit.py */
static const short inst_fit_tenorsax[] = {
    Z, LOOP, FC, 9614, MEFC, 1912, MEDEC, 2460, MESUS, 548, MEREL, 101, DECV, 3743, SUSV, 23, RELV, -1402, G_MODLFO_PITCH, 9, G_MODLFO_DELAY, -386, G_MODLFO_FREQ, -922, ATTEN, 2,
    Z, KR(0, 49), MEFC, 1662, MEDEC, 2615, MESUS, 551, G_MODLFO_VOL, 20, G_MODLFO_FREQ, -897, G_VIBLFO_PITCH, 9, G_VIBLFO_DELAY, -386, G_VIBLFO_FREQ, -897, ATTEN, -1, W(W_TENORSAX_0),
    Z, KR(50, 53), MEATK, -3869, MESUS, 580, MEREL, -35, DECV, 5023, SUSV, 11, G_MODLFO_VOL, 20, G_VIBLFO_PITCH, 9, G_VIBLFO_DELAY, -386, G_VIBLFO_FREQ, -897, ATTEN, -83, W(W_TENORSAX_50),
    Z, KR(54, 59), MEFC, 1637, MESUS, 529, G_MODLFO_VOL, 22, G_VIBLFO_PITCH, 9, G_VIBLFO_DELAY, -386, G_VIBLFO_FREQ, -897, ATTEN, 17, W(W_TENORSAX_54),
    Z, KR(60, 64), FC, 9521, MEFC, 1800, G_MODLFO_VOL, 25, G_VIBLFO_PITCH, 9, G_VIBLFO_DELAY, -386, G_VIBLFO_FREQ, -897, W(W_TENORSAX_60),
    Z, KR(65, 69), FC, 9521, MEFC, 1900, MEATK, -200, ATKV, -6386, DECV, 5023, SUSV, 11, G_MODLFO_VOL, 25, G_VIBLFO_PITCH, 9, G_VIBLFO_DELAY, -386, G_VIBLFO_FREQ, -897, ATTEN, 25, W(W_TENORSAX_65),
    Z, KR(70, 82), FC, 9432, MEFC, 1800, MEATK, 386, MESUS, 527, ATKV, -7973, DECV, 6386, SUSV, 4, G_MODLFO_PITCH, 10, G_MODLFO_VOL, 20, ATTEN, -28, W(W_TENORSAX_70),
    Z, KR(83, 127), FC, 9606, MESUS, 485, G_MODLFO_PITCH, 10, G_MODLFO_DELAY, -1016, G_MODLFO_FREQ, -767, W(W_TENORSAX_83),
    END};
/* Clarinet: fitted to TimGM6mb program 71 "Clarinet" by timfit.py */
static const short inst_fit_clarinet[] = {
    Z, LOOP, FC, 8320, MEFC, 2587, MEDEC, 2056, MESUS, 359, MEREL, 101, DECV, 1732, SUSV, 23, RELV, -1769, G_MODLFO_PITCH, 10, G_MODLFO_DELAY, -1076, G_MODLFO_FREQ, -725, ATTEN, 42,
    Z, KR(0, 58), ATTEN, 56, W(W_CLARINET_0),
    Z, KR(59, 63), W(W_CLARINET_59),
    Z, KR(64, 68), FC, 8143, G_MODENV_HOLD, -3429, ATTEN, 60, W(W_CLARINET_64),
    Z, KR(69, 72), ATTEN, 30, W(W_CLARINET_69),
    Z, KR(73, 75), MESUS, 338, W(W_CLARINET_73),
    Z, KR(76, 79), MEFC, 2700, MESUS, 286, ATTEN, 34, W(W_CLARINET_76),
    Z, KR(80, 96), MESUS, 212, ATTEN, 26, W(W_CLARINET_80),
    Z, KR(97, 108), MEDEC, 2460, MESUS, 170, ATTEN, 72, W(W_CLARINET_97),
    END};
/* Barilow: fitted to TimGM6mb program 67 "BariSax (TB) v2.3" by timfit.py */
static const short inst_fit_barilow[] = {
    Z, LOOP, FC, 8339, MEFC, 1900, MEDEC, 3504, MESUS, 200, MEREL, 117, ATKV, -7973, DECV, 2067, SUSV, 27, RELV, -1788, G_MODLFO_VOL, 20, G_MODLFO_DELAY, 0, G_MODLFO_FREQ, -1125,
    Z, KR(0, 40), W(W_BARILOW_0),
    END};
/* Bagpipe: fitted to TimGM6mb program 109 "Bagpipe" by timfit.py */
static const short inst_fit_bagpipe[] = {
    Z, LOOP, FC, 10206, MEFC, 1237, MEDEC, 2056, MEREL, 101, DECV, -1769, SUSV, 13, RELV, -1630, ATTEN, 74,
    Z, KR(0, 57), MEFC, 2587, MEATK, -7973, MEDEC, -1179, MESUS, 401, ATKV, -7518, G_HOLDV, -890, DECV, 2615, G_MODLFO_VOL, -8, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -3940, W(W_BAGPIPE_0),
    Z, KR(58, 86), FC, 9969, MEDEC, 2179, MESUS, 569, ATKV, -7518, SUSV, 23, FINE, 1, ATTEN, -82, W(W_BAGPIPE_58),
    Z, KR(87, 102), FC, 9915, MEFC, 1125, MESUS, 590, ATKV, -7271, G_HOLDV, -1179, DECV, 3453, RELV, -1253, FINE, 4, ATTEN, -68, W(W_BAGPIPE_87),
    Z, KR(103, 108), FC, 9969, RESO, 69, MEFC, 1350, MEDEC, -2522, ATKV, -7518, G_HOLDV, -1179, DECV, 2790, RELV, -1026, FINE, 3, ATTEN, 104, W(W_BAGPIPE_103),
    Z, KR(0, 57), MEPITCH, 1191, MEFC, 225, MEDEC, -6071, MESUS, 1000, MEREL, -6071, ATKV, -5959, DECV, 2460, FINE, 5, ATTEN, -20, W(W_BAGPIPE_0B),
    Z, KR(58, 86), FC, 9851, MEDEC, 2179, MESUS, 685, ATKV, -6531, FINE, 3, ATTEN, 180, W(W_BAGPIPE_58B),
    Z, KR(87, 102), FC, 10091, MEFC, 1462, MESUS, 244, ATKV, -6531, G_HOLDV, -1179, DECV, 3453, RELV, -1253, FINE, 4, ATTEN, 224, W(W_BAGPIPE_87B),
    Z, KR(103, 108), FC, 10028, MEFC, 1462, MESUS, 496, G_HOLDV, -1179, DECV, 2790, RELV, -1026, G_MODLFO_VOL, 16, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -699, FINE, 3, ATTEN, 704, W(W_BAGPIPE_103B),
    END};
#endif
#if MM_FIT_PIPE
/* Flute: fitted to TimGM6mb program 73 "Flute TB" by timfit.py */
static const short inst_fit_flute[] = {
    Z, LOOP, RELV, -816,
    Z, KR(0, 60), DECV, 4493, SUSV, 20, W(W_FLUTE_0),
    Z, KR(61, 65), ATKV, -9559, DECV, 4400, SUSV, 49, W(W_FLUTE_61),
    Z, KR(66, 68), ATKV, -9559, DECV, 4641, SUSV, 49, W(W_FLUTE_66),
    Z, KR(69, 71), ATKV, -9559, DECV, 4213, SUSV, 47, W(W_FLUTE_69),
    Z, KR(72, 76), ATKV, -9559, DECV, 5004, SUSV, 47, W(W_FLUTE_72),
    Z, KR(77, 80), ATKV, -9559, DECV, 4925, SUSV, 49, W(W_FLUTE_77),
    Z, KR(81, 84), ATKV, -9559, DECV, 5004, SUSV, 47, W(W_FLUTE_81),
    Z, KR(85, 89), DECV, 3819, SUSV, 49, RELV, -1083, W(W_FLUTE_85),
    Z, KR(90, 94), ATKV, -9559, DECV, 4874, SUSV, 16, W(W_FLUTE_90),
    Z, KR(95, 108), MEATK, -8590, MEDEC, 3846, MESUS, 116, MEREL, -1402, ATKV, -9559, W(W_FLUTE_95),
    END};
/* Twhistle: fitted to TimGM6mb program 78 "Whistle" by timfit.py */
static const short inst_fit_twhistle[] = {
    Z, LOOP, FC, 10206, MEPITCH, -177, MEDEC, -5118, MESUS, 1000, MEREL, -5221, ATKV, -3162, G_HOLDV, -3429, DECV, 5781, SUSV, 23, RELV, -1253, G_MODLFO_VOL, 9, G_MODLFO_DELAY, -1604, G_MODLFO_FREQ, -725, ATTEN, -28,
    Z, KR(0, 78), G_MODLFO_PITCH, 9, COARSE, -9, W(W_TWHISTLE_0),
    Z, KR(102, 108), FC, 10021, MEDEC, -5186, MEREL, -5186, FINE, 23, W(W_TWHISTLE_102),
    END};
/* Breath: hand-written (fitbank.json) */
static const short inst_fit_breath[] = {
    Z, LOOP,
    Z, FC, 10200, RESO, 30, ATKV, -7200, DECV, -500, SUSV, 1000, RELV, -3600, W(W_HISS),
    END};
/* Hwhistle: hand-written (fitbank.json) */
static const short inst_fit_hwhistle[] = {
    Z, ATKV, -7973, RELV, -884, LOOP,
    Z, FC, 10721, W(W_FLUTE),
    END};
#endif
#if MM_FIT_ORGAN
/* Drawbar: fitted to TimGM6mb program 16 "Organ 1" by timfit.py */
static const short inst_fit_drawbar[] = {
    Z, LOOP, FC, 7434, MEFC, 4950, MESUS, 220, MEREL, 101, DECV, 149, SUSV, 6, RELV, -2449, G_MODLFO_VOL, 8, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -254, COARSE, -12, FINE, -7, ATTEN, 48,
    Z, KR(0, 91), G_HOLDV, -3429, W(W_DRAWBAR_0),
    Z, KR(92, 104), G_HOLDV, -3429, FINE, 23, ATTEN, 80, W(W_DRAWBAR_92),
    Z, KR(105, 108), RELV, -2379, FINE, -21, ATTEN, 102, W(W_DRAWBAR_105),
    END};
/* Percorg: fitted to TimGM6mb program 17 "Organ 2" by timfit.py */
static const short inst_fit_percorg[] = {
    Z, LOOP, FC, 7434, MEFC, 4950, MEREL, 101, G_HOLDV, -3429, DECV, -1962, RELV, -2884, G_MODLFO_VOL, 3, G_MODLFO_DELAY, -2204, G_MODLFO_FREQ, -213, COARSE, -12, FINE, 4, ATTEN, 2,
    Z, KR(0, 80), W(W_PERCORG_0),
    Z, KR(81, 108), FINE, 3, ATTEN, 4, W(W_PERCORG_81),
    END};
/* Rockorg: fitted to TimGM6mb program 18 "Organ 3" by timfit.py */
static const short inst_fit_rockorg[] = {
    Z, LOOP, FC, 7434, MEFC, 1912, MEREL, 101, DECV, -314, RELV, -3506, ATTEN, -28,
    Z, KR(0, 23), MEFC, 4950, MEATK, -2778, G_HOLDV, -3429, DECV, -1769, RELV, -2884, G_MODLFO_PITCH, 18, G_MODLFO_VOL, 7, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -814, COARSE, -12, FINE, 4, ATTEN, 105, W(W_ROCKORG_0),
    Z, KR(0, 58), FC, 9678, MEATK, -7054, SUSV, 2, W(W_ROCKORG_0B),
    Z, KR(24, 80), MEFC, 4950, MEATK, -2778, G_HOLDV, -3429, DECV, -1962, RELV, -2884, G_MODLFO_PITCH, 18, G_MODLFO_VOL, 7, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -814, COARSE, -12, FINE, 4, ATTEN, 107, W(W_PERCORG_0),
    Z, KR(59, 66), FC, 9614, MEATK, -7054, SUSV, 2, ATTEN, -20, W(W_ROCKORG_59),
    Z, KR(67, 76), FC, 9793, MEATK, -7054, SUSV, 2, ATTEN, -13, W(W_ROCKORG_67),
    Z, KR(77, 85), FC, 9793, SUSV, 2, W(W_ROCKORG_77),
    Z, KR(81, 87), MEFC, 4950, MEATK, -2778, G_HOLDV, -3429, DECV, -1962, RELV, -2884, G_MODLFO_PITCH, 18, G_MODLFO_VOL, 7, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -814, COARSE, -12, FINE, 3, ATTEN, 118, W(W_PERCORG_81),
    Z, KR(86, 108), FC, 9793, SUSV, 2, COARSE, -12, FINE, 2, ATTEN, 49, W(W_ROCKORG_86),
    Z, KR(88, 108), MEFC, 4950, MEATK, -2778, G_HOLDV, -3429, DECV, -1962, SUSV, 23, RELV, -2884, G_MODLFO_PITCH, 18, G_MODLFO_VOL, 7, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -814, COARSE, -12, FINE, 3, ATTEN, 110, W(W_PERCORG_81),
    END};
/* Church: fitted to TimGM6mb program 19 "Church Organ" by timfit.py */
static const short inst_fit_church[] = {
    Z, LOOP, FC, 10269, MEFC, 1012, MEDEC, 4258, MESUS, 370, MEREL, 68, RELV, -735, COARSE, -12, FINE, 3, ATTEN, 102,
    Z, KR(0, 56), G_MODENV_HOLD, -8857, FINE, 8, W(W_CHURCH_0),
    Z, KR(57, 68), G_MODENV_HOLD, -8857, W(W_CHURCH_57),
    Z, KR(69, 80), G_MODENV_HOLD, -8857, W(W_CHURCH_69),
    Z, KR(81, 94), MEDEC, 4103, MEREL, 101, RELV, -765, FINE, 4, ATTEN, 94, W(W_CHURCH_81),
    Z, KR(95, 108), G_MODENV_HOLD, -8857, ATTEN, 94, W(W_CHURCH_95),
    END};
/* Reedorg: fitted to TimGM6mb program 20 "Reed Organ" by timfit.py */
static const short inst_fit_reedorg[] = {
    Z, LOOP, FC, 9793, MEFC, 225, MEREL, 101, ATKV, -6071, DECV, 427, SUSV, 181, RELV, -2222, ATTEN, 82,
    Z, KR(0, 55), FC, 7434, MEFC, 4275, ATKV, -4990, DECV, 1732, SUSV, 5, G_MODLFO_VOL, 1, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -725, W(W_REEDORG_0),
    Z, KR(0, 55), RESO, 30, MEDEC, -122, MESUS, 76, ATKV, -6014, DECV, 631, ATTEN, 201, W(W_REEDORG_0B),
    Z, KR(56, 61), FC, 7434, MEFC, 4275, ATKV, -4929, DECV, 1544, SUSV, 5, G_MODLFO_VOL, 1, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -725, W(W_REEDORG_56),
    Z, KR(56, 58), RESO, 30, MEDEC, -122, MESUS, 76, ATTEN, 193, W(W_REEDORG_0B),
    Z, KR(59, 60), RESO, 30, MEDEC, -122, MESUS, 76, ATKV, -6014, ATTEN, 193, W(W_REEDORG_59),
    Z, KR(61, 64), RESO, 30, MEDEC, -122, MESUS, 76, ATTEN, 186, W(W_REEDORG_61),
    Z, KR(62, 67), FC, 7434, MEFC, 4275, ATKV, -4990, DECV, 1544, SUSV, 5, G_MODLFO_VOL, 1, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -725, W(W_REEDORG_62),
    Z, KR(65, 68), RESO, 30, MEDEC, -122, MESUS, 76, ATTEN, 178, W(W_REEDORG_61),
    Z, KR(68, 73), FC, 7434, MEFC, 4275, ATKV, -4990, DECV, 1544, SUSV, 5, G_MODLFO_VOL, 1, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -725, W(W_REEDORG_68),
    Z, KR(69, 72), RESO, 30, MEDEC, -122, MESUS, 76, ATTEN, 186, W(W_REEDORG_69),
    Z, KR(73, 76), RESO, 30, MEDEC, -122, MESUS, 76, RELV, -2449, ATTEN, 186, W(W_REEDORG_73),
    Z, KR(74, 79), FC, 7434, MEFC, 4275, ATKV, -4990, DECV, 1544, SUSV, 5, G_MODLFO_VOL, 1, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -725, W(W_REEDORG_74),
    Z, KR(77, 80), RESO, 30, MEDEC, -122, MESUS, 76, ATTEN, 186, W(W_REEDORG_77),
    Z, KR(80, 84), FC, 7535, MEFC, 4275, ATKV, -4929, DECV, 1457, SUSV, 5, G_MODLFO_VOL, 1, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -725, ATTEN, 67, W(W_REEDORG_80),
    Z, KR(81, 84), RESO, 30, MEDEC, -122, MESUS, 76, SUSV, 202, ATTEN, 186, W(W_REEDORG_81),
    Z, KR(85, 98), FC, 7535, MEFC, 4275, ATKV, -4990, DECV, 1457, SUSV, 16, G_MODLFO_VOL, 1, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -725, ATTEN, 75, W(W_REEDORG_80),
    Z, KR(85, 105), RESO, 30, MEDEC, -122, MESUS, 76, ATTEN, 171, W(W_REEDORG_85),
    Z, KR(99, 108), FC, 7633, MEFC, 4275, ATKV, -5053, DECV, 1293, SUSV, 16, G_MODLFO_VOL, 1, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -725, ATTEN, 90, W(W_REEDORG_99),
    Z, KR(106, 108), RESO, 30, MEDEC, -122, MESUS, 76, ATKV, -6253, ATTEN, 178, W(W_REEDORG_106),
    END};
/* Accord: fitted to TimGM6mb program 21 "Accordion" by timfit.py */
static const short inst_fit_accord[] = {
    Z, LOOP, FC, 10721, MEFC, 1350, MEDEC, -2044, MEREL, -4169, DECV, -26, SUSV, 18, RELV, -2694, ATTEN, 122,
    Z, KR(0, 44), MEDEC, 959, DECV, 1165, SUSV, 24, RELV, -2590, W(W_ACCORD_0),
    Z, KR(0, 44), FC, 10921, MESUS, 1000, ATKV, -9173, COARSE, 12, FINE, -8, ATTEN, 202, W(W_ACCORD_0),
    Z, KR(45, 56), MEDEC, 959, DECV, 1165, SUSV, 24, RELV, -2590, W(W_REEDORG_0B),
    Z, KR(45, 50), FC, 10921, MESUS, 1000, ATKV, -9173, COARSE, 12, FINE, -11, ATTEN, 202, W(W_REEDORG_59),
    Z, KR(51, 56), FC, 10921, MESUS, 1000, ATKV, -9173, COARSE, 12, FINE, 7, ATTEN, 202, W(W_REEDORG_61),
    Z, KR(57, 61), MEDEC, 959, DECV, 1165, SUSV, 24, RELV, -2590, W(W_REEDORG_59),
    Z, KR(57, 60), FC, 10921, MESUS, 1000, ATKV, -9173, COARSE, 12, FINE, 8, ATTEN, 202, W(W_REEDORG_69),
    Z, KR(61, 64), FC, 10921, MESUS, 1000, ATKV, -9173, RELV, -2931, COARSE, 12, FINE, -37, ATTEN, 202, W(W_REEDORG_73),
    Z, KR(62, 68), MEDEC, 959, DECV, 1165, SUSV, 24, RELV, -2590, W(W_REEDORG_61),
    Z, KR(65, 68), FC, 10921, MESUS, 1000, ATKV, -9173, COARSE, 12, FINE, -47, ATTEN, 202, W(W_REEDORG_77),
    Z, KR(69, 72), MEDEC, 959, DECV, 1165, SUSV, 24, RELV, -2590, W(W_REEDORG_69),
    Z, KR(69, 72), FC, 10921, MESUS, 1000, ATKV, -9173, COARSE, 12, FINE, -61, ATTEN, 202, W(W_REEDORG_81),
    Z, KR(73, 76), MEDEC, 959, DECV, 1165, SUSV, 24, RELV, -2830, W(W_REEDORG_73),
    Z, KR(73, 80), FC, 10921, MESUS, 1000, ATKV, -9173, COARSE, 12, FINE, -62, ATTEN, 202, W(W_REEDORG_85),
    Z, KR(77, 80), MEDEC, 959, DECV, 1165, SUSV, 24, RELV, -2590, W(W_REEDORG_77),
    Z, KR(81, 84), MEDEC, 959, DECV, 1165, SUSV, 24, RELV, -2590, W(W_REEDORG_81),
    Z, KR(81, 84), FC, 10921, MESUS, 1000, ATKV, -9173, COARSE, 12, FINE, -63, ATTEN, 210, W(W_REEDORG_85),
    Z, KR(85, 93), MEDEC, 959, DECV, 1165, SUSV, 24, RELV, -2590, W(W_REEDORG_85),
    Z, KR(85, 88), FC, 10921, MESUS, 1000, ATKV, -9173, COARSE, 12, FINE, -63, ATTEN, 216, W(W_REEDORG_85),
    Z, KR(89, 98), FC, 10863, MESUS, 1000, ATKV, -9173, COARSE, 12, FINE, 3, ATTEN, 240, W(W_REEDORG_106),
    Z, KR(94, 96), MEDEC, 959, DECV, 1165, SUSV, 24, RELV, -2590, W(W_REEDORG_85),
    Z, KR(97, 108), MEDEC, 959, DECV, 1165, SUSV, 24, RELV, -2590, W(W_REEDORG_106),
    Z, KR(99, 108), FC, 10921, MESUS, 1000, ATKV, -9173, ATTEN, 284, W(W_REEDORG_106),
    END};
/* Harmon: fitted to TimGM6mb program 22 "Harmonica" by timfit.py */
static const short inst_fit_harmon[] = {
    Z, LOOP, FC, 9320, MEFC, 2025, MEDEC, 2460, MESUS, 496, MEREL, 101, G_HOLDV, -1527, DECV, 4103, RELV, -3068, G_MODLFO_VOL, 7, G_MODLFO_DELAY, -792, G_MODLFO_FREQ, -718, ATTEN, 105,
    Z, KR(0, 59), ATKV, -6861, W(W_HARMON_0),
    Z, KR(60, 64), MESUS, 475, ATTEN, 97, W(W_HARMON_60),
    Z, KR(65, 70), MESUS, 454, W(W_HARMON_65),
    Z, KR(71, 73), MESUS, 433, ATKV, -7657, ATTEN, 60, W(W_HARMON_71),
    Z, KR(74, 90), MESUS, 412, ATKV, -8359, ATTEN, 58, W(W_HARMON_74),
    Z, KR(91, 108), MEFC, 2137, MESUS, 401, ATKV, -8155, SUSV, 2, ATTEN, 76, W(W_HARMON_91),
    END};
/* Bandon: fitted to TimGM6mb program 23 "Bandoneon" by timfit.py */
static const short inst_fit_bandon[] = {
    Z, LOOP, FC, 10760, MEFC, 1237, MEREL, -2804, DECV, 1813, SUSV, 43, RELV, -3284, ATTEN, 109,
    Z, KR(0, 47), FC, 10465, W(W_REEDORG_0B),
    Z, KR(0, 47), G_MODENV_HOLD, -8857, MEDEC, 1449, ATKV, -7054, G_HOLDV, -6861, COARSE, 12, FINE, 6, ATTEN, 199, W(W_HARMON_0),
    Z, KR(48, 56), FC, 10465, W(W_REEDORG_0B),
    Z, KR(48, 52), G_MODENV_HOLD, -8857, MEDEC, 1449, ATKV, -7054, G_HOLDV, -6861, COARSE, 12, FINE, 7, ATTEN, 214, W(W_HARMON_60),
    Z, KR(53, 58), G_MODENV_HOLD, -8857, MEDEC, 1449, ATKV, -7054, G_HOLDV, -6861, COARSE, 12, FINE, -26, ATTEN, 259, W(W_HARMON_65),
    Z, KR(57, 61), FC, 10465, W(W_REEDORG_59),
    Z, KR(59, 61), G_MODENV_HOLD, -8857, MEDEC, 1449, ATKV, -7054, G_HOLDV, -6861, COARSE, 12, FINE, -33, ATTEN, 274, W(W_HARMON_71),
    Z, KR(62, 65), FC, 10495, MEFC, 1250, MEREL, -2507, ATKV, -8359, DECV, 1783, SUSV, 45, RELV, -3319, W(W_REEDORG_61),
    Z, KR(62, 67), G_MODENV_HOLD, -8857, MEDEC, 1349, ATKV, -7054, G_HOLDV, -6861, COARSE, 12, FINE, 6, ATTEN, 289, W(W_HARMON_74),
    Z, KR(66, 72), FC, 10495, MEFC, 1250, MEREL, -2931, ATKV, -8590, DECV, 1783, SUSV, 45, RELV, -3319, W(W_REEDORG_69),
    Z, KR(68, 72), G_MODENV_HOLD, -8857, MEDEC, 1349, ATKV, -7054, G_HOLDV, -6861, COARSE, 12, FINE, 6, ATTEN, 297, W(W_HARMON_74),
    Z, KR(73, 76), FC, 10495, MEFC, 1250, MEREL, -2710, ATKV, -8590, DECV, 1783, SUSV, 45, RELV, -3343, W(W_REEDORG_73),
    Z, KR(73, 78), G_MODENV_HOLD, -8857, MEDEC, 1349, ATKV, -7054, G_HOLDV, -6861, COARSE, 12, FINE, 5, ATTEN, 304, W(W_HARMON_74),
    Z, KR(77, 80), FC, 10495, MEFC, 1250, MEREL, -2812, ATKV, -8359, DECV, 1783, SUSV, 45, RELV, -3319, W(W_REEDORG_77),
    Z, KR(79, 99), FC, 10642, MEDEC, 1373, MEREL, -2830, ATKV, -7054, DECV, 1783, SUSV, 32, RELV, -3261, COARSE, 12, FINE, 3, ATTEN, 319, W(W_HARMON_91),
    Z, KR(81, 84), FC, 10495, MEFC, 1247, MEREL, -2812, ATKV, -8359, DECV, 1783, SUSV, 45, RELV, -3319, W(W_REEDORG_81),
    Z, KR(85, 99), FC, 10495, MEFC, 1250, MEREL, -2710, ATKV, -8359, DECV, 1783, SUSV, 45, RELV, -3319, W(W_REEDORG_85),
    Z, KR(100, 108), FC, 10495, MEFC, 1251, MEREL, -2507, ATKV, -8155, DECV, 1687, SUSV, 45, RELV, -3319, ATTEN, 91, W(W_REEDORG_106),
    Z, KR(100, 108), MEDEC, 1373, MEREL, -2830, ATKV, -7054, DECV, 1783, RELV, -3261, ATTEN, 349, W(W_HARMON_91),
    END};
#endif
#if MM_FIT_LEAD
/* Square: fitted to TimGM6mb program 80 "Square Wave" by timfit.py */
static const short inst_fit_square[] = {
    Z, LOOP, FC, 10500, MEFC, 787, MEDEC, -1253, MEREL, 101, DECV, 5169, SUSV, 2, RELV, -1652, ATTEN, -18,
    Z, KR(0, 54), MESUS, 97, FINE, -2, W(W_SQUARE_0),
    Z, KR(55, 66), MESUS, 97, ATTEN, -25, W(W_SQUARE_55),
    Z, KR(67, 78), MESUS, 23, ATTEN, 24, W(W_SQUARE_67),
    Z, KR(79, 90), FC, 10563, G_PAN, 4, FINE, 1, ATTEN, 69, W(W_SQUARE_79),
    Z, KR(91, 102), FC, 10619, G_PAN, 4, FINE, 2, ATTEN, 100, W(W_SQUARE_91),
    Z, KR(103, 108), FC, 10619, G_PAN, 4, FINE, 1, ATTEN, 100, W(W_SQUARE_103),
    Z, KR(0, 54), MEPITCH, 19, MEDEC, -3573, MESUS, 1000, SUSV, 34, G_PAN, 4, FINE, 4, W(W_SQUARE_0),
    Z, KR(55, 66), MEPITCH, 19, MEDEC, -3573, MESUS, 1000, SUSV, 34, G_PAN, 4, FINE, 6, ATTEN, -25, W(W_SQUARE_55),
    Z, KR(67, 78), MEPITCH, 19, MEDEC, -3573, MESUS, 1000, SUSV, 34, G_PAN, 4, FINE, 6, ATTEN, 24, W(W_SQUARE_67),
    Z, KR(79, 90), FC, 10563, MEPITCH, 19, MEDEC, -3573, MESUS, 1000, SUSV, 34, G_PAN, 4, FINE, 6, ATTEN, 84, W(W_SQUARE_79),
    Z, KR(91, 102), FC, 10619, MEPITCH, 19, MEDEC, -3573, MESUS, 1000, SUSV, 34, G_PAN, 4, FINE, 7, ATTEN, 107, W(W_SQUARE_91),
    Z, KR(103, 108), FC, 10619, MEPITCH, 19, MEDEC, -3573, MESUS, 1000, SUSV, 34, FINE, 5, ATTEN, 107, W(W_SQUARE_103),
    END};
/* Sawlead: fitted to TimGM6mb program 81 "Saw Wave" by timfit.py */
static const short inst_fit_sawlead[] = {
    Z, LOOP, FC, 8123, MEFC, 3487, MEDEC, -3869, MESUS, 1000, MEREL, 101, DECV, 5781, RELV, -1652, ATTEN, 137,
    Z, KR(0, 41), FC, 7623, MEDEC, 2690, MESUS, 821, FINE, -5, W(W_SAWLEAD_0),
    Z, KR(42, 54), FC, 7823, MEDEC, 2588, MESUS, 716, FINE, -10, ATTEN, -28, W(W_SAWLEAD_42),
    Z, KR(55, 66), FC, 7924, MEDEC, 2588, MESUS, 611, FINE, -2, ATTEN, 22, W(W_SAWLEAD_55),
    Z, KR(67, 78), MEDEC, 2493, MESUS, 506, FINE, -1, ATTEN, 50, W(W_SAWLEAD_67),
    Z, KR(79, 90), MEDEC, 2493, MESUS, 401, ATTEN, 67, W(W_SAWLEAD_79),
    Z, KR(91, 100), FC, 8321, MEDEC, 2489, MESUS, 296, COARSE, -1, FINE, 19, ATTEN, 157, W(W_SAWLEAD_91),
    Z, KR(101, 108), FC, 8321, MEDEC, 2391, MESUS, 191, FINE, 1, ATTEN, 150, W(W_SAWLEAD_101),
    Z, KR(0, 41), FC, 10091, MEPITCH, 28, MEFC, 787, MEREL, -3573, DECV, 4556, SUSV, 34, FINE, 7, ATTEN, 147, W(W_SAWLEAD_0),
    Z, KR(42, 54), FC, 10147, MEPITCH, 28, MEFC, 787, MEREL, -3573, DECV, 4556, SUSV, 34, FINE, 2, ATTEN, -18, W(W_SAWLEAD_42),
    Z, KR(55, 66), FC, 10206, MEPITCH, 19, MEFC, 787, MEREL, -3573, DECV, 4556, SUSV, 34, FINE, 9, ATTEN, 32, W(W_SAWLEAD_55),
    Z, KR(67, 78), FC, 10269, MEPITCH, 19, MEFC, 787, MEREL, -3573, DECV, 4556, SUSV, 34, FINE, 9, ATTEN, 60, W(W_SAWLEAD_67),
    Z, KR(79, 90), FC, 10269, MEPITCH, 19, MEFC, 787, MEREL, -3573, DECV, 4556, SUSV, 34, FINE, 5, ATTEN, 71, W(W_SAWLEAD_79),
    Z, KR(91, 100), FC, 10324, MEPITCH, 19, MEFC, 787, MEREL, -3573, DECV, 4556, SUSV, 34, COARSE, -1, FINE, 27, ATTEN, 143, W(W_SAWLEAD_91),
    Z, KR(101, 108), FC, 10383, MEPITCH, 19, MEFC, 787, MEREL, -3573, DECV, 4556, SUSV, 34, FINE, 7, ATTEN, 124, W(W_SAWLEAD_101),
    END};
/* Calliope: fitted to TimGM6mb program 82 "Synth Calliope" by timfit.py */
static const short inst_fit_calliope[] = {
    Z, LOOP, FC, 8024, MEFC, 3937, MEDEC, 427, MESUS, 454, MEREL, 101, ATKV, -8857, DECV, 1074, RELV, -2143, ATTEN, 12,
    Z, KR(0, 76), MEDEC, 1373, G_HOLDV, -3429, DECV, 1634, SUSV, 2, RELV, -2884, ATTEN, 80, W(W_CALLIOPE_0),
    Z, KR(77, 97), FC, 7907, MEDEC, 1217, G_HOLDV, -3429, DECV, 1634, SUSV, 2, RELV, -2884, ATTEN, 48, W(W_CALLIOPE_77),
    Z, KR(98, 108), MEDEC, 1074, G_HOLDV, -3429, DECV, 1634, SUSV, 2, RELV, -2884, ATTEN, 128, W(W_CALLIOPE_98),
    Z, KR(0, 59), FC, 6904, MEFC, 1687, MESUS, 527, ATKV, -6531, G_PAN, 4, W(W_CALLIOPE_0B),
    Z, KR(60, 73), FC, 7965, MEFC, 2025, MESUS, 496, ATKV, -6531, G_PAN, 4, W(W_CALLIOPE_60),
    Z, KR(74, 93), MEFC, 2362, MEDEC, 344, ATKV, -6531, ATTEN, 5, W(W_CALLIOPE_74),
    Z, KR(94, 108), MEFC, 3037, MEDEC, 257, MESUS, 380, ATKV, -6608, G_PAN, 4, ATTEN, 5, W(W_CALLIOPE_94),
    END};
/* Chiff: fitted to TimGM6mb program 83 "Chiffer Lead" by timfit.py */
static const short inst_fit_chiff[] = {
    Z, LOOP, FC, 7434, RESO, 33, MEFC, 562, MESUS, 1000, DECV, 5781, SUSV, 2, RELV, -2590, ATTEN, -30,
    Z, KR(0, 76), FC, 11388, RESO, 12, MEPITCH, 1191, ATKV, -6955, DECV, 257, SUSV, 265, RELV, -2884, G_MODLFO_VOL, 1, G_MODLFO_DELAY, -6386, G_MODLFO_FREQ, -780, W(W_CALLIOPE_0),
    Z, KR(77, 93), FC, 11505, RESO, 12, MEPITCH, 1191, MEFC, 1012, ATKV, -6955, DECV, 181, SUSV, 307, RELV, -2884, G_MODLFO_VOL, 1, G_MODLFO_DELAY, -6386, G_MODLFO_FREQ, -780, ATTEN, 110, W(W_CALLIOPE_77),
    Z, KR(94, 108), FC, 11505, RESO, 12, MEPITCH, 1013, ATKV, -6955, DECV, 257, SUSV, 338, RELV, -2884, G_MODLFO_VOL, 1, G_MODLFO_DELAY, -6386, G_MODLFO_FREQ, -780, FINE, 3, ATTEN, 364, W(W_CALLIOPE_98),
    Z, KR(0, 68), MEFC, 2700, G_MODENV_HOLD, -3429, MEDEC, -314, MEREL, -253, ATTEN, 57, W(W_CHIFF_0),
    Z, KR(69, 77), MEFC, 3150, G_MODENV_HOLD, -3429, MEDEC, -314, MESUS, 989, MEREL, -253, DECV, 5169, ATTEN, 64, W(W_CHIFF_69),
    Z, KR(78, 92), MEFC, 3487, G_MODENV_HOLD, -3429, MEDEC, -373, MESUS, 947, MEREL, -253, ATTEN, 34, W(W_CHIFF_69),
    Z, KR(93, 108), MEFC, 4050, G_MODENV_HOLD, -3429, MEDEC, -432, MESUS, 926, MEREL, -253, COARSE, -1, FINE, -47, ATTEN, 72, W(W_CHIFF_93),
    END};
/* Charang: fitted to TimGM6mb program 84 "Charang" by timfit.py */
static const short inst_fit_charang[] = {
    Z, LOOP, FC, 8024, MEFC, 3600, G_HOLDV, -3429, DECV, 4103, SUSV, 34, RELV, -4169, FINE, 3, ATTEN, 125,
    Z, KR(0, 42), MEDEC, 2179, MESUS, 653, MEREL, 101, RELV, -1630, ATTEN, 185, W(W_CHARANG_0),
    Z, KR(43, 47), MEDEC, 2179, MESUS, 632, MEREL, 101, RELV, -1868, ATTEN, -18, W(W_CHARANG_43),
    Z, KR(48, 52), MEFC, 3487, MEDEC, 2179, MESUS, 622, MEREL, 101, RELV, -2379, FINE, 2, ATTEN, 4, W(W_CHARANG_48),
    Z, KR(53, 56), MEDEC, 2179, MESUS, 590, MEREL, 101, DECV, 4556, RELV, -2590, FINE, 4, ATTEN, 7, W(W_CHARANG_53),
    Z, KR(57, 61), FC, 8438, MEDEC, 2179, MESUS, 569, MEREL, 101, DECV, 4556, RELV, -3068, ATTEN, 32, W(W_CHARANG_57),
    Z, KR(62, 66), MEDEC, 2179, MESUS, 548, MEREL, 101, RELV, -3506, FINE, 2, ATTEN, 27, W(W_CHARANG_62),
    Z, KR(67, 72), MEFC, 3375, MEDEC, 2179, MESUS, 506, MEREL, 101, SUSV, 44, RELV, -3506, ATTEN, -13, W(W_CHARANG_67),
    Z, KR(73, 96), MEDEC, 2179, MESUS, 464, MEREL, 101, DECV, 4556, RELV, -3790, ATTEN, -3, W(W_CHARANG_73),
    Z, KR(97, 108), MEDEC, 2179, MESUS, 328, MEREL, 101, SUSV, 44, RELV, -4461, ATTEN, 67, W(W_CHARANG_97),
    Z, KR(0, 47), FC, 8260, MEPITCH, 66, MEFC, 2812, DECV, 3203, SUSV, 265, COARSE, -1, FINE, 35, W(W_CHARANG_0B),
    Z, KR(48, 57), FC, 8260, MEPITCH, 66, MEFC, 2925, DECV, 3203, SUSV, 265, COARSE, -1, FINE, 33, W(W_CHARANG_48B),
    Z, KR(58, 71), FC, 8260, MEPITCH, 66, MEFC, 3262, DECV, 2790, SUSV, 265, COARSE, -1, FINE, 35, W(W_CHARANG_58),
    Z, KR(72, 78), FC, 8260, MEPITCH, 66, MEFC, 3375, DECV, 2615, SUSV, 265, COARSE, -1, FINE, 35, W(W_CHARANG_72),
    Z, KR(80, 93), FC, 8320, MEPITCH, 66, DECV, 2615, SUSV, 265, COARSE, -1, FINE, 35, W(W_CHARANG_80),
    Z, KR(94, 108), FC, 8320, MEPITCH, 66, MEFC, 3937, DECV, 2179, SUSV, 265, COARSE, -1, FINE, 36, W(W_CHARANG_94),
    END};
/* Voxlead: fitted to TimGM6mb program 85 "Solo Vox" by timfit.py */
static const short inst_fit_voxlead[] = {
    Z, LOOP, FC, 8965, MEFC, 562, MEDEC, 1634, MESUS, 1000, MEREL, 101, ATKV, -8155, G_HOLDV, -3429, DECV, 5781, SUSV, 23, RELV, -2143, ATTEN, -40,
    Z, KR(0, 94), FC, 10563, MEPITCH, -130, MEDEC, -5573, MEREL, -5573, ATKV, -8857, G_HOLDV, -2544, W(W_VOXLEAD_0),
    Z, KR(95, 108), FC, 10500, MEPITCH, -130, MEDEC, -5804, MEREL, -5804, ATKV, -8857, G_HOLDV, -1962, ATTEN, -35, W(W_VOXLEAD_95),
    Z, KR(0, 76), MEFC, 2925, MEATK, -8155, MEDEC, 1831, SUSV, 13, ATTEN, 50, W(W_CALLIOPE_0),
    Z, KR(77, 97), MEFC, 2925, MEATK, -8155, MESUS, 926, ATTEN, 15, W(W_CALLIOPE_77),
    Z, KR(98, 108), MEFC, 2812, MEATK, -8155, MESUS, 895, RELV, -2222, FINE, 3, ATTEN, 54, W(W_CALLIOPE_98),
    END};
/* Fifths: fitted to TimGM6mb program 86 "5th Saw Wave" by timfit.py */
static const short inst_fit_fifths[] = {
    Z, LOOP, FC, 6609, RESO, 21, MEFC, 5062, MEDEC, 441, MESUS, 1000, MEREL, 1457, DECV, 3747, SUSV, 23, RELV, 344, ATTEN, 12,
    Z, KR(0, 61), W(W_CALLIOPE_0B),
    Z, KR(62, 73), FC, 6904, ATTEN, -132, W(W_CALLIOPE_60),
    Z, KR(74, 97), FC, 7375, MESUS, 779, ATTEN, -128, W(W_CALLIOPE_74),
    Z, KR(98, 108), FC, 7610, MESUS, 706, ATTEN, -83, W(W_CALLIOPE_94),
    Z, KR(0, 61), FC, 6196, COARSE, -5, W(W_CALLIOPE_0B),
    Z, KR(62, 73), FC, 6310, MEDEC, 330, COARSE, -5, ATTEN, -132, W(W_CALLIOPE_60),
    Z, KR(74, 98), MESUS, 842, COARSE, -5, ATTEN, -128, W(W_CALLIOPE_74),
    Z, KR(99, 108), FC, 6962, MESUS, 790, COARSE, -5, ATTEN, -75, W(W_CALLIOPE_94),
    END};
/* Basslead: fitted to TimGM6mb program 87 "Bass & Lead" by timfit.py */
static const short inst_fit_basslead[] = {
    Z, LOOP, FC, 7375, RESO, 37, MEFC, 4050, MEDEC, 770, MESUS, 1000, DECV, 4103, G_PAN, -27, ATTEN, -86,
    Z, KR(0, 42), SUSV, 97, FINE, 4, ATTEN, -5, W(W_BASSLEAD_0),
    Z, KR(43, 54), MESUS, 874, SUSV, 97, FINE, 4, ATTEN, -170, W(W_BASSLEAD_43),
    Z, KR(55, 65), MESUS, 811, SUSV, 97, FINE, 4, ATTEN, -88, W(W_BASSLEAD_55),
    Z, KR(66, 81), MESUS, 706, SUSV, 97, FINE, 5, W(W_BASSLEAD_66),
    Z, KR(82, 98), MESUS, 664, SUSV, 97, FINE, 5, W(W_BASSLEAD_82),
    Z, KR(99, 108), MESUS, 622, SUSV, 97, FINE, 5, ATTEN, -36, W(W_SAWLEAD_101),
    Z, KR(0, 42), RESO, 45, MEDEC, -489, DECV, 6043, G_PAN, 35, ATTEN, 7, W(W_BASSLEAD_0),
    Z, KR(43, 54), RESO, 45, MEFC, 3937, MEDEC, -489, MESUS, 884, G_PAN, 35, ATTEN, -163, W(W_BASSLEAD_43),
    Z, KR(55, 65), RESO, 45, MEFC, 3937, MEDEC, -489, MESUS, 832, G_PAN, 35, W(W_BASSLEAD_55),
    Z, KR(66, 81), FC, 7494, RESO, 45, MEFC, 3937, MEDEC, -489, MESUS, 706, G_PAN, 35, FINE, 1, W(W_BASSLEAD_66),
    Z, KR(82, 98), FC, 7434, RESO, 45, MEDEC, -489, MESUS, 653, G_PAN, 35, FINE, 1, W(W_BASSLEAD_82),
    Z, KR(99, 108), FC, 7494, RESO, 45, MEDEC, -489, MESUS, 611, G_PAN, 35, FINE, 2, ATTEN, -36, W(W_SAWLEAD_101),
    END};
#endif
#if MM_FIT_CHROM
/* Celesta: fitted to TimGM6mb program 8 "Celesta" by timfit.py */
static const short inst_fit_celesta[] = {
    Z, LOOP, FC, 10206, MEFC, 1575, MEDEC, 1831, MESUS, 1000, MEREL, 1457, DECV, 3747, SUSV, 1440, RELV, 2179, ATTEN, 272,
    Z, KR(0, 71), SUSV, 1000, W(W_CELESTA_0),
    Z, KR(0, 71), SUSV, 1000, COARSE, 37, FINE, -22, W(W_CELESTA_0P0),
    Z, KR(0, 71), RELV, 2056, DECV, 3458, W(W_CELESTA_0X),
    Z, KR(0, 71), RELV, 2056, DECV, 3458, W(W_CELESTA_0Y),
    Z, KR(0, 71), RELV, 2042, COARSE, 37, FINE, -22, DECV, 3425, W(W_CELESTA_0S0),
    Z, KR(0, 71), RELV, 1962, COARSE, 17, FINE, 19, DECV, 3253, W(W_CELESTA_0S1),
    Z, KR(72, 96), MEATK, -8857, MEDEC, 1544, MEREL, 1217, DECV, 3203, SUSV, 1000, RELV, 1732, ATTEN, 280, W(W_CELESTA_0),
    Z, KR(72, 96), MEATK, -8857, MEDEC, 1544, MEREL, 1217, DECV, 3203, SUSV, 1000, RELV, 1732, ATTEN, 280, COARSE, 37, FINE, -22, W(W_CELESTA_0P0),
    Z, KR(72, 96), MEATK, -8857, MEDEC, 1544, MEREL, 1217, RELV, 1199, DECV, 2145, ATTEN, 280, W(W_CELESTA_0X),
    Z, KR(72, 96), MEATK, -8857, MEDEC, 1544, MEREL, 1217, RELV, 886, DECV, 1635, ATTEN, 280, W(W_CELESTA_0Y),
    Z, KR(72, 96), MEATK, -8857, MEDEC, 1544, MEREL, 1217, RELV, 488, COARSE, 37, FINE, -22, DECV, 1054, ATTEN, 280, W(W_CELESTA_0S0),
    Z, KR(72, 96), MEATK, -8857, MEDEC, 1544, MEREL, 1217, RELV, 12, COARSE, 17, FINE, 19, DECV, 425, ATTEN, 280, W(W_CELESTA_0S1),
    Z, KR(97, 108), MEDEC, 1217, MEREL, 1147, DECV, 2790, SUSV, 1000, RELV, 1373, ATTEN, 212, W(W_CELESTA_97),
    END};
/* Glock: fitted to TimGM6mb program 9 "Glockenspiel" by timfit.py */
static const short inst_fit_glock[] = {
    Z, LOOP, FC, 10091, MEFC, 1462, MEDEC, 4151, MESUS, 1000, MEREL, 6069, DECV, 5600, SUSV, 1440, RELV, 5566, ATTEN, 20,
    Z, KR(0, 50), G_HOLDV, -11959, SUSV, 1000, G_PAN, 4, W(W_GLOCK_0),
    Z, KR(0, 50), G_HOLDV, -11959, SUSV, 1000, G_PAN, 4, COARSE, 17, FINE, 45, W(W_GLOCK_0P0),
    Z, KR(0, 50), G_HOLDV, -11959, SUSV, 1000, G_PAN, 4, COARSE, 29, FINE, -23, W(W_GLOCK_0P1),
    Z, KR(0, 50), G_HOLDV, -11959, SUSV, 1000, G_PAN, 4, COARSE, 37, FINE, 12, W(W_GLOCK_0P2),
    Z, KR(0, 50), RELV, 4843, DECV, 4865, W(W_GLOCK_0X),
    Z, KR(0, 50), RELV, 4704, DECV, 4725, W(W_GLOCK_0Y),
    Z, KR(0, 50), RELV, 4593, COARSE, 37, FINE, 12, DECV, 4612, W(W_GLOCK_0S0),
    Z, KR(0, 50), RELV, 4614, COARSE, 29, FINE, -21, DECV, 4634, W(W_GLOCK_0S1),
    Z, KR(0, 50), RELV, 4843, COARSE, 17, FINE, 41, DECV, 4865, W(W_GLOCK_0S2),
    Z, KR(0, 50), RELV, 4843, COARSE, 41, FINE, -28, DECV, 4865, W(W_GLOCK_0S3),
    Z, KR(51, 95), MEDEC, 3192, MEREL, 4641, G_HOLDV, -11959, DECV, 4287, SUSV, 1000, RELV, 3602, G_PAN, 4, ATTEN, 10, W(W_GLOCK_0),
    Z, KR(51, 95), MEDEC, 3192, MEREL, 4641, G_HOLDV, -11959, DECV, 4287, SUSV, 1000, RELV, 3602, G_PAN, 4, ATTEN, 10, COARSE, 17, FINE, 45, W(W_GLOCK_0P0),
    Z, KR(51, 95), MEDEC, 3192, MEREL, 4641, G_HOLDV, -11959, DECV, 4287, SUSV, 1000, RELV, 3602, G_PAN, 4, ATTEN, 10, COARSE, 29, FINE, -23, W(W_GLOCK_0P1),
    Z, KR(51, 95), MEDEC, 3192, MEREL, 4641, G_HOLDV, -11959, DECV, 4287, SUSV, 1000, RELV, 3602, G_PAN, 4, ATTEN, 10, COARSE, 37, FINE, 12, W(W_GLOCK_0P2),
    Z, KR(51, 95), MEDEC, 3192, MEREL, 4641, RELV, 1893, DECV, 2118, ATTEN, 10, W(W_GLOCK_0X),
    Z, KR(51, 95), MEDEC, 3192, MEREL, 4641, RELV, 1069, DECV, 1205, ATTEN, 10, W(W_GLOCK_0Y),
    Z, KR(51, 95), MEDEC, 3192, MEREL, 4641, RELV, 858, COARSE, 37, FINE, 12, DECV, 978, ATTEN, 10, W(W_GLOCK_0S0),
    Z, KR(51, 95), MEDEC, 3192, MEREL, 4641, RELV, 897, COARSE, 29, FINE, -21, DECV, 1020, ATTEN, 10, W(W_GLOCK_0S1),
    Z, KR(51, 95), MEDEC, 3192, MEREL, 4641, RELV, 2105, COARSE, 17, FINE, 41, DECV, 2361, ATTEN, 10, W(W_GLOCK_0S2),
    Z, KR(51, 94), MEDEC, 3192, MEREL, 4641, RELV, 1523, COARSE, 41, FINE, -28, DECV, 1702, ATTEN, 10, W(W_GLOCK_0S3),
    Z, KR(96, 108), MEFC, 2025, MEDEC, -2312, MEREL, -1621, G_HOLDV, -11959, DECV, 3230, SUSV, 1000, RELV, 2581, FINE, 20, ATTEN, 65, W(W_GLOCK_96),
    Z, KR(96, 108), MEFC, 2025, MEDEC, -2312, MEREL, -1621, G_HOLDV, -11959, DECV, 3230, SUSV, 1000, RELV, 2581, ATTEN, 65, COARSE, 26, FINE, -25, W(W_GLOCK_96P0),
    Z, KR(96, 108), MEFC, 2025, MEDEC, -2312, MEREL, -1621, G_HOLDV, -11959, DECV, 3230, SUSV, 1000, RELV, 2581, ATTEN, 65, COARSE, 18, FINE, -29, W(W_GLOCK_96P1),
    END};
/* Musicbox: fitted to TimGM6mb program 10 "MusicBox" by timfit.py */
static const short inst_fit_musicbox[] = {
    Z, LOOP, MEREL, 2986, ATKV, -9559, DECV, 5271, SUSV, 66, RELV, 3119, ATTEN, -58,
    Z, KR(12, 119), W(W_MUSICBOX_12),
    END};
/* Vibra: fitted to TimGM6mb program 11 "Vibraphone" by timfit.py */
static const short inst_fit_vibra[] = {
    Z, LOOP, FC, 10206, MEFC, 1350, MEDEC, 2179, MESUS, 1000, MEREL, 181, DECV, 5169, SUSV, 1440, RELV, 770, G_MODLFO_VOL, 23, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, -780, FINE, 3, ATTEN, 161,
    Z, KR(0, 54), G_HOLDV, -3429, SUSV, 1000, W(W_VIBRA_0),
    Z, KR(0, 54), RELV, 714, DECV, 4562, W(W_VIBRA_0X),
    Z, KR(0, 54), RELV, 678, DECV, 4256, W(W_VIBRA_0Y),
    Z, KR(55, 69), MEDEC, 1732, MEREL, -53, G_HOLDV, -3429, DECV, 3747, SUSV, 1000, RELV, 631, ATTEN, 146, W(W_VIBRA_0),
    Z, KR(55, 69), MEDEC, 1732, MEREL, -53, RELV, 272, DECV, 2235, ATTEN, 146, W(W_VIBRA_0X),
    Z, KR(55, 69), MEDEC, 1732, MEREL, -53, RELV, 72, DECV, 1677, ATTEN, 146, W(W_VIBRA_0Y),
    Z, KR(70, 90), MEDEC, 1373, MEREL, -314, G_HOLDV, -3429, DECV, 3203, SUSV, 1000, RELV, 257, ATTEN, 178, W(W_VIBRA_70),
    Z, KR(70, 90), MEDEC, 1373, MEREL, -314, RELV, -740, DECV, 326, ATTEN, 178, W(W_VIBRA_70X),
    Z, KR(70, 90), MEDEC, 1373, MEREL, -314, RELV, -1162, DECV, -389, ATTEN, 178, W(W_VIBRA_70Y),
    Z, KR(91, 97), MEFC, 1375, MEDEC, 1074, MEREL, -566, G_HOLDV, -3429, DECV, 2615, SUSV, 1000, RELV, -53, ATTEN, 96, W(W_VIBRA_91),
    Z, KR(98, 108), FC, 10147, MEDEC, 1074, MEREL, -668, DECV, 2056, SUSV, 1000, RELV, -188, ATTEN, 101, W(W_VIBRA_91),
    END};
/* Marimba: fitted to TimGM6mb program 12 "Marimba" by timfit.py */
static const short inst_fit_marimba[] = {
    Z, LOOP, FC, 9915, MEFC, 1800, MEDEC, -1322, MESUS, 1000, MEREL, -1630, DECV, 2790, SUSV, 1440, RELV, 1732, FINE, 3, ATTEN, -14,
    Z, KR(0, 54), SUSV, 1000, G_PAN, 4, FINE, 4, W(W_MARIMBA_0),
    Z, KR(0, 54), RELV, 1637, FINE, 4, DECV, 2618, W(W_MARIMBA_0X),
    Z, KR(0, 54), RELV, 707, FINE, 4, DECV, 1212, W(W_MARIMBA_0Y),
    Z, KR(55, 89), MEDEC, -2306, MEREL, -2769, DECV, 1732, SUSV, 1000, RELV, 770, G_PAN, 4, ATTEN, 86, W(W_MARIMBA_55),
    Z, KR(55, 89), MEDEC, -2306, MEREL, -2769, RELV, -609, DECV, -239, ATTEN, 86, W(W_MARIMBA_55X),
    Z, KR(55, 89), MEDEC, -2306, MEREL, -2769, RELV, -2098, DECV, -1951, ATTEN, 86, W(W_MARIMBA_55Y),
    Z, KR(90, 108), MEDEC, -2710, MEREL, -3162, DECV, 1147, SUSV, 1000, RELV, 181, ATTEN, -19, W(W_MARIMBA_90),
    END};
/* Xylo: fitted to TimGM6mb program 13 "Xylophone" by timfit.py */
static const short inst_fit_xylo[] = {
    Z, LOOP, FC, 10269, MEFC, 1350, MEDEC, -188, MESUS, 1000, MEREL, -53, DECV, 713, SUSV, 1440, RELV, 888, FINE, 4, ATTEN, 35,
    Z, KR(0, 87), SUSV, 1000, G_PAN, -418, W(W_XYLO_0),
    Z, KR(0, 87), RELV, 548, DECV, 403, W(W_XYLO_0X),
    Z, KR(0, 87), RELV, -782, DECV, -851, W(W_XYLO_0Y),
    Z, KR(87, 87), MEDEC, -489, MEREL, -373, DECV, 101, SUSV, 1000, RELV, 427, G_PAN, -418, ATTEN, 5, W(W_XYLO_0),
    Z, KR(87, 87), MEDEC, -489, MEREL, -373, RELV, -1504, DECV, -1618, ATTEN, 5, W(W_XYLO_0X),
    Z, KR(87, 87), MEDEC, -489, MEREL, -373, RELV, -2768, DECV, -2824, ATTEN, 5, W(W_XYLO_0Y),
    Z, KR(88, 108), FC, 10308, MEDEC, -943, MEREL, -668, DECV, -489, SUSV, 1000, RELV, -314, G_PAN, -418, ATTEN, 218, W(W_XYLO_88),
    Z, KR(0, 87), SUSV, 1000, G_PAN, 311, ATTEN, 15, W(W_XYLO_0),
    Z, KR(0, 87), RELV, 548, DECV, 403, ATTEN, 15, W(W_XYLO_0X),
    Z, KR(0, 87), RELV, -782, DECV, -851, ATTEN, 15, W(W_XYLO_0Y),
    Z, KR(87, 87), MEDEC, -489, MEREL, -373, DECV, 101, SUSV, 1000, RELV, 427, G_PAN, 311, ATTEN, -15, W(W_XYLO_0),
    Z, KR(87, 87), MEDEC, -489, MEREL, -373, RELV, -1504, DECV, -1618, ATTEN, -15, W(W_XYLO_0X),
    Z, KR(87, 87), MEDEC, -489, MEREL, -373, RELV, -2768, DECV, -2824, ATTEN, -15, W(W_XYLO_0Y),
    Z, KR(88, 108), FC, 10308, MEDEC, -943, MEREL, -668, DECV, -489, SUSV, 1000, RELV, -314, G_PAN, 311, ATTEN, 198, W(W_XYLO_88),
    END};
/* Tubebell: fitted to TimGM6mb program 14 "Tubular Bells" by timfit.py */
static const short inst_fit_tubebell[] = {
    Z, LOOP, FC, 9260, MEFC, 2587, MEDEC, 949, MESUS, 1000, MEREL, 824, DECV, 5051, SUSV, 1000, RELV, 3946, ATTEN, 70,
    Z, KR(0, 108), G_HOLDV, -3429, G_PAN, 4, W(W_TUBEBELL_0),
    Z, KR(0, 108), G_HOLDV, -3429, G_PAN, 4, COARSE, -8, FINE, -14, W(W_TUBEBELL_0P0),
    Z, KR(0, 108), G_HOLDV, -3429, G_PAN, 4, COARSE, 4, FINE, -45, W(W_TUBEBELL_0P1),
    Z, KR(0, 108), G_HOLDV, -3429, G_PAN, 4, COARSE, 10, FINE, 23, W(W_TUBEBELL_0P2),
    Z, KR(0, 108), RELV, 3625, DECV, 4487, SUSV, 1440, W(W_TUBEBELL_0X),
    Z, KR(0, 108), RELV, 3188, DECV, 3816, SUSV, 1440, W(W_TUBEBELL_0Y),
    Z, KR(0, 106), RELV, 2649, COARSE, 28, FINE, 44, DECV, 3086, SUSV, 1440, W(W_TUBEBELL_0S0),
    Z, KR(0, 108), RELV, 3625, COARSE, 4, FINE, -47, DECV, 4487, SUSV, 1440, W(W_TUBEBELL_0S1),
    END};
/* Dulcimer: fitted to TimGM6mb program 15 "Dulcimer" by timfit.py */
static const short inst_fit_dulcimer[] = {
    Z, LOOP, FC, 7375, MEFC, 3825, MEDEC, 770, MESUS, 1000, MEREL, 181, DECV, 257, SUSV, 1000, RELV, 1074, FINE, 4, ATTEN, 177,
    Z, KR(0, 66), MEDEC, 1008, MEREL, 1457, FINE, 3, W(W_DULCIMER_0),
    Z, KR(67, 89), MEFC, 3712, MEDEC, 824, MESUS, 895, MEREL, 1217, RELV, 888, FINE, 3, W(W_DULCIMER_67),
    Z, KR(90, 108), MEFC, 3712, MESUS, 737, MEREL, 888, DECV, 17, W(W_DULCIMER_90),
    Z, KR(0, 85), MESUS, 685, DECV, 2615, W(W_DULCIMER_0B),
    Z, KR(86, 108), MEDEC, 427, MESUS, 506, DECV, 1942, RELV, 824, ATTEN, 185, W(W_DULCIMER_86),
    END};
#endif
#if MM_FIT_PADS
/* Fantasia: fitted to TimGM6mb program 88 "Fantasia" by timfit.py */
static const short inst_fit_fantasia[] = {
    Z, LOOP, FC, 6136, MEFC, 3487, MEREL, 101, DECV, 3747, SUSV, 23, RELV, 2056, ATTEN, -35,
    Z, KR(0, 61), RESO, 28, MEFC, 1012, ATKV, -5369, W(W_FANTASIA_0),
    Z, KR(62, 73), RESO, 28, MEFC, 1350, ATKV, -5369, ATTEN, -168, W(W_FANTASIA_62),
    Z, KR(74, 92), RESO, 28, MEFC, 1687, ATKV, -5369, ATTEN, -175, W(W_FANTASIA_74),
    Z, KR(93, 108), RESO, 28, MEFC, 1800, ATKV, -5369, ATTEN, -222, W(W_FANTASIA_93),
    Z, KR(0, 108), FC, 8024, MEDEC, 0, MESUS, 125, DECV, 2986, SUSV, 475, ATTEN, 132, W(W_FANTASIA_0B),
    Z, KR(61, 100), FC, 8024, MEDEC, -399, MESUS, 105, DECV, 2986, SUSV, 475, ATTEN, 193, W(W_FANTASIA_0B),
    END};
/* Warmpad: fitted to TimGM6mb program 89 "Warm Pad" by timfit.py */
static const short inst_fit_warmpad[] = {
    Z, LOOP, FC, 4855, RESO, 1, MEFC, 1687, MEREL, 5781, ATKV, -867, RELV, 1634, ATTEN, -88,
    Z, KR(0, 61), W(W_FANTASIA_0),
    Z, KR(62, 73), FC, 5274, MEFC, 2587, RELV, 1457, ATTEN, -201, W(W_FANTASIA_62),
    Z, KR(74, 92), FC, 5509, MEFC, 3150, RELV, 1217, ATTEN, -158, W(W_FANTASIA_74),
    Z, KR(93, 108), FC, 5739, MEFC, 3600, RELV, 1147, ATTEN, -91, W(W_FANTASIA_93),
    END};
/* Polypad: fitted to TimGM6mb program 90 "Poly Synth" by timfit.py */
static const short inst_fit_polypad[] = {
    Z, LOOP, FC, 7375, MEFC, 4162, MEDEC, -373, MESUS, 1000, MEREL, -122, DECV, 5169, SUSV, 13, RELV, 344, G_PAN, 35, ATTEN, 80,
    Z, KR(0, 61), RESO, 25, MEATK, -7518, MESUS, 748, W(W_FANTASIA_0),
    Z, KR(62, 73), RESO, 25, MEATK, -7518, MESUS, 727, ATTEN, -70, W(W_FANTASIA_62),
    Z, KR(74, 85), RESO, 25, MEATK, -7518, MESUS, 643, ATTEN, -100, W(W_FANTASIA_74),
    Z, KR(86, 92), FC, 7494, RESO, 25, MEFC, 3937, MEATK, -7518, MEDEC, -432, MESUS, 643, DECV, 4556, ATTEN, -92, W(W_FANTASIA_74),
    Z, KR(93, 108), FC, 7494, RESO, 25, MEATK, -7657, MESUS, 580, ATTEN, -63, W(W_FANTASIA_93),
    Z, KR(0, 59), FC, 7907, MEPITCH, -712, MEFC, 562, MEDEC, -6253, MEREL, -5959, ATKV, -7390, RELV, 427, G_PAN, -42, FINE, -4, W(W_FANTASIA_0),
    Z, KR(60, 74), FC, 8082, MEPITCH, -712, MEFC, 450, MEDEC, -6253, MEREL, -5959, ATKV, -7390, RELV, 427, G_PAN, -42, FINE, -4, ATTEN, -70, W(W_FANTASIA_62),
    Z, KR(75, 90), FC, 8502, MEPITCH, -712, MEFC, 562, MEDEC, -6253, MEREL, -5959, ATKV, -7390, RELV, 427, G_PAN, -35, FINE, -4, ATTEN, -62, W(W_FANTASIA_74),
    Z, KR(91, 108), FC, 8965, MEPITCH, -702, MEFC, 562, MEDEC, -6253, MEREL, -5906, ATKV, -7390, RELV, 427, G_PAN, -50, FINE, -4, ATTEN, -18, W(W_FANTASIA_93),
    END};
/* Spacevox: fitted to TimGM6mb program 91 "Space Voice" by timfit.py */
static const short inst_fit_spacevox[] = {
    Z, LOOP, FC, 8866, MEFC, 2250, G_MODENV_HOLD, -3429, MEDEC, 1942, MESUS, 748, MEREL, 4556, ATKV, -6386, DECV, 5781, SUSV, 23, RELV, 2056, ATTEN, 80,
    Z, KR(0, 102), RESO, 48, MEFC, 2362, MEDEC, 2316, ATKV, -6318, DECV, 3747, SUSV, 265, G_MODLFO_VOL, 7, G_MODLFO_DELAY, -7973, G_MODLFO_FREQ, 1514, W(W_FANTASIA_0B),
    Z, KR(0, 93), FC, 9058, MESUS, 769, G_HOLDV, -1962, ATTEN, -22, W(W_SPACEVOX_0),
    Z, KR(94, 108), FC, 8762, MESUS, 695, G_HOLDV, -1962, ATTEN, -2, W(W_SPACEVOX_94),
    END};
/* Bowglass: fitted to TimGM6mb program 92 "Bowed Glass" by timfit.py */
static const short inst_fit_bowglass[] = {
    Z, LOOP, FC, 4369, MEFC, 2475, MEATK, -8857, MEDEC, 2615, MESUS, 1000, MEREL, 4556, ATKV, -3343, DECV, 5781, SUSV, 23, RELV, 1579, ATTEN, -92,
    Z, KR(0, 103), FC, 5843, MEFC, 3150, MEATK, -5053, MEDEC, 2316, MESUS, 13, MEREL, 3747, ATKV, -5221, DECV, 2615, SUSV, 370, RELV, 1831, ATTEN, 43, W(W_FANTASIA_0B),
    Z, KR(0, 61), RESO, 58, G_MODENV_HOLD, -642, G_HOLDV, -1179, ATTEN, -70, W(W_FANTASIA_0),
    Z, KR(62, 73), FC, 4419, RESO, 58, G_MODENV_HOLD, -642, G_HOLDV, -1179, ATTEN, -77, W(W_FANTASIA_62),
    Z, KR(74, 92), RESO, 58, MEFC, 3037, G_MODENV_HOLD, -642, G_HOLDV, -1179, W(W_FANTASIA_74),
    Z, KR(93, 108), RESO, 58, MEFC, 3487, G_HOLDV, -1179, W(W_FANTASIA_93),
    END};
/* Metalpad: fitted to TimGM6mb program 93 "Metal Pad" by timfit.py */
static const short inst_fit_metalpad[] = {
    Z, LOOP, FC, 6254, MEFC, 5175, MEATK, -7271, MEDEC, 1942, MESUS, 569, MEREL, 2316, ATKV, -1322, G_HOLDV, -2544, DECV, 5169, SUSV, 1000, RELV, 1634, ATTEN, 112,
    Z, KR(0, 61), RESO, 27, FINE, 4, ATTEN, 122, W(W_METALPAD_0),
    Z, KR(62, 66), FC, 6136, RESO, 24, MESUS, 506, DECV, 4556, FINE, 3, ATTEN, -66, W(W_METALPAD_62),
    Z, KR(67, 87), RESO, 27, MEATK, -7518, MESUS, 401, DECV, 4556, FINE, 3, ATTEN, 8, W(W_METALPAD_67),
    Z, KR(88, 108), RESO, 27, MESUS, 307, ATKV, -1453, DECV, 4103, FINE, 4, ATTEN, 62, W(W_METALPAD_88),
    Z, KR(0, 61), MEFC, 2700, MEATK, -2306, G_MODENV_HOLD, -1527, MEDEC, 2316, MESUS, 1000, MEREL, 2460, ATKV, -1253, G_HOLDV, -1527, RELV, 2179, ATTEN, 100, W(W_FANTASIA_0),
    Z, KR(62, 73), MEFC, 2700, MEATK, -2830, G_MODENV_HOLD, -1527, MEDEC, 2316, MESUS, 842, MEREL, 2460, RELV, 2179, W(W_FANTASIA_62),
    Z, KR(74, 92), MEFC, 2700, MEATK, -2306, G_MODENV_HOLD, -1527, MEDEC, 2316, MESUS, 727, MEREL, 1942, RELV, 2179, W(W_FANTASIA_74),
    Z, KR(93, 108), MEFC, 2700, MEATK, -2306, G_MODENV_HOLD, -1962, MEDEC, 2179, MESUS, 611, RELV, 2179, ATTEN, 105, W(W_FANTASIA_93),
    END};
/* Halopad: fitted to TimGM6mb program 94 "Halo Pad" by timfit.py */
static const short inst_fit_halopad[] = {
    Z, LOOP, FC, 6786, MEFC, 3487, MEDEC, 1293, MESUS, 706, MEREL, 5781, ATKV, -6955, G_HOLDV, -1962, DECV, 5169, SUSV, 13, RELV, 770, ATTEN, -10,
    Z, KR(0, 69), FC, 7375, RESO, 117, MEFC, 4612, MEATK, -8359, MEDEC, 1147, MEREL, 4556, ATKV, -6071, G_HOLDV, 2970, DECV, 4556, SUSV, 107, RELV, 631, W(W_HALOPAD_0),
    Z, KR(70, 97), FC, 7375, RESO, 117, MEFC, 4612, MEATK, -8359, MEDEC, 1147, MESUS, 601, MEREL, 4556, ATKV, -6071, G_HOLDV, 2970, DECV, 4556, SUSV, 107, RELV, 631, W(W_HALOPAD_70),
    Z, KR(0, 61), MESUS, 391, ATTEN, -3, W(W_FANTASIA_0),
    Z, KR(62, 73), MESUS, 328, ATTEN, -3, W(W_FANTASIA_62),
    Z, KR(74, 92), MEFC, 3375, MESUS, 170, G_PAN, 4, W(W_FANTASIA_74),
    Z, KR(93, 108), MESUS, 76, G_PAN, 4, W(W_FANTASIA_93),
    END};
/* Sweeppad: fitted to TimGM6mb program 95 "Sweep Pad" by timfit.py */
static const short inst_fit_sweeppad[] = {
    Z, LOOP, FC, 7125, RESO, 19, MEFC, 4275, G_MODENV_DELAY, -2621, MEATK, 4506, MEDEC, 5169, MEREL, 1074, ATKV, -3162, DECV, 5398, SUSV, 66, RELV, 1074, G_PAN, -74, ATTEN, -98,
    Z, KR(0, 61), FC, 6528, G_MODENV_DELAY, -2507, MESUS, 548, ATKV, 0, G_PAN, 67, ATTEN, 38, W(W_FANTASIA_0),
    Z, KR(62, 73), FC, 6828, MEATK, 4400, MESUS, 464, ATKV, 0, G_PAN, 67, W(W_FANTASIA_62),
    Z, KR(74, 92), MEATK, 4331, MESUS, 349, ATKV, 0, G_PAN, 67, ATTEN, -253, W(W_FANTASIA_74),
    Z, KR(93, 108), MEATK, 4243, MESUS, 233, ATKV, -198, G_PAN, 75, ATTEN, -438, W(W_FANTASIA_93),
    Z, KR(0, 61), FC, 6528, RESO, 13, MEFC, 1912, G_MODENV_DELAY, -859, MEATK, 4228, G_MODENV_HOLD, -426, MEDEC, 5781, G_HOLDV, -1527, DECV, 5502, RELV, 1147, FINE, -4, ATTEN, 14, W(W_FANTASIA_0),
    Z, KR(62, 73), FC, 6799, RESO, 13, MEFC, 1912, G_MODENV_DELAY, -1125, MEATK, 3874, G_MODENV_HOLD, -426, MEDEC, 5781, G_HOLDV, -1527, DECV, 5502, RELV, 1147, FINE, -4, W(W_FANTASIA_62),
    Z, KR(74, 92), RESO, 13, MEFC, 1912, G_MODENV_DELAY, -1159, MEATK, 3733, G_MODENV_HOLD, -426, MEDEC, 5781, G_HOLDV, -1527, DECV, 5502, RELV, 1147, FINE, -4, ATTEN, -253, W(W_FANTASIA_74),
    Z, KR(93, 108), RESO, 13, MEFC, 1912, G_MODENV_DELAY, -1359, MEATK, 3723, G_MODENV_HOLD, -642, MEDEC, 5781, G_HOLDV, -1527, DECV, 5502, RELV, 1147, FINE, -4, ATTEN, -438, W(W_FANTASIA_93),
    END};
/* Bright: fitted to TimGM6mb program 100 "Brightness" by timfit.py */
static const short inst_fit_bright[] = {
    Z, LOOP, FC, 4369, MEFC, 562, MEREL, 5169, DECV, 3747, SUSV, 1000, RELV, 2460, ATTEN, 117,
    Z, KR(0, 94), FC, 11564, RESO, 13, MEDEC, -2143, MESUS, 1000, MEREL, 101, RELV, 2316, G_PAN, -42, ATTEN, 190, W(W_SPACEVOX_0),
    Z, KR(0, 94), FC, 11564, RESO, 13, MEDEC, -2143, MESUS, 1000, MEREL, 101, RELV, 2184, DECV, 3458, SUSV, 1440, ATTEN, 190, W(W_BRIGHT_0X),
    Z, KR(95, 108), FC, 11564, RESO, 13, MEDEC, -2143, MESUS, 1000, MEREL, 101, RELV, 2316, G_PAN, -42, ATTEN, 190, W(W_SPACEVOX_94),
    Z, KR(95, 108), FC, 11564, RESO, 13, MEDEC, -2143, MESUS, 1000, MEREL, 101, RELV, 1642, DECV, 2472, SUSV, 1440, ATTEN, 190, W(W_BRIGHT_95X),
    Z, KR(0, 49), MEFC, 6525, ATKV, -6608, G_HOLDV, -3429, G_PAN, 51, W(W_FANTASIA_0),
    Z, KR(0, 49), MEFC, 6525, ATKV, -6608, RELV, 2317, DECV, 3458, SUSV, 1440, W(W_BRIGHT_0XB),
    Z, KR(50, 61), MEFC, 6525, ATKV, -6608, G_HOLDV, -3429, G_PAN, 51, W(W_FANTASIA_62),
    Z, KR(50, 61), MEFC, 6525, ATKV, -6608, RELV, 1525, DECV, 2157, SUSV, 1440, W(W_BRIGHT_50X),
    Z, KR(62, 80), MEFC, 6637, ATKV, -6773, G_HOLDV, -3429, G_PAN, 51, W(W_FANTASIA_74),
    Z, KR(62, 80), MEFC, 6637, ATKV, -6773, RELV, 2099, DECV, 3060, SUSV, 1440, W(W_BRIGHT_62X),
    Z, KR(81, 108), MEFC, 6637, ATKV, -6955, G_PAN, 51, W(W_FANTASIA_93),
    Z, KR(81, 108), MEFC, 6637, ATKV, -6955, RELV, 2317, DECV, 3458, SUSV, 1440, W(W_BRIGHT_81X),
    END};
#endif
#if MM_FIT_PERC
/* Tinkle: fitted to TimGM6mb program 112 "Tinker Bell" by timfit.py */
static const short inst_fit_tinkle[] = {
    Z, LOOP, FC, 11208, MEFC, 787, MEDEC, 2460, MESUS, 1000, MEREL, 2179, DECV, 2316, SUSV, 1000, RELV, 1732, ATTEN, 82,
    Z, KR(0, 108), W(W_TINKLE_0),
    Z, KR(0, 108), COARSE, 17, FINE, 10, W(W_TINKLE_0P0),
    Z, KR(0, 108), COARSE, 23, FINE, -40, W(W_TINKLE_0P1),
    Z, KR(0, 108), RELV, 1637, DECV, 2184, SUSV, 1440, W(W_TINKLE_0X),
    Z, KR(0, 108), RELV, 1397, DECV, 1863, SUSV, 1440, W(W_TINKLE_0Y),
    Z, KR(0, 108), RELV, 1637, COARSE, 17, FINE, 12, DECV, 2184, SUSV, 1440, W(W_TINKLE_0S0),
    END};
/* Agogo: fitted to TimGM6mb program 113 "Agogo" by timfit.py */
static const short inst_fit_agogo[] = {
    Z, LOOP, FC, 8024, MEFC, 3600, MEREL, 6043, DECV, 1074, SUSV, 1000, RELV, 532, FINE, 11, ATTEN, -45,
    Z, KR(0, 89), W(W_AGOGO_0),
    Z, KR(0, 89), COARSE, 26, FINE, 15, W(W_AGOGO_0P0),
    Z, KR(0, 89), COARSE, 37, FINE, -36, W(W_AGOGO_0P1),
    Z, KR(0, 89), RELV, 67, DECV, 465, SUSV, 1440, W(W_AGOGO_0X),
    Z, KR(0, 89), RELV, -17, DECV, 360, SUSV, 1440, W(W_AGOGO_0Y),
    Z, KR(0, 89), RELV, 282, COARSE, 26, FINE, 5, DECV, 740, SUSV, 1440, W(W_AGOGO_0S0),
    END};
/* Steeldrum: fitted to TimGM6mb program 114 "Steel Drum" by timfit.py */
static const short inst_fit_steeldrum[] = {
    Z, LOOP, FC, 8024, MEFC, 3487, G_MODENV_HOLD, -3429, MEDEC, 949, MESUS, 1000, MEREL, 949, DECV, -36, SUSV, 1440, RELV, -36, ATTEN, 58,
    Z, KR(0, 90), G_HOLDV, -3429, DECV, 1544, SUSV, 1000, RELV, 1544, FINE, 16, W(W_STEELDRUM_0),
    Z, KR(0, 90), G_HOLDV, -3429, DECV, 1544, SUSV, 1000, RELV, 1544, COARSE, 17, FINE, -13, W(W_STEELDRUM_0P0),
    Z, KR(0, 90), RELV, 1092, FINE, 16, DECV, 1092, W(W_STEELDRUM_0X),
    Z, KR(0, 90), RELV, 752, FINE, 16, DECV, 752, W(W_STEELDRUM_0Y),
    Z, KR(0, 90), RELV, 1394, COARSE, 0, FINE, -32, DECV, 1394, W(W_STEELDRUM_0S0),
    Z, KR(0, 90), RELV, 925, COARSE, 36, FINE, -4, DECV, 925, W(W_STEELDRUM_0S1),
    Z, KR(0, 90), RELV, 936, COARSE, 24, FINE, -4, DECV, 936, W(W_STEELDRUM_0S2),
    Z, KR(0, 90), RELV, 1331, COARSE, 2, FINE, 4, DECV, 1331, W(W_STEELDRUM_0S3),
    Z, KR(0, 90), RELV, 757, COARSE, 29, FINE, 20, DECV, 757, W(W_STEELDRUM_0S4),
    Z, KR(91, 108), MEATK, -8857, MEDEC, 181, MEREL, 181, G_HOLDV, -3429, DECV, 748, SUSV, 1000, RELV, 748, ATTEN, 120, W(W_STEELDRUM_91),
    Z, KR(91, 108), MEATK, -8857, MEDEC, 181, MEREL, 181, G_HOLDV, -3429, DECV, 748, SUSV, 1000, RELV, 748, ATTEN, 120, COARSE, 17, FINE, -23, W(W_STEELDRUM_91P0),
    Z, KR(91, 108), MEATK, -8857, MEDEC, 181, MEREL, 181, G_HOLDV, -3429, DECV, 748, SUSV, 1000, RELV, 748, ATTEN, 120, COARSE, 2, FINE, 26, W(W_STEELDRUM_91P1),
    Z, KR(91, 108), MEATK, -8857, MEDEC, 181, MEREL, 181, RELV, -1186, DECV, -1186, ATTEN, 120, W(W_STEELDRUM_91X),
    Z, KR(91, 108), MEATK, -8857, MEDEC, 181, MEREL, 181, RELV, -2445, DECV, -2445, ATTEN, 120, W(W_STEELDRUM_91Y),
    Z, KR(91, 108), MEATK, -8857, MEDEC, 181, MEREL, 181, COARSE, -1, FINE, 48, ATTEN, 120, W(W_STEELDRUM_91S0),
    Z, KR(91, 108), MEATK, -8857, MEDEC, 181, MEREL, 181, COARSE, 24, FINE, -24, ATTEN, 120, W(W_STEELDRUM_91S1),
    Z, KR(91, 108), MEATK, -8857, MEDEC, 181, MEREL, 181, COARSE, 2, FINE, -18, ATTEN, 120, W(W_STEELDRUM_91S2),
    Z, KR(91, 99), MEATK, -8857, MEDEC, 181, MEREL, 181, COARSE, 36, FINE, -24, ATTEN, 120, W(W_STEELDRUM_91S3),
    END};
/* Meltom: fitted to TimGM6mb program 117 "Melodic Tom" by timfit.py */
static const short inst_fit_meltom[] = {
    Z, LOOP, FC, 8024, DECV, 4151, SUSV, 1440, RELV, 2992, ATTEN, 37,
    Z, KR(0, 48), MEFC, 4950, G_MODENV_HOLD, -1962, MEDEC, -89, MESUS, 1000, MEREL, -432, G_HOLDV, -3027, SUSV, 1000, G_SCALE, 50, COARSE, -8, FINE, -32, W(W_MELTOM_0),
    Z, KR(0, 48), MEFC, 4950, G_MODENV_HOLD, -1962, MEDEC, -89, MESUS, 1000, MEREL, -432, G_HOLDV, -3027, SUSV, 1000, G_SCALE, 50, COARSE, -4, FINE, -46, W(W_MELTOM_0P0),
    Z, KR(0, 48), MEFC, 4950, G_MODENV_HOLD, -1962, MEDEC, -89, MESUS, 1000, MEREL, -432, G_HOLDV, -3027, SUSV, 1000, G_SCALE, 50, COARSE, -1, FINE, -30, W(W_MELTOM_0P1),
    Z, KR(0, 48), FC, 11154, RESO, 0, ATKV, -12000, G_HOLDV, -12000, DECV, -1591, RELV, -1591, ATTEN, -90, W(W_HISS),
    Z, KR(0, 48), MEFC, 4950, G_MODENV_HOLD, -1962, MEDEC, -89, MESUS, 1000, MEREL, -432, RELV, 1065, G_SCALE, 50, COARSE, -8, FINE, -32, DECV, 1367, W(W_MELTOM_0X),
    Z, KR(0, 48), MEFC, 4950, G_MODENV_HOLD, -1962, MEDEC, -89, MESUS, 1000, MEREL, -432, RELV, 248, COARSE, -4, FINE, -46, DECV, 430, G_SCALE, 50, W(W_MELTOM_0S0),
    Z, KR(0, 48), MEFC, 4950, G_MODENV_HOLD, -1962, MEDEC, -89, MESUS, 1000, MEREL, -432, RELV, 2800, COARSE, -1, FINE, -30, DECV, 3794, G_SCALE, 50, W(W_MELTOM_0S1),
    Z, KR(0, 48), MEFC, 4950, G_MODENV_HOLD, -1962, MEDEC, -89, MESUS, 1000, MEREL, -432, RELV, 698, COARSE, 0, FINE, 18, DECV, 938, G_SCALE, 50, W(W_MELTOM_0S2),
    Z, KR(49, 74), MEFC, 5175, G_MODENV_HOLD, -1962, MEDEC, -856, MESUS, 1000, MEREL, -1253, G_HOLDV, -3027, DECV, 2716, SUSV, 1000, RELV, 2035, G_SCALE, 50, COARSE, -8, FINE, -32, W(W_MELTOM_0),
    Z, KR(49, 74), MEFC, 5175, G_MODENV_HOLD, -1962, MEDEC, -856, MESUS, 1000, MEREL, -1253, G_HOLDV, -3027, DECV, 2716, SUSV, 1000, RELV, 2035, G_SCALE, 50, COARSE, -4, FINE, -46, W(W_MELTOM_0P0),
    Z, KR(49, 74), MEFC, 5175, G_MODENV_HOLD, -1962, MEDEC, -856, MESUS, 1000, MEREL, -1253, G_HOLDV, -3027, DECV, 2716, SUSV, 1000, RELV, 2035, G_SCALE, 50, COARSE, -1, FINE, -30, W(W_MELTOM_0P1),
    Z, KR(49, 74), FC, 12129, RESO, 0, ATKV, -12000, G_HOLDV, -12000, DECV, -1777, RELV, -1777, ATTEN, -29, W(W_HISS),
    Z, KR(49, 74), MEFC, 5175, G_MODENV_HOLD, -1962, MEDEC, -856, MESUS, 1000, MEREL, -1253, RELV, 95, G_SCALE, 50, COARSE, -8, FINE, -32, DECV, 289, W(W_MELTOM_0X),
    Z, KR(49, 74), MEFC, 5175, G_MODENV_HOLD, -1962, MEDEC, -856, MESUS, 1000, MEREL, -1253, RELV, -723, COARSE, -4, FINE, -46, DECV, -605, G_SCALE, 50, W(W_MELTOM_0S0),
    Z, KR(49, 74), MEFC, 5175, G_MODENV_HOLD, -1962, MEDEC, -856, MESUS, 1000, MEREL, -1253, RELV, 1922, COARSE, -1, FINE, -30, DECV, 2551, G_SCALE, 50, W(W_MELTOM_0S1),
    Z, KR(49, 74), MEFC, 5175, G_MODENV_HOLD, -1962, MEDEC, -856, MESUS, 1000, MEREL, -1253, RELV, -273, COARSE, 0, FINE, 18, DECV, -118, G_SCALE, 50, W(W_MELTOM_0S2),
    Z, KR(75, 108), MEFC, 5737, G_MODENV_HOLD, -2544, MEDEC, -2449, MESUS, 1000, MEREL, -2769, G_HOLDV, -3027, DECV, 1226, SUSV, 1000, RELV, 631, G_SCALE, 50, COARSE, -8, FINE, -32, W(W_MELTOM_0),
    Z, KR(75, 108), MEFC, 5737, G_MODENV_HOLD, -2544, MEDEC, -2449, MESUS, 1000, MEREL, -2769, G_HOLDV, -3027, DECV, 1226, SUSV, 1000, RELV, 631, G_SCALE, 50, COARSE, -4, FINE, -46, W(W_MELTOM_0P0),
    Z, KR(75, 108), MEFC, 5737, G_MODENV_HOLD, -2544, MEDEC, -2449, MESUS, 1000, MEREL, -2769, G_HOLDV, -3027, DECV, 1226, SUSV, 1000, RELV, 631, G_SCALE, 50, COARSE, -1, FINE, -30, W(W_MELTOM_0P1),
    Z, KR(75, 108), FC, 13329, RESO, 0, ATKV, -12000, G_HOLDV, -12000, DECV, -2977, RELV, -2977, ATTEN, 47, W(W_HISS),
    Z, KR(75, 108), MEFC, 5737, G_MODENV_HOLD, -2544, MEDEC, -2449, MESUS, 1000, MEREL, -2769, RELV, -1174, G_SCALE, 50, COARSE, -8, FINE, -32, DECV, -987, W(W_MELTOM_0X),
    Z, KR(75, 108), MEFC, 5737, G_MODENV_HOLD, -2544, MEDEC, -2449, MESUS, 1000, MEREL, -2769, RELV, -1967, COARSE, -4, FINE, -46, DECV, -1851, G_SCALE, 50, W(W_MELTOM_0S0),
    Z, KR(75, 108), MEFC, 5737, G_MODENV_HOLD, -2544, MEDEC, -2449, MESUS, 1000, MEREL, -2769, RELV, 580, COARSE, -1, FINE, -30, DECV, 1154, G_SCALE, 50, W(W_MELTOM_0S1),
    Z, KR(75, 108), MEFC, 5737, G_MODENV_HOLD, -2544, MEDEC, -2449, MESUS, 1000, MEREL, -2769, RELV, -1529, COARSE, 0, FINE, 18, DECV, -1378, G_SCALE, 50, W(W_MELTOM_0S2),
    END};
/* Woodblk: fitted to TimGM6mb program 115 "Wood Block" by timfit.py */
static const short inst_fit_woodblk[] = {
    Z, LOOP, FC, 8024, RELV, -1253, ATTEN, -90, DECV, -2218, SUSV, 1440,
    Z, KR(0, 108), MEFC, 3600, MEREL, 6043, G_SCALE, 50, COARSE, 16, W(W_WOODBLK_0),
    Z, KR(0, 108), MEFC, 3600, MEREL, 6043, G_SCALE, 50, COARSE, 15, FINE, 43, W(W_WOODBLK_0P0),
    Z, KR(0, 108), MEFC, 3600, MEREL, 6043, G_SCALE, 50, COARSE, 14, FINE, 43, W(W_WOODBLK_0P1),
    Z, KR(0, 108), MEFC, 3600, MEREL, 6043, G_SCALE, 50, COARSE, 14, FINE, 22, W(W_WOODBLK_0P2),
    Z, KR(0, 108), FC, 11429, RESO, 0, ATKV, -12000, G_HOLDV, -12000, DECV, -2796, RELV, -2796, ATTEN, -105, W(W_HISS),
    Z, KR(0, 108), MEFC, 3600, MEREL, 6043, RELV, -1365, G_SCALE, 50, COARSE, 16, W(W_WOODBLK_0X),
    END};
/* Taiko: fitted to TimGM6mb program 116 "Taiko Drum" by timfit.py */
static const short inst_fit_taiko[] = {
    Z, LOOP, FC, 8320, DECV, -161, SUSV, 1440, RELV, -161, ATTEN, 90,
    Z, KR(0, 60), MEFC, 3712, G_MODENV_HOLD, -3429, MEDEC, 1942, MESUS, 1000, MEREL, 2460, G_HOLDV, -3429, DECV, 2858, SUSV, 1000, RELV, 3386, G_SCALE, 50, COARSE, -20, FINE, 15, W(W_TAIKO_0),
    Z, KR(0, 60), FC, 8488, RESO, 0, ATKV, -12000, G_HOLDV, -12000, ATTEN, -150, W(W_HISS),
    Z, KR(0, 60), MEFC, 3712, G_MODENV_HOLD, -3429, MEDEC, 1942, MESUS, 1000, MEREL, 2460, RELV, 1317, G_SCALE, 50, COARSE, -20, FINE, 15, DECV, 1140, W(W_TAIKO_0X),
    Z, KR(0, 60), MEFC, 3712, G_MODENV_HOLD, -3429, MEDEC, 1942, MESUS, 1000, MEREL, 2460, RELV, 1553, COARSE, 1, FINE, 42, DECV, 1351, G_SCALE, 50, W(W_TAIKO_0S0),
    Z, KR(0, 60), MEFC, 3712, G_MODENV_HOLD, -3429, MEDEC, 1942, MESUS, 1000, MEREL, 2460, RELV, 819, COARSE, -3, FINE, 42, DECV, 684, G_SCALE, 50, W(W_TAIKO_0S1),
    Z, KR(0, 60), MEFC, 3712, G_MODENV_HOLD, -3429, MEDEC, 1942, MESUS, 1000, MEREL, 2460, RELV, 1024, COARSE, -4, FINE, 0, DECV, 873, G_SCALE, 50, W(W_TAIKO_0S2),
    Z, KR(0, 60), MEFC, 3712, G_MODENV_HOLD, -3429, MEDEC, 1942, MESUS, 1000, MEREL, 2460, RELV, 1952, COARSE, 11, FINE, -49, DECV, 1701, G_SCALE, 50, W(W_TAIKO_0S3),
    Z, KR(61, 108), MEFC, 3712, MEDEC, 1008, MESUS, 1000, MEREL, 1293, G_HOLDV, -3429, DECV, 1551, SUSV, 1000, RELV, 1776, G_SCALE, 50, COARSE, -20, FINE, 15, W(W_TAIKO_0),
    Z, KR(61, 108), FC, 10013, RESO, 0, ATKV, -12000, G_HOLDV, -12000, ATTEN, -54, W(W_HISS),
    Z, KR(61, 108), MEFC, 3712, MEDEC, 1008, MESUS, 1000, MEREL, 1293, RELV, -233, G_SCALE, 50, COARSE, -20, FINE, 15, DECV, -307, W(W_TAIKO_0X),
    Z, KR(61, 108), MEFC, 3712, MEDEC, 1008, MESUS, 1000, MEREL, 1293, RELV, -2, COARSE, 1, FINE, 42, DECV, -86, G_SCALE, 50, W(W_TAIKO_0S0),
    Z, KR(61, 108), MEFC, 3712, MEDEC, 1008, MESUS, 1000, MEREL, 1293, RELV, -726, COARSE, -3, FINE, 42, DECV, -782, G_SCALE, 50, W(W_TAIKO_0S1),
    Z, KR(61, 108), MEFC, 3712, MEDEC, 1008, MESUS, 1000, MEREL, 1293, RELV, -522, COARSE, -4, FINE, 0, DECV, -585, G_SCALE, 50, W(W_TAIKO_0S2),
    Z, KR(61, 108), MEFC, 3712, MEDEC, 1008, MESUS, 1000, MEREL, 1293, RELV, 390, COARSE, 11, FINE, -49, DECV, 285, G_SCALE, 50, W(W_TAIKO_0S3),
    END};
/* Syndrum: fitted to TimGM6mb program 118 "Synth Drum" by timfit.py */
static const short inst_fit_syndrum[] = {
    Z, LOOP, DECV, -2423, SUSV, 1440, RELV, -2423, ATTEN, 35,
    Z, KR(0, 89), MEPITCH, 1191, MEATK, -8857, MEDEC, -2379, MESUS, 1000, MEREL, -2222, G_HOLDV, -3429, DECV, -566, SUSV, 1000, RELV, -566, G_SCALE, 50, COARSE, -7, FINE, 48, W(W_SYNDRUM_0),
    Z, KR(0, 89), FC, 11647, RESO, 0, ATKV, -12000, G_HOLDV, -12000, ATTEN, -47, W(W_HISS),
    Z, KR(0, 89), MEATK, -8857, MEDEC, -2379, MESUS, 1000, MEREL, -2222, RELV, -1105, G_SCALE, 50, COARSE, -7, FINE, 48, DECV, -1105, W(W_SYNDRUM_0X),
    Z, KR(90, 108), MEPITCH, 1191, MEDEC, -2522, MESUS, 1000, MEREL, -2522, G_HOLDV, -3429, DECV, -1322, SUSV, 1000, RELV, -1322, G_SCALE, 50, COARSE, -7, FINE, 48, ATTEN, 42, W(W_SYNDRUM_0),
    Z, KR(90, 108), FC, 13172, RESO, 0, ATKV, -12000, G_HOLDV, -12000, ATTEN, 55, W(W_HISS),
    Z, KR(90, 108), MEDEC, -2522, MESUS, 1000, MEREL, -2522, RELV, -2102, G_SCALE, 50, COARSE, -7, FINE, 48, DECV, -2102, ATTEN, 42, W(W_SYNDRUM_0X),
    END};
#endif
#if MM_FIT_SFX
/* Breathnz: fitted to TimGM6mb program 121 "Breath Noise" by timfit.py */
static const short inst_fit_breathnz[] = {
    Z, LOOP, FC, 13499, RESO, 81, MEFC, 4500, MEREL, 101, RELV, 101, ATTEN, 262, DECV, -1906, SUSV, 1440,
    Z, KR(0, 108), ATKV, -5293, COARSE, 1, W(W_BREATHNZ_0),
    Z, KR(0, 108), ATKV, -5293, COARSE, 0, FINE, -1, W(W_BREATHNZ_0P0),
    Z, KR(0, 108), ATKV, -5293, COARSE, 0, FINE, 33, W(W_BREATHNZ_0P1),
    Z, KR(0, 108), ATKV, -5293, COARSE, 2, FINE, -5, W(W_BREATHNZ_0P2),
    Z, KR(0, 108), ATKV, -5293, COARSE, 1, DECV, -11959, W(W_BREATHNZ_0X),
    Z, KR(0, 96), ATKV, -5293, RELV, -2044, COARSE, 38, FINE, 0, DECV, -11963, W(W_BREATHNZ_0S0),
    Z, KR(0, 108), ATKV, -5293, RELV, -1284, COARSE, 14, FINE, -19, DECV, -11961, W(W_BREATHNZ_0S1),
    Z, KR(0, 108), ATKV, -5293, RELV, -1284, COARSE, 6, FINE, -1, DECV, -11961, W(W_BREATHNZ_0S2),
    Z, KR(0, 108), ATKV, -5293, RELV, -1284, COARSE, 18, FINE, 4, DECV, -11961, W(W_BREATHNZ_0S3),
    Z, KR(0, 108), ATKV, -5293, RELV, -726, COARSE, 8, FINE, 45, DECV, -11960, W(W_BREATHNZ_0S4),
    Z, KR(0, 108), ATKV, -5293, COARSE, 12, FINE, 31, DECV, -11959, W(W_BREATHNZ_0S5),
    Z, KR(0, 71), RESO, 123, MEFC, 787, MEDEC, -1630, DECV, 1579, SUSV, 977, RELV, -2590, G_MODLFO_VOL, 13, G_MODLFO_DELAY, -6386, G_MODLFO_FREQ, -807, ATTEN, 345, W(W_BREATHNZ_0B),
    Z, KR(0, 71), RESO, 123, MEFC, 787, MEDEC, -1630, G_MODLFO_VOL, 13, G_MODLFO_DELAY, -6386, G_MODLFO_FREQ, -807, RELV, -2611, COARSE, 20, FINE, -33, DECV, 1354, ATTEN, 345, W(W_BREATHNZ_0S0B),
    Z, KR(72, 99), RESO, 123, MEFC, 787, MEDEC, -1657, MEREL, 68, DECV, 1558, SUSV, 977, RELV, -2559, G_MODLFO_VOL, 13, G_MODLFO_DELAY, -6386, G_MODLFO_FREQ, -807, ATTEN, 337, W(W_BREATHNZ_72),
    Z, KR(72, 99), RESO, 123, MEFC, 787, MEDEC, -1657, MEREL, 68, G_MODLFO_VOL, 13, G_MODLFO_DELAY, -6386, G_MODLFO_FREQ, -807, RELV, -2567, COARSE, 18, FINE, 40, DECV, 1471, ATTEN, 337, W(W_BREATHNZ_72S0),
    Z, KR(100, 108), RESO, 120, MEFC, 787, MEDEC, -1657, MEREL, 68, DECV, 1558, SUSV, 977, RELV, -2559, G_MODLFO_VOL, 13, G_MODLFO_DELAY, -6386, G_MODLFO_FREQ, -807, FINE, 15, ATTEN, 315, W(W_BREATHNZ_100),
    END};
/* Seashore: hand-written (fitbank.json) */
static const short inst_fit_seashore[] = {
    Z, LOOP,
    Z, KR(0, 47), FC, 7275, ATKV, 1975, G_HOLDV, 366, DECV, 6537, SUSV, 130, RELV, 3916, G_MODLFO_FREQ, -6866, G_MODLFO_VOL, 30, G_MODLFO_DELAY, -12000, ATTEN, -630, W(W_HISS),
    Z, KR(48, 59), FC, 8475, ATKV, 775, G_HOLDV, -834, DECV, 5337, SUSV, 130, RELV, 3916, G_MODLFO_FREQ, -5666, G_MODLFO_VOL, 30, G_MODLFO_DELAY, -12000, ATTEN, -515, W(W_HISS),
    Z, KR(60, 71), FC, 9675, ATKV, -425, G_HOLDV, -2034, DECV, 4137, SUSV, 130, RELV, 3916, G_MODLFO_FREQ, -4466, G_MODLFO_VOL, 30, G_MODLFO_DELAY, -12000, ATTEN, -453, W(W_HISS),
    Z, KR(72, 127), FC, 11025, ATKV, -1775, G_HOLDV, -3384, DECV, 2787, SUSV, 130, RELV, 3916, G_MODLFO_FREQ, -3116, G_MODLFO_VOL, 30, G_MODLFO_DELAY, -12000, ATTEN, -392, W(W_HISS),
    END};
/* Heli: hand-written (fitbank.json) */
static const short inst_fit_heli[] = {
    Z, LOOP,
    Z, KR(0, 127), FC, 7946, RESO, 90, ATKV, 2629, RELV, 770, MEFC, 500, MEATK, 4345, G_MODLFO_FREQ, -4, G_MODLFO_VOL, 110, G_MODLFO_DELAY, -12000, ATTEN, -380, W(W_HISS),
    END};
/* Applause: hand-written (fitbank.json) */
static const short inst_fit_applause[] = {
    Z, LOOP,
    Z, KR(0, 127), FC, 10227, RESO, 90, ATKV, -406, RELV, 1074, ATTEN, 175, W(W_HISS),
    Z, KR(0, 127), FC, 10436, RESO, 90, ATKV, -406, RELV, 1074, G_MODLFO_FREQ, -154, G_MODLFO_VOL, 600, G_MODLFO_DELAY, -12000, ATTEN, 1275, W(W_HISS),
    Z, KR(0, 127), FC, 10436, RESO, 90, ATKV, -406, RELV, 1074, G_MODLFO_FREQ, 366, G_MODLFO_VOL, 600, G_MODLFO_DELAY, -12000, ATTEN, 1275, W(W_HISS),
    Z, KR(0, 127), FC, 10436, RESO, 90, ATKV, -406, RELV, 1074, G_MODLFO_FREQ, 848, G_MODLFO_VOL, 600, G_MODLFO_DELAY, -12000, ATTEN, 1275, W(W_HISS),
    Z, KR(0, 127), FC, 10436, RESO, 90, ATKV, -406, RELV, 1074, G_MODLFO_FREQ, 1407, G_MODLFO_VOL, 600, G_MODLFO_DELAY, -12000, ATTEN, 1275, W(W_HISS),
    END};
/* Gunshot: hand-written (fitbank.json) */
static const short inst_fit_gunshot[] = {
    Z, LOOP,
    Z, KR(0, 47), FC, 5573, ATKV, -8089, DECV, 4955, SUSV, 1440, RELV, 0, ATTEN, -743, W(W_HISS),
    Z, KR(48, 71), FC, 6653, ATKV, -9169, DECV, 3875, SUSV, 1440, RELV, 0, ATTEN, -610, W(W_HISS),
    Z, KR(72, 127), FC, 8123, ATKV, -10639, DECV, 2405, SUSV, 1440, RELV, 0, ATTEN, -535, W(W_HISS),
    END};
/* Fretnoise: hand-written (fitbank.json) */
static const short inst_fit_fretnoise[] = {
    Z, LOOP,
    Z, KR(0, 47), COARSE, 33, FINE, 39, G_SCALE, 50, ATKV, -7734, G_HOLDV, -2779, DECV, -1530, SUSV, 1440, RELV, -5186, MEPITCH, 1500, MEATK, -5186, MEDEC, -4870, MESUS, 1000, ATTEN, 275, W(W_FLUTE),
    Z, KR(0, 47), FC, 8398, RESO, 250, ATKV, -7734, G_HOLDV, -2779, DECV, -1530, SUSV, 1440, RELV, -5186, MEFC, 1500, MEATK, -5186, MEDEC, -4870, MESUS, 1000, ATTEN, 375, W(W_HISS),
    Z, KR(48, 71), COARSE, 33, FINE, 39, G_SCALE, 50, ATKV, -8634, G_HOLDV, -4261, DECV, -2430, SUSV, 1440, RELV, -5186, MEPITCH, 1500, MEATK, -5186, MEDEC, -4870, MESUS, 1000, ATTEN, 275, W(W_FLUTE),
    Z, KR(48, 71), FC, 9298, RESO, 250, ATKV, -8634, G_HOLDV, -4261, DECV, -2430, SUSV, 1440, RELV, -5186, MEFC, 1500, MEATK, -5186, MEDEC, -4870, MESUS, 1000, ATTEN, 375, W(W_HISS),
    Z, KR(72, 127), COARSE, 33, FINE, 39, G_SCALE, 50, ATKV, -9859, G_HOLDV, -4784, DECV, -3655, SUSV, 1440, RELV, -5186, MEPITCH, 1500, MEATK, -5186, MEDEC, -4870, MESUS, 1000, ATTEN, 275, W(W_FLUTE),
    Z, KR(72, 127), FC, 10523, RESO, 250, ATKV, -9859, G_HOLDV, -4784, DECV, -3655, SUSV, 1440, RELV, -5186, MEFC, 1500, MEATK, -5186, MEDEC, -4870, MESUS, 1000, ATTEN, 375, W(W_HISS),
    END};
/* Breathpf: hand-written (fitbank.json) */
static const short inst_fit_breathpf[] = {
    Z, LOOP,
    Z, KR(0, 127), FC, 11904, ATKV, -7373, G_HOLDV, -5471, DECV, -2369, SUSV, 1440, RELV, -5186, ATTEN, -100, W(W_HISS),
    END};
/* Phone: hand-written (fitbank.json) */
static const short inst_fit_phone[] = {
    Z, LOOP,
    Z, KR(21, 47), COARSE, 46, FINE, 10, ATKV, -12000, G_HOLDV, -758, DECV, 46, SUSV, 1440, RELV, -7973, ATTEN, 32, W(W_SINE),
    Z, KR(21, 47), COARSE, 28, FINE, 37, ATKV, -12000, G_HOLDV, -758, DECV, 46, SUSV, 1440, RELV, -7973, ATTEN, 57, W(W_SINE),
    Z, KR(21, 47), COARSE, 12, FINE, -41, ATKV, -12000, G_HOLDV, -758, DECV, 46, SUSV, 1440, RELV, -7973, ATTEN, 132, W(W_SINE),
    Z, KR(21, 47), COARSE, 39, FINE, -36, ATKV, -12000, G_HOLDV, -758, DECV, 46, SUSV, 1440, RELV, -7973, ATTEN, 157, W(W_SINE),
    Z, KR(21, 47), COARSE, 51, FINE, 38, ATKV, -12000, G_HOLDV, -758, DECV, 46, SUSV, 1440, RELV, -7973, ATTEN, 157, W(W_SINE),
    Z, KR(48, 59), COARSE, 46, FINE, 10, ATKV, -12000, G_HOLDV, -1958, DECV, -1154, SUSV, 1440, RELV, -7973, ATTEN, 32, W(W_SINE),
    Z, KR(48, 59), COARSE, 28, FINE, 37, ATKV, -12000, G_HOLDV, -1958, DECV, -1154, SUSV, 1440, RELV, -7973, ATTEN, 57, W(W_SINE),
    Z, KR(48, 59), COARSE, 12, FINE, -41, ATKV, -12000, G_HOLDV, -1958, DECV, -1154, SUSV, 1440, RELV, -7973, ATTEN, 132, W(W_SINE),
    Z, KR(48, 59), COARSE, 39, FINE, -36, ATKV, -12000, G_HOLDV, -1958, DECV, -1154, SUSV, 1440, RELV, -7973, ATTEN, 157, W(W_SINE),
    Z, KR(48, 59), COARSE, 51, FINE, 38, ATKV, -12000, G_HOLDV, -1958, DECV, -1154, SUSV, 1440, RELV, -7973, ATTEN, 157, W(W_SINE),
    Z, KR(60, 71), COARSE, 46, FINE, 10, ATKV, -12000, G_HOLDV, -3158, DECV, -2354, SUSV, 1440, RELV, -7973, ATTEN, 32, W(W_SINE),
    Z, KR(60, 71), COARSE, 28, FINE, 37, ATKV, -12000, G_HOLDV, -3158, DECV, -2354, SUSV, 1440, RELV, -7973, ATTEN, 57, W(W_SINE),
    Z, KR(60, 71), COARSE, 12, FINE, -41, ATKV, -12000, G_HOLDV, -3158, DECV, -2354, SUSV, 1440, RELV, -7973, ATTEN, 132, W(W_SINE),
    Z, KR(60, 71), COARSE, 39, FINE, -36, ATKV, -12000, G_HOLDV, -3158, DECV, -2354, SUSV, 1440, RELV, -7973, ATTEN, 157, W(W_SINE),
    Z, KR(60, 71), COARSE, 51, FINE, 38, ATKV, -12000, G_HOLDV, -3158, DECV, -2354, SUSV, 1440, RELV, -7973, ATTEN, 157, W(W_SINE),
    Z, KR(72, 83), COARSE, 46, FINE, 10, ATKV, -12000, G_HOLDV, -4358, DECV, -3554, SUSV, 1440, RELV, -7973, ATTEN, 32, W(W_SINE),
    Z, KR(72, 83), COARSE, 28, FINE, 37, ATKV, -12000, G_HOLDV, -4358, DECV, -3554, SUSV, 1440, RELV, -7973, ATTEN, 57, W(W_SINE),
    Z, KR(72, 83), COARSE, 12, FINE, -41, ATKV, -12000, G_HOLDV, -4358, DECV, -3554, SUSV, 1440, RELV, -7973, ATTEN, 132, W(W_SINE),
    Z, KR(72, 83), COARSE, 39, FINE, -36, ATKV, -12000, G_HOLDV, -4358, DECV, -3554, SUSV, 1440, RELV, -7973, ATTEN, 157, W(W_SINE),
    Z, KR(72, 83), COARSE, 51, FINE, 38, ATKV, -12000, G_HOLDV, -4358, DECV, -3554, SUSV, 1440, RELV, -7973, ATTEN, 157, W(W_SINE),
    Z, KR(84, 108), COARSE, 46, FINE, 10, ATKV, -12000, G_HOLDV, -5608, DECV, -4804, SUSV, 1440, RELV, -7973, ATTEN, 32, W(W_SINE),
    Z, KR(84, 108), COARSE, 28, FINE, 37, ATKV, -12000, G_HOLDV, -5608, DECV, -4804, SUSV, 1440, RELV, -7973, ATTEN, 57, W(W_SINE),
    Z, KR(84, 108), COARSE, 12, FINE, -41, ATKV, -12000, G_HOLDV, -5608, DECV, -4804, SUSV, 1440, RELV, -7973, ATTEN, 132, W(W_SINE),
    Z, KR(84, 108), COARSE, 39, FINE, -36, ATKV, -12000, G_HOLDV, -5608, DECV, -4804, SUSV, 1440, RELV, -7973, ATTEN, 157, W(W_SINE),
    Z, KR(84, 108), COARSE, 51, FINE, 38, ATKV, -12000, G_HOLDV, -5608, DECV, -4804, SUSV, 1440, RELV, -7973, ATTEN, 157, W(W_SINE),
    END};
/* Birdt: hand-written (fitbank.json) */
static const short inst_fit_birdt[] = {
    Z, LOOP,
    Z, KR(21, 32), COARSE, 60, FINE, -21, ATKV, -7973, RELV, -5186, G_VIBLFO_FREQ, -2466, G_VIBLFO_PITCH, 555, G_VIBLFO_DELAY, -12000, G_MODLFO_FREQ, -2466, G_MODLFO_VOL, 300, G_MODLFO_DELAY, -1669, ATTEN, 425, W(W_SINE),
    Z, KR(33, 40), COARSE, 60, FINE, -21, ATKV, -7973, RELV, -5186, G_VIBLFO_FREQ, -1466, G_VIBLFO_PITCH, 555, G_VIBLFO_DELAY, -12000, G_MODLFO_FREQ, -1466, G_MODLFO_VOL, 300, G_MODLFO_DELAY, -2669, ATTEN, 425, W(W_SINE),
    Z, KR(41, 48), COARSE, 60, FINE, -21, ATKV, -7973, RELV, -5186, G_VIBLFO_FREQ, -666, G_VIBLFO_PITCH, 555, G_VIBLFO_DELAY, -12000, G_MODLFO_FREQ, -666, G_MODLFO_VOL, 300, G_MODLFO_DELAY, -3469, ATTEN, 425, W(W_SINE),
    Z, KR(49, 127), G_SCALE, 15, COARSE, 50, FINE, -41, ATKV, -7973, RELV, -5186, G_VIBLFO_FREQ, -316, G_VIBLFO_PITCH, 555, G_VIBLFO_DELAY, -12000, G_MODLFO_FREQ, -316, G_MODLFO_VOL, 300, G_MODLFO_DELAY, -3819, ATTEN, 425, W(W_SINE),
    END};
#endif
#if MM_FIT_DRUMS
/* Revcymb: hand-written (fitbank.json) */
static const short inst_fit_revcymb[] = {
    Z, LOOP, G_SCALE, 50, FC, 5544, MEFC, 7087, MEREL, 5781, SUSV, 1000, RELV, -2379,
    Z, KR(0, 35), MEATK, 2769, MEDEC, -4309, ATKV, -1106, G_HOLDV, 372, DECV, -4075, COARSE, 3, FINE, -26, ATTEN, 262, W(W_MT_DCRASH),
    Z, KR(0, 35), MEATK, 2769, MEDEC, -4309, ATKV, -1106, G_HOLDV, 372, DECV, -4075, COARSE, 3, FINE, 4, ATTEN, 262, W(W_MT_DCRASH),
    Z, KR(36, 48), MEATK, 2769, MEDEC, -4394, ATKV, -1179, G_HOLDV, 242, DECV, -4169, COARSE, 3, FINE, -26, ATTEN, 242, W(W_MT_DCRASH),
    Z, KR(36, 48), MEATK, 2769, MEDEC, -4394, ATKV, -1179, G_HOLDV, 242, DECV, -4169, COARSE, 3, FINE, 4, ATTEN, 242, W(W_MT_DCRASH),
    Z, KR(49, 60), MEATK, 2149, MEDEC, -4706, ATKV, -1253, G_HOLDV, 101, DECV, -4268, COARSE, 3, FINE, -26, ATTEN, 242, W(W_MT_DCRASH),
    Z, KR(49, 60), MEATK, 2149, MEDEC, -4706, ATKV, -1253, G_HOLDV, 101, DECV, -4268, COARSE, 3, FINE, 4, ATTEN, 242, W(W_MT_DCRASH),
    Z, KR(61, 72), MEATK, 1700, MEDEC, -4814, ATKV, -1322, G_HOLDV, -60, DECV, -4268, COARSE, 3, FINE, -26, ATTEN, 242, W(W_MT_DCRASH),
    Z, KR(61, 72), MEATK, 1700, MEDEC, -4814, ATKV, -1322, G_HOLDV, -60, DECV, -4268, COARSE, 3, FINE, 4, ATTEN, 242, W(W_MT_DCRASH),
    Z, KR(73, 84), MEATK, 1349, MEDEC, -5186, ATKV, -668, G_HOLDV, -426, DECV, -4373, COARSE, 3, FINE, -26, ATTEN, 242, W(W_MT_DCRASH),
    Z, KR(73, 84), MEATK, 1349, MEDEC, -5186, ATKV, -668, G_HOLDV, -426, DECV, -4373, COARSE, 3, FINE, 4, ATTEN, 242, W(W_MT_DCRASH),
    Z, KR(85, 96), MEATK, 803, MEDEC, -5408, ATKV, -943, G_HOLDV, -642, DECV, -4373, COARSE, 3, FINE, 24, ATTEN, 242, W(W_MT_DCRASH),
    Z, KR(85, 96), MEATK, 803, MEDEC, -5408, ATKV, -943, G_HOLDV, -642, DECV, -4373, COARSE, 3, FINE, 54, ATTEN, 242, W(W_MT_DCRASH),
    Z, KR(97, 108), MEATK, -1179, MEDEC, -5708, ATKV, -1514, G_HOLDV, -642, DECV, -4531, COARSE, 3, FINE, -26, ATTEN, 224, W(W_MT_DCRASH),
    Z, KR(97, 108), MEATK, -1179, MEDEC, -5708, ATKV, -1514, G_HOLDV, -642, DECV, -4531, COARSE, 3, FINE, 4, ATTEN, 224, W(W_MT_DCRASH),
    END};
#endif

/* the drum kit: fitted to TimGM6mb per family (fitbank.json, drumfit.py), else hand-made */
static const short inst_perc[] = {
    Z, RELV, -1200, LOOP, G_SCALE, 0,
#if MM_FIT_DRUMS
    Z, KR(35, 35), FC, 9201, ATKV, -11700, DECV, -1517, SUSV, 1440, RELV, -1817, ATTEN, -207, W(W_NZ_2500_20),
    Z, KR(35, 35), COARSE, -23, MEPITCH, 0, MEDEC, -3000, MESUS, 1000, ATKV, -8325, DECV, -1517, SUSV, 1440, RELV, -1817, ATTEN, -67, FINE, 0, W(W_FLUTE),
    Z, KR(36, 36), FC, 8251, ATKV, -11700, DECV, -600, SUSV, 1440, RELV, -2400, ATTEN, -280, W(W_NZ_2500_20),
    Z, KR(36, 36), COARSE, -26, MEPITCH, 1200, MEDEC, -6300, MESUS, 1000, ATKV, -9450, DECV, -1500, SUSV, 1440, RELV, -2400, ATTEN, -60, FINE, 80, W(W_FLUTE),
    Z, KR(37, 37), FC, 11251, ATKV, -11925, DECV, -1286, SUSV, 1440, RELV, -2786, ATTEN, -25, W(W_NZ_300_0),
    Z, KR(37, 37), COARSE, -4, MEPITCH, 1200, MEDEC, -3000, MESUS, 1000, ATKV, -11700, DECV, -3386, SUSV, 1440, RELV, -3386, ATTEN, 75, W(W_FLUTE),
    Z, KR(38, 38), FC, 11651, ATKV, -7200, DECV, 766, SUSV, 1440, RELV, -2684, ATTEN, 62, RESO, 90, W(W_NZ_300_0),
    Z, KR(38, 38), COARSE, -14, MEPITCH, 1000, MEDEC, -5700, MESUS, 1000, ATKV, -9000, DECV, -584, SUSV, 1440, RELV, -2684, ATTEN, -58, FINE, 30, W(W_FLUTE),
    Z, KR(39, 39), FC, 10351, ATKV, -6300, DECV, -986, SUSV, 1440, RELV, -2336, ATTEN, -284, RESO, 60, W(W_NZ_300_0),
    Z, KR(40, 40), FC, 11751, ATKV, -9000, DECV, 418, SUSV, 1440, RELV, -1532, ATTEN, -108, W(W_NZ_300_0),
    Z, KR(40, 40), COARSE, 0, MEPITCH, 800, MEDEC, -3000, MESUS, 1000, ATKV, -9000, DECV, -1382, SUSV, 1440, RELV, -1382, ATTEN, -68, W(W_FLUTE),
    Z, KR(41, 41), FC, 8051, ATKV, -9000, DECV, 1150, SUSV, 1440, RELV, 1150, ATTEN, -85, W(W_NZ_1200_20),
    Z, KR(41, 41), COARSE, -20, MEPITCH, 800, MEDEC, -4650, MESUS, 1000, ATKV, -8100, DECV, 1150, SUSV, 1440, RELV, 1114, ATTEN, 85, FINE, 40, W(W_FLUTE),
    Z, KR(42, 42), FC, 13500, ATKV, -9000, DECV, -1784, SUSV, 1440, RELV, -2084, ATTEN, 60, W(W_NZ_2500_20),
    Z, KR(43, 43), FC, 7451, ATKV, -9000, DECV, 1050, SUSV, 1440, RELV, 1050, ATTEN, -30, W(W_NZ_300_0),
    Z, KR(43, 43), COARSE, -18, MEPITCH, 200, MEDEC, -3300, MESUS, 1000, ATKV, -8550, DECV, 1050, SUSV, 1440, RELV, 793, ATTEN, 60, FINE, 40, W(W_FLUTE),
    Z, KR(44, 44), FC, 13500, ATKV, -9000, DECV, -1800, SUSV, 1440, RELV, -2400, ATTEN, -20, W(W_NZ_300_0),
    Z, KR(45, 45), FC, 8051, ATKV, -9000, DECV, 900, SUSV, 1440, RELV, 900, ATTEN, -81, W(W_NZ_300_0),
    Z, KR(45, 45), COARSE, -17, MEPITCH, 400, MEDEC, -3150, MESUS, 1000, ATKV, -8550, DECV, 900, SUSV, 1440, RELV, 900, ATTEN, 39, FINE, 80, W(W_FLUTE),
    Z, KR(46, 46), ATKV, -8550, G_HOLDV, -11100, DECV, 2400, SUSV, 90, RELV, 2300, FC, 13500, ATTEN, 231, W(W_MT_DOHAT),
    Z, KR(47, 47), FC, 7701, ATKV, -9000, DECV, 850, SUSV, 1440, RELV, 850, ATTEN, 35, W(W_NZ_300_0),
    Z, KR(47, 47), COARSE, -16, MEPITCH, 800, MEDEC, -3000, MESUS, 1000, ATKV, -8325, DECV, 850, SUSV, 1440, RELV, 670, ATTEN, 75, FINE, 40, W(W_FLUTE),
    Z, KR(48, 48), FC, 7351, ATKV, -9000, DECV, 720, SUSV, 1440, RELV, 720, ATTEN, -70, W(W_NZ_300_0),
    Z, KR(48, 48), COARSE, -10, MEPITCH, 400, MEDEC, -3600, MESUS, 1000, ATKV, -9000, DECV, 720, SUSV, 1440, RELV, 692, ATTEN, 50, FINE, -40, W(W_FLUTE),
    Z, KR(49, 49), ATKV, -9000, G_HOLDV, -12000, DECV, 2900, SUSV, 1440, RELV, 2900, FC, 13500, ATTEN, -11, W(W_MT_DCRASH),
    Z, KR(50, 50), FC, 6451, ATKV, -9000, DECV, 700, SUSV, 1440, RELV, 700, ATTEN, -171, W(W_NZ_300_0),
    Z, KR(50, 50), COARSE, -10, MEPITCH, 200, MEDEC, -3000, MESUS, 1000, ATKV, -8550, DECV, 700, SUSV, 1440, RELV, 384, ATTEN, 89, FINE, 20, W(W_FLUTE),
    Z, KR(51, 51), FC, 12801, ATKV, -9000, DECV, 900, SUSV, 90, RELV, 3740, ATTEN, 274, G_HOLDV, -12000, RESO, 120, W(W_MT_DRIDE),
    Z, KR(55, 55), ATKV, -9000, G_HOLDV, -12000, DECV, 2000, SUSV, 1440, RELV, 1700, FC, 12900, ATTEN, 17, COARSE, 7, FINE, -10, W(W_MT_DCRASH),
    Z, KR(56, 56), FC, 10051, ATKV, -9900, DECV, -884, SUSV, 1440, RELV, -2084, ATTEN, -174, W(W_NZ_300_0),
    Z, KR(56, 56), COARSE, 16, MEPITCH, 800, MEDEC, -2550, MESUS, 1000, ATKV, -8325, DECV, -2084, SUSV, 1440, RELV, -2084, ATTEN, 46, FINE, -80, W(W_FLUTE),
    Z, KR(57, 57), ATKV, -9000, G_HOLDV, -12000, DECV, 2900, SUSV, 1440, RELV, 2900, FC, 12300, ATTEN, 10, COARSE, 1, FINE, 30, W(W_MT_DCRASH),
    Z, KR(59, 59), FC, 12801, ATKV, -9000, DECV, 1500, SUSV, 90, RELV, 3140, ATTEN, 281, G_HOLDV, -6600, RESO, 60, COARSE, 1, FINE, -5, W(W_MT_DRIDE),
    Z, KR(69, 69), FC, 12251, ATKV, -11250, DECV, -1886, SUSV, 1440, RELV, -2786, ATTEN, -200, W(W_NZ_2500_20),
#else
    Z, KR(35, 36), KICK, COARSE, -28, W(W_FLUTE),                         /* kicks */
    Z, KR(35, 36), KICK, COARSE, -28, FINE, 5, W(W_FLUTE),                /* (twice: level) */
    Z, KR(35, 36), DECV, -5986, SUSV, 1440, ATTEN, 400, COARSE, 12, W(W_NOISE), /* beater */
    Z, KR(37, 37), SNARE, DECV, -3986, COARSE, -12, W(W_FLUTE),           /* side stick */
    Z, KR(37, 37), DECV, -1200, SUSV, 1440, ATTEN, 75, W(W_NOISE),
    Z, KR(38, 38), SNARE, DECV, -2786, COARSE, -3, W(W_FLUTE),            /* snares */
    Z, KR(40, 40), SNARE, DECV, -2786, COARSE, -1, W(W_FLUTE),
    Z, KR(38, 40), DECV, -1200, SUSV, 1440, ATTEN, 75, COARSE, 5, W(W_NOISE), /* + clap */
    Z, KR(41, 41), TOM, COARSE, -15, W(W_FLUTE),                          /* toms */
    Z, KR(43, 43), TOM, COARSE, -12, W(W_FLUTE),
    Z, KR(45, 45), TOM, COARSE, -8, W(W_FLUTE),
    Z, KR(47, 47), TOM, COARSE, -5, W(W_FLUTE),
    Z, KR(48, 48), TOM, COARSE, -2, W(W_FLUTE),
    Z, KR(50, 50), TOM, COARSE, 2, W(W_FLUTE),
    Z, KR(41, 41), DECV, -4500, SUSV, 1440, ATTEN, 200, W(W_NOISE),      /* stick on toms */
    Z, KR(43, 43), DECV, -4500, SUSV, 1440, ATTEN, 200, W(W_NOISE),
    Z, KR(45, 45), DECV, -4500, SUSV, 1440, ATTEN, 200, W(W_NOISE),
    Z, KR(47, 48), DECV, -4500, SUSV, 1440, ATTEN, 200, W(W_NOISE),
    Z, KR(42, 42), DECV, -3300, SUSV, 1440, ATTEN, 75, COARSE, 12, W(W_NOISE),  /* hi-hats */
    Z, KR(44, 44), DECV, -2786, SUSV, 1440, ATTEN, 125, COARSE, 12, W(W_NOISE),
    Z, KR(46, 46), DECV, 0, SUSV, 1440, ATTEN, 75, W(W_NOISE),
    Z, KR(49, 49), MLV, 50, DECV, 1902, SUSV, 1440, COARSE, 12, W(W_NOISE),
    Z, KR(49, 49), MLV, 30, ATKV, -7973, DECV, -1200, SUSV, 1440, ATTEN, 425, COARSE, 57, W(W_FLUTE),
    Z, KR(50, 50), DECV, -2084, SUSV, 1440, ATTEN, 75, W(W_NOISE),
    Z, KR(51, 51), MLV, 50, ATKV, -7973, DECV, 1902, SUSV, 1440, COARSE, 12, W(W_NOISE),
    Z, KR(55, 55), MLV, 50, ATKV, -7973, DECV, 1902, SUSV, 1440, COARSE, 12, W(W_NOISE),
    Z, KR(51, 51), CRASH,
    Z, KR(55, 55), CRASH,
    Z, KR(56, 56), DECV, -2084, SUSV, 1440, ATTEN, 250, W(W_FLUTE),  /* cowbell */
    Z, KR(56, 56), DECV, -2084, SUSV, 1440, COARSE, 10, W(W_FLUTE),
    Z, KR(57, 57), MLV, 50, ATKV, -7973, DECV, 1902, SUSV, 1440, COARSE, 18, W(W_NOISE),
    Z, KR(59, 59), MLV, 50, ATKV, -7973, DECV, 1902, SUSV, 1440, COARSE, 18, W(W_NOISE),
    Z, KR(57, 57), CRASH,
    Z, KR(59, 59), CRASH,
    Z, KR(69, 69), FC, 10721, MLV, 50, DECV, -1200, SUSV, 1440, COARSE, 24, W(W_NOISE),
#endif
#if MM_FIT_DRUMS2
    Z, KR(52, 52), ATKV, -6300, G_HOLDV, -12000, DECV, 2000, SUSV, 1440, RELV, 2300, FC, 13500, ATTEN, -104, W(W_MT_DCHINA),
    Z, KR(53, 53), FC, 11601, ATKV, -9000, DECV, 4441, SUSV, 1440, RELV, -3659, ATTEN, 301, G_HOLDV, 900, W(W_MT_BELL),
    Z, KR(53, 53), FC, 13401, ATKV, -9000, DECV, 4441, SUSV, 1440, RELV, 3541, ATTEN, 421, RESO, 0, G_HOLDV, 900, W(W_MT_BELL),
    Z, KR(54, 54), FC, 12651, ATKV, -10800, DECV, 102, SUSV, 1440, RELV, 102, ATTEN, -240, W(W_NZ_6000_20),
    Z, KR(70, 70), FC, 13251, ATKV, -10800, DECV, -2186, SUSV, 1440, RELV, -2786, ATTEN, -100, W(W_NZ_6000_20),
    Z, KR(82, 82), FC, 13500, ATKV, -8100, DECV, -3536, SUSV, 1440, RELV, -3986, ATTEN, -150, W(W_NZ_6000_20),
#else
    Z, KR(52, 54), MLV, 50, ATKV, -7973, DECV, 1902, SUSV, 1440, COARSE, 12, W(W_NOISE),
    Z, KR(52, 54), CRASH,
    Z, KR(70, 70), FC, 10721, MLV, 50, DECV, -1200, SUSV, 1440, COARSE, 24, W(W_NOISE),
    Z, KR(82, 82), FC, 11108, MLV, 30, DECV, -2084, SUSV, 1440, RELV, 1200, ATTEN, 125, COARSE, 28, W(W_FLUTE),
    Z, KR(82, 82), FC, 11921, MLV, 30, DECV, -2084, SUSV, 1440, RELV, 1200, ATTEN, 125, COARSE, 56, W(W_FLUTE),
#endif
    Z, KR(58, 58), MLV, 50, ATKV, -7973, DECV, 1902, SUSV, 1440, COARSE, 18, W(W_NOISE),
    Z, KR(58, 58), CRASH,
    Z, KR(60, 66), VIB, -400, MLV, 30, DECV, -2786, SUSV, 1440, ATTEN, 125, COARSE, 9, W(W_FLUTE),
    Z, KR(60, 66), FC, 10721, MLV, 50, DECV, -1200, SUSV, 1440, ATTEN, 250, COARSE, 12, W(W_NOISE),
    Z, KR(67, 68), MLV, 30, DECV, -2786, SUSV, 1440, ATTEN, 125, COARSE, 5, W(W_FLUTE),
    Z, KR(67, 68), MLV, 30, DECV, -2786, SUSV, 1440, ATTEN, 200, COARSE, 17, W(W_FLUTE),
    Z, KR(71, 74), FC, 10721, MLV, 50, DECV, -1200, SUSV, 1440, COARSE, 24, W(W_NOISE),
    Z, KR(75, 79), VIB, -400, MLV, 30, DECV, -2084, SUSV, 1440, COARSE, 18, W(W_FLUTE),
    Z, KR(80, 81), FC, 11108, MLV, 30, DECV, -2084, SUSV, 1440, RELV, 1200, ATTEN, 125, COARSE, 28, W(W_FLUTE),
    Z, KR(83, 85), FC, 11108, MLV, 30, DECV, -2084, SUSV, 1440, RELV, 1200, ATTEN, 125, COARSE, 28, W(W_FLUTE),
    Z, KR(80, 81), FC, 11921, MLV, 30, DECV, -2084, SUSV, 1440, RELV, 1200, ATTEN, 125, COARSE, 56, W(W_FLUTE),
    Z, KR(83, 85), FC, 11921, MLV, 30, DECV, -2084, SUSV, 1440, RELV, 1200, ATTEN, 125, COARSE, 56, W(W_FLUTE),
    Z, KR(86, 87), VIB, -2000, FC, 11921, MLV, 30, DECV, -2786, SUSV, 1440, RELV, 1200, W(W_FLUTE),
    Z, KR(86, 87), FC, 10721, MLV, 50, DECV, 0, SUSV, 1440, ATTEN, 75, COARSE, 12, W(W_NOISE),
    END};
/*</fit-insts>*/

enum { PIANO, ORGAN, VIBES, GUITAR, BRASS, PERC, STRINGS, DRUMS, WOODWIND, WHISTLE,
       BASS, PLUCK, HORN, PAD,
/*<fit-inst-enum>*/
#if MM_FIT_PIANO
       GRAND, EPIANO1, EPIANO2, HARPSI, CLAVI,
#endif
#if MM_FIT_GUITAR
       NYLON, CLEAN, OVERDRIVE, DISTORT, SHAMISEN, KOTO,
#endif
#if MM_FIT_BASS
       FINGER, HBASS,
#endif
#if MM_FIT_STRINGS
       VIOLIN, ENS, CELLOLOW, TIMPANI, CHOIR, ORCHHIT, HSTRINGS,
#endif
#if MM_FIT_BRASS
       TROMBONE, TRUMPET, MUTEHORN, HHORN,
#endif
#if MM_FIT_REED
       TENORSAX, CLARINET, BARILOW, BAGPIPE,
#endif
#if MM_FIT_PIPE
       FLUTE, TWHISTLE, BREATH, HWHISTLE,
#endif
#if MM_FIT_ORGAN
       DRAWBAR, PERCORG, ROCKORG, CHURCH, REEDORG, ACCORD, HARMON, BANDON,
#endif
#if MM_FIT_LEAD
       SQUARE, SAWLEAD, CALLIOPE, CHIFF, CHARANG, VOXLEAD, FIFTHS, BASSLEAD,
#endif
#if MM_FIT_CHROM
       CELESTA, GLOCK, MUSICBOX, VIBRA, MARIMBA, XYLO, TUBEBELL, DULCIMER,
#endif
#if MM_FIT_PADS
       FANTASIA, WARMPAD, POLYPAD, SPACEVOX, BOWGLASS, METALPAD, HALOPAD, SWEEPPAD, BRIGHT,
#endif
#if MM_FIT_PERC
       TINKLE, AGOGO, STEELDRUM, MELTOM, WOODBLK, TAIKO, SYNDRUM,
#endif
#if MM_FIT_SFX
       BREATHNZ, SEASHORE, HELI, APPLAUSE, GUNSHOT, FRETNOISE, BREATHPF, PHONE, BIRDT,
#endif
#if MM_FIT_DRUMS
       REVCYMB,
#endif
/*</fit-inst-enum>*/
       NINST };
static const struct { const char *name; const short *def; } insts[NINST] = {
    {"Piano", inst_piano}, {"Organs", inst_organ}, {"Vibes", inst_vibes},
    {"Guitar", inst_guitar}, {"Brass", inst_brass}, {"Percussion", inst_perc},
    {"Strings", inst_strings}, {"Drums", inst_drums}, {"Woodwinds", inst_woodwind},
    {"Whistle", inst_whistle}, {"Bass", inst_bass}, {"Pluck", inst_pluck},
    {"Horn", inst_horn}, {"Pad", inst_pad},
/*<fit-inst-list>*/
#if MM_FIT_PIANO
    {"Grand", inst_fit_grand}, {"EPiano1", inst_fit_epiano1}, {"EPiano2", inst_fit_epiano2}, {"Harpsi", inst_fit_harpsi}, {"Clavi", inst_fit_clavi},
#endif
#if MM_FIT_GUITAR
    {"Nylon", inst_fit_nylon}, {"Clean", inst_fit_clean}, {"Overdrive", inst_fit_overdrive}, {"Distort", inst_fit_distort}, {"Shamisen", inst_fit_shamisen}, {"Koto", inst_fit_koto},
#endif
#if MM_FIT_BASS
    {"Finger", inst_fit_finger}, {"Hbass", inst_fit_hbass},
#endif
#if MM_FIT_STRINGS
    {"Violin", inst_fit_violin}, {"Ens", inst_fit_ens}, {"Cellolow", inst_fit_cellolow}, {"Timpani", inst_fit_timpani}, {"Choir", inst_fit_choir}, {"Orchhit", inst_fit_orchhit}, {"Hstrings", inst_fit_hstrings},
#endif
#if MM_FIT_BRASS
    {"Trombone", inst_fit_trombone}, {"Trumpet", inst_fit_trumpet}, {"Mutehorn", inst_fit_mutehorn}, {"Hhorn", inst_fit_hhorn},
#endif
#if MM_FIT_REED
    {"Tenorsax", inst_fit_tenorsax}, {"Clarinet", inst_fit_clarinet}, {"Barilow", inst_fit_barilow}, {"Bagpipe", inst_fit_bagpipe},
#endif
#if MM_FIT_PIPE
    {"Flute", inst_fit_flute}, {"Twhistle", inst_fit_twhistle}, {"Breath", inst_fit_breath}, {"Hwhistle", inst_fit_hwhistle},
#endif
#if MM_FIT_ORGAN
    {"Drawbar", inst_fit_drawbar}, {"Percorg", inst_fit_percorg}, {"Rockorg", inst_fit_rockorg}, {"Church", inst_fit_church}, {"Reedorg", inst_fit_reedorg}, {"Accord", inst_fit_accord}, {"Harmon", inst_fit_harmon}, {"Bandon", inst_fit_bandon},
#endif
#if MM_FIT_LEAD
    {"Square", inst_fit_square}, {"Sawlead", inst_fit_sawlead}, {"Calliope", inst_fit_calliope}, {"Chiff", inst_fit_chiff}, {"Charang", inst_fit_charang}, {"Voxlead", inst_fit_voxlead}, {"Fifths", inst_fit_fifths}, {"Basslead", inst_fit_basslead},
#endif
#if MM_FIT_CHROM
    {"Celesta", inst_fit_celesta}, {"Glock", inst_fit_glock}, {"Musicbox", inst_fit_musicbox}, {"Vibra", inst_fit_vibra}, {"Marimba", inst_fit_marimba}, {"Xylo", inst_fit_xylo}, {"Tubebell", inst_fit_tubebell}, {"Dulcimer", inst_fit_dulcimer},
#endif
#if MM_FIT_PADS
    {"Fantasia", inst_fit_fantasia}, {"Warmpad", inst_fit_warmpad}, {"Polypad", inst_fit_polypad}, {"Spacevox", inst_fit_spacevox}, {"Bowglass", inst_fit_bowglass}, {"Metalpad", inst_fit_metalpad}, {"Halopad", inst_fit_halopad}, {"Sweeppad", inst_fit_sweeppad}, {"Bright", inst_fit_bright},
#endif
#if MM_FIT_PERC
    {"Tinkle", inst_fit_tinkle}, {"Agogo", inst_fit_agogo}, {"Steeldrum", inst_fit_steeldrum}, {"Meltom", inst_fit_meltom}, {"Woodblk", inst_fit_woodblk}, {"Taiko", inst_fit_taiko}, {"Syndrum", inst_fit_syndrum},
#endif
#if MM_FIT_SFX
    {"Breathnz", inst_fit_breathnz}, {"Seashore", inst_fit_seashore}, {"Heli", inst_fit_heli}, {"Applause", inst_fit_applause}, {"Gunshot", inst_fit_gunshot}, {"Fretnoise", inst_fit_fretnoise}, {"Breathpf", inst_fit_breathpf}, {"Phone", inst_fit_phone}, {"Birdt", inst_fit_birdt},
#endif
#if MM_FIT_DRUMS
    {"Revcymb", inst_fit_revcymb},
#endif
/*</fit-inst-list>*/
};

/* ---------- presets ---------- */
/* special presets (values at preset level are offsets added to the instrument's) */
static const short p_tubbells[] = {Z, DECV, 1200, RELV, 2400, ATTEN, 75,
                                 Z, FINE, -10, I(VIBES), Z, FINE, 10, I(VIBES), END};
static const short p_rockorg[]  = {Z, ATTEN, 75, Z, FINE, 10, I(ORGAN), Z, FINE, -10, I(ORGAN), END};
static const short p_harmonic[] = {Z, VIB, 300, DECV, -1200, COARSE, 12, I(VIBES), END};
static const short p_orchhit[]  = {Z, ATTEN, 75, Z, I(VIBES), Z, COARSE, -12, I(VIBES), END};
static const short p_fifthsaw[] = {Z, ATTEN, 44, Z, I(BRASS), Z, ATTEN, 75, COARSE, -5, I(BRASS), END};
static const short p_scifi[]    = {Z, ATTEN, 75, I(BRASS), END};
static const short p_revcymb[]  = {Z, MLV, 20, ATKV, 10759, DECV, 1200, Z, I(DRUMS), END};
static const short p_breath[]   = {Z, SUSV, 1440, Z, I(DRUMS), END};
static const short p_sea[]      = {Z, MLV, 80, ATKV, 9875, DECV, 1200, Z, I(DRUMS), END};
static const short p_bird[]     = {Z, KR(0, 127), VIB, -500, MLV, 30, COARSE, 6, I(WHISTLE), END};
static const short p_heli[]     = {Z, DECV, 1200, Z, I(DRUMS), END};
static const short p_applause[] = {Z, MLV, 80, ATKV, 7973, DECV, 1200, Z, I(DRUMS), END};
/* variations of the new instruments: preset values are added */
static const short p_nylon[]    = {Z, FC, -400, MEFC, -1200, I(PLUCK), END};
static const short p_steel[]    = {Z, FC, -300, I(PLUCK), END};
static const short p_cleangtr[] = {Z, FC, 900, I(PLUCK), END};
static const short p_jazzgtr[]  = {Z, FC, -800, MEFC, -1800, I(PLUCK), END};
static const short p_mutedgtr[] = {Z, FC, -1200, DECV, -1200, RELV, -1200, I(PLUCK), END};
static const short p_harp[]     = {Z, FC, -600, MEFC, -1200, DECV, 600, I(PLUCK), END};
static const short p_pickbass[] = {Z, FC, 600, I(BASS), END};
static const short p_fretless[] = {Z, MEFC, -1800, MEDEC, 1200, I(BASS), END};
static const short p_slap[]     = {Z, FC, 400, MEFC, 600, I(BASS), END};
static const short p_synbass1[] = {Z, RESO, 120, I(BASS), END};
static const short p_synbass2[] = {Z, RESO, 60, MEFC, 600, I(BASS), END};
static const short p_frhorn[]   = {Z, FC, -1000, MEFC, -800, I(HORN), END};
static const short p_trumpet[]  = {Z, FC, 600, I(HORN), END};
static const short p_mutetpt[]  = {Z, FC, 1500, RESO, 100, I(HORN), END};
static const short p_brasssec[] = {Z, FC, 800, I(HORN), END};
static const short p_synbrass[] = {Z, MEATK, -1200, MEFC, 1200, RESO, 80, I(HORN), END};
static const short p_synbrass2[]= {Z, FC, -1500, MEATK, -1200, MEFC, 1200, RESO, 80, I(HORN), END};
static const short p_polypad[]  = {Z, FC, 900, ATKV, -2400, MEATK, -2400, I(PAD), END};
static const short p_sweep[]    = {Z, MEATK, 1200, MEFC, 1200, I(PAD), END};

typedef struct { const char *name; int inst; const short *def; } PresetDef;
/*<fit-presets>*/
#if MM_FIT_PIANO
#define FIT_P0 {"Acoustic Grand", GRAND}
#else
#define FIT_P0 {"Acoustic Grand", PIANO}
#endif
#if MM_FIT_PIANO
static const short p_fit_1[] = {Z, FC, 4173, MEFC, 141, I(GRAND), END};   /* program 1 */
#define FIT_P1 {"Bright Piano", 0, p_fit_1}
#else
#define FIT_P1 {"Bright Piano", PIANO}
#endif
#if MM_FIT_PIANO
static const short p_fit_2[] = {Z, FC, 3754, MEFC, -22, DECV, 1310, ATTEN, -5, I(GRAND), END};   /* program 2 */
#define FIT_P2 {"Electric Grand", 0, p_fit_2}
#else
#define FIT_P2 {"Electric Grand", PIANO}
#endif
#if MM_FIT_PIANO
static const short p_fit_3[] = {Z, FC, 1663, MEFC, 141, ATTEN, 45, FINE, 5, G_PAN, -58, I(GRAND), Z, FC, 1663, MEFC, 141, ATTEN, 45, FINE, -2, G_PAN, 67, I(GRAND), END};   /* program 3 */
#define FIT_P3 {"Honky-tonk", 0, p_fit_3}
#else
#define FIT_P3 {"Honky-tonk", PIANO}
#endif
#if MM_FIT_PIANO
#define FIT_P4 {"E.Piano 1", EPIANO1}
#else
#define FIT_P4 {"E.Piano 1", PIANO}
#endif
#if MM_FIT_PIANO
#define FIT_P5 {"E.Piano 2", EPIANO2}
#else
#define FIT_P5 {"E.Piano 2", PIANO}
#endif
#if MM_FIT_PIANO
#define FIT_P6 {"Harpsichord", HARPSI}
#else
#define FIT_P6 {"Harpsichord", GUITAR}
#endif
#if MM_FIT_PIANO
#define FIT_P7 {"Clavinet", CLAVI}
#else
#define FIT_P7 {"Clavinet", GUITAR}
#endif
#if MM_FIT_GUITAR
#define FIT_P24 {"Nylon Guitar", NYLON}
#else
#define FIT_P24 {"Nylon Guitar", 0, p_nylon}
#endif
#if MM_FIT_GUITAR
static const short p_fit_25[] = {Z, FC, 2932, MEFC, -563, DECV, -294, ATTEN, 47, I(NYLON), END};   /* program 25 */
#define FIT_P25 {"Steel Guitar", 0, p_fit_25}
#else
#define FIT_P25 {"Steel Guitar", 0, p_steel}
#endif
#if MM_FIT_GUITAR
static const short p_fit_26[] = {Z, MEFC, -338, MEDEC, 3456, MESUS, 431, ATTEN, -35, FC, 1200, I(NYLON), END};   /* program 26 */
#define FIT_P26 {"Jazz Guitar", 0, p_fit_26}
#else
#define FIT_P26 {"Jazz Guitar", 0, p_jazzgtr}
#endif
#if MM_FIT_GUITAR
#define FIT_P27 {"Clean Guitar", CLEAN}
#else
#define FIT_P27 {"Clean Guitar", 0, p_cleangtr}
#endif
#if MM_FIT_GUITAR
static const short p_fit_28[] = {Z, MEDEC, -1255, MESUS, 74, RELV, -1593, ATTEN, 25, FC, 1200, MEFC, 800, I(NYLON), END};   /* program 28 */
#define FIT_P28 {"Muted Guitar", 0, p_fit_28}
#else
#define FIT_P28 {"Muted Guitar", 0, p_mutedgtr}
#endif
#if MM_FIT_GUITAR
#define FIT_P29 {"Overdrive Gtr", OVERDRIVE}
#else
#define FIT_P29 {"Overdrive Gtr", BRASS}
#endif
#if MM_FIT_GUITAR
#define FIT_P30 {"Distortion Gtr", DISTORT}
#else
#define FIT_P30 {"Distortion Gtr", BRASS}
#endif
#if MM_FIT_GUITAR
static const short p_fit_104[] = {Z, MEFC, -338, MEDEC, 3456, MESUS, 431, ATTEN, 57, FC, 1200, I(NYLON), END};   /* program 104 */
#define FIT_P104 {"Sitar", 0, p_fit_104}
#else
#define FIT_P104 {"Sitar", GUITAR}
#endif
#if MM_FIT_GUITAR
static const short p_fit_105[] = {Z, FC, 5902, MEFC, -1450, MEDEC, -116, MESUS, 252, DECV, -887, ATTEN, -45, I(NYLON), END};   /* program 105 */
#define FIT_P105 {"Banjo", 0, p_fit_105}
#else
#define FIT_P105 {"Banjo", 0, p_steel}
#endif
#if MM_FIT_GUITAR
#define FIT_P106 {"Shamisen", SHAMISEN}
#else
#define FIT_P106 {"Shamisen", GUITAR}
#endif
#if MM_FIT_GUITAR
#define FIT_P107 {"Koto", KOTO}
#else
#define FIT_P107 {"Koto", 0, p_steel}
#endif
#if MM_FIT_BASS
#define FIT_P33 {"Finger Bass", FINGER}
#else
#define FIT_P33 {"Finger Bass", BASS}
#endif
#if MM_FIT_BASS
static const short p_fit_32[] = {Z, FC, -648, MEFC, 187, MEDEC, -3871, MESUS, 235, DECV, -650, RELV, 918, ATTEN, -87, I(FINGER), END};   /* program 32 */
#define FIT_P32 {"Acoustic Bass", 0, p_fit_32}
#else
#define FIT_P32 {"Acoustic Bass", BASS}
#endif
#if MM_FIT_BASS
static const short p_fit_34[] = {Z, FC, -1356, MEFC, 1012, MEDEC, -2293, MESUS, -311, DECV, 444, SUSV, -32, RELV, -589, ATTEN, 60, I(FINGER), END};   /* program 34 */
#define FIT_P34 {"Pick Bass", 0, p_fit_34}
#else
#define FIT_P34 {"Pick Bass", 0, p_pickbass}
#endif
#if MM_FIT_BASS
static const short p_fit_35[] = {Z, FC, 4, MEFC, -1298, MEDEC, 1555, MESUS, 182, DECV, 1202, SUSV, 672, RELV, 152, ATTEN, -14, I(FINGER), END};   /* program 35 */
#define FIT_P35 {"Fretless Bass", 0, p_fit_35}
#else
#define FIT_P35 {"Fretless Bass", 0, p_fretless}
#endif
#if MM_FIT_BASS
static const short p_fit_36[] = {Z, FC, -727, MEFC, -1250, MEDEC, -1957, MESUS, -49, DECV, 853, SUSV, 10, RELV, -1566, ATTEN, -32, I(FINGER), END};   /* program 36 */
#define FIT_P36 {"Slap Bass 1", 0, p_fit_36}
#else
#define FIT_P36 {"Slap Bass 1", 0, p_slap}
#endif
#if MM_FIT_BASS
static const short p_fit_37[] = {Z, FC, 10, MEFC, 562, MEDEC, -1810, MESUS, -133, DECV, -650, RELV, -121, ATTEN, 51, I(FINGER), END};   /* program 37 */
#define FIT_P37 {"Slap Bass 2", 0, p_fit_37}
#else
#define FIT_P37 {"Slap Bass 2", 0, p_slap}
#endif
#if MM_FIT_BASS
static const short p_fit_38[] = {Z, FC, -1358, MEFC, 2300, MEDEC, -59, MESUS, -74, DECV, 440, RESO, 40, ATTEN, -25, I(HBASS), END};   /* program 38 */
#define FIT_P38 {"Synth Bass 1", 0, p_fit_38}
#else
#define FIT_P38 {"Synth Bass 1", 0, p_synbass1}
#endif
#if MM_FIT_BASS
static const short p_fit_39[] = {Z, FC, -2758, RESO, 7, MEFC, 1800, MEDEC, 1672, MESUS, -101, DECV, -100, SUSV, 21, RELV, 550, ATTEN, -95, I(FINGER), END};   /* program 39 */
#define FIT_P39 {"Synth Bass 2", 0, p_fit_39}
#else
#define FIT_P39 {"Synth Bass 2", 0, p_synbass2}
#endif
#if MM_FIT_BASS
static const short p_fit_31[] = {Z, FC, -1356, MEFC, 1012, MEDEC, -2293, MESUS, -311, DECV, 444, SUSV, -32, RELV, -589, ATTEN, 48, I(FINGER), END};   /* program 31 */
#define FIT_P31 {"Gtr Harmonics", 0, p_fit_31}
#else
#define FIT_P31 {"Gtr Harmonics", 0, p_nylon}
#endif
#if MM_FIT_STRINGS
#define FIT_P40 {"Violin", VIOLIN}
#else
#define FIT_P40 {"Violin", STRINGS}
#endif
#if MM_FIT_STRINGS
static const short p_fit_41[] = {Z, FC, -2461, MEFC, 2586, MEDEC, -123, MESUS, -735, ATKV, -1004, RELV, 479, ATTEN, -8, I(VIOLIN), END};   /* program 41 */
#define FIT_P41 {"Viola", 0, p_fit_41}
#else
#define FIT_P41 {"Viola", STRINGS}
#endif
#if MM_FIT_STRINGS
static const short p_fit_42[] = {Z, KR(0, 44), I(CELLOLOW), Z, KR(45, 127), FC, -5112, MEFC, 2361, MEDEC, -123, MESUS, -746, ATKV, -1973, G_HOLDV, -1017, RELV, 1115, ATTEN, -78, I(VIOLIN), END};   /* program 42 */
#define FIT_P42 {"Cello", 0, p_fit_42}
#else
#define FIT_P42 {"Cello", STRINGS}
#endif
#if MM_FIT_STRINGS
static const short p_fit_43[] = {Z, KR(0, 44), I(CELLOLOW), Z, KR(45, 127), FC, -4462, MEFC, 2248, MEDEC, -237, MESUS, -714, ATKV, -1973, G_HOLDV, -1902, RELV, 1303, ATTEN, -43, I(VIOLIN), END};   /* program 43 */
#define FIT_P43 {"Contrabass", 0, p_fit_43}
#else
#define FIT_P43 {"Contrabass", STRINGS}
#endif
#if MM_FIT_STRINGS
static const short p_fit_44[] = {Z, G_MODLFO_VOL, -20, G_MODLFO_FREQ, -79, G_MODLFO_DELAY, -2421, ATTEN, 115, FC, 1500, I(HSTRINGS), END};   /* program 44 */
#define FIT_P44 {"Tremolo Str", 0, p_fit_44}
#else
#define FIT_P44 {"Tremolo Str", STRINGS}
#endif
#if MM_FIT_STRINGS && MM_FIT_GUITAR
static const short p_fit_45[] = {Z, FC, 1203, MEFC, -875, MEDEC, -935, MESUS, 431, DECV, -3313, RELV, 1499, ATTEN, -35, I(NYLON), END};   /* program 45 */
#define FIT_P45 {"Pizzicato Str", 0, p_fit_45}
#else
#define FIT_P45 {"Pizzicato Str", VIBES}
#endif
#if MM_FIT_STRINGS && MM_FIT_GUITAR
static const short p_fit_46[] = {Z, FC, 6125, MEFC, -4050, DECV, -161, RELV, 2523, ATTEN, -115, I(NYLON), END};   /* program 46 */
#define FIT_P46 {"Orch. Harp", 0, p_fit_46}
#else
#define FIT_P46 {"Orch. Harp", 0, p_harp}
#endif
#if MM_FIT_STRINGS
#define FIT_P47 {"Timpani", TIMPANI}
#else
#define FIT_P47 {"Timpani", VIBES}
#endif
#if MM_FIT_STRINGS
static const short p_fit_48[] = {Z, ATTEN, -225, FINE, -18, G_PAN, -500, G_VIBLFO_PITCH, 15, G_VIBLFO_FREQ, -800, I(ENS), Z, ATTEN, -225, G_VIBLFO_PITCH, 15, G_VIBLFO_FREQ, -500, I(ENS), Z, ATTEN, -225, FINE, 18, G_PAN, 500, G_VIBLFO_PITCH, 15, G_VIBLFO_FREQ, -1100, I(ENS), END};   /* program 48 */
#define FIT_P48 {"Strings 1", 0, p_fit_48}
#else
#define FIT_P48 {"Strings 1", STRINGS}
#endif
#if MM_FIT_STRINGS
static const short p_fit_49[] = {Z, ATKV, 3900, ATTEN, -225, FINE, -18, G_PAN, -430, G_VIBLFO_PITCH, 15, G_VIBLFO_FREQ, -800, I(ENS), Z, ATKV, 3900, ATTEN, -225, G_VIBLFO_PITCH, 15, G_VIBLFO_FREQ, -500, I(ENS), Z, ATKV, 3900, ATTEN, -225, FINE, 18, G_PAN, 430, G_VIBLFO_PITCH, 15, G_VIBLFO_FREQ, -1100, I(ENS), END};   /* program 49 */
#define FIT_P49 {"Strings 2", 0, p_fit_49}
#else
#define FIT_P49 {"Strings 2", STRINGS}
#endif
#if MM_FIT_STRINGS
static const short p_fit_50[] = {Z, FC, -2200, MEFC, 6000, MEATK, -2786, MEDEC, 2786, MESUS, 500, ATKV, 4000, ATTEN, -220, G_PAN, -500, FINE, -3, I(ENS), Z, FC, -1200, MEFC, 6000, MEATK, -2786, MEDEC, 2786, MESUS, 500, ATKV, 4000, ATTEN, -220, G_DLYV, 8014, G_PAN, 500, FINE, 4, I(ENS), END};   /* program 50 */
#define FIT_P50 {"Syn.Strings 1", 0, p_fit_50}
#else
#define FIT_P50 {"Syn.Strings 1", STRINGS}
#endif
#if MM_FIT_STRINGS
static const short p_fit_51[] = {Z, FC, -1500, MEFC, 3700, ATKV, 4000, ATTEN, -353, G_PAN, -169, FINE, 4, I(ENS), Z, FC, -1500, MEFC, 3700, ATKV, 4000, ATTEN, -353, G_PAN, 177, FINE, -4, I(ENS), END};   /* program 51 */
#define FIT_P51 {"Syn.Strings 2", 0, p_fit_51}
#else
#define FIT_P51 {"Syn.Strings 2", STRINGS}
#endif
#if MM_FIT_STRINGS
static const short p_fit_52[] = {Z, G_VIBLFO_FREQ, -1183, G_VIBLFO_PITCH, 35, G_VIBLFO_DELAY, -2786, ATTEN, 113, I(CHOIR), Z, G_VIBLFO_FREQ, -886, G_VIBLFO_PITCH, 35, G_VIBLFO_DELAY, -3986, ATTEN, 113, FINE, 6, I(CHOIR), END};   /* program 52 */
#define FIT_P52 {"Choir Aahs", 0, p_fit_52}
#else
#define FIT_P52 {"Choir Aahs", 0, p_frhorn}
#endif
#if MM_FIT_STRINGS
static const short p_fit_55[] = {Z, KR(0, 41), DECV, 2600, ATTEN, 80, I(ORCHHIT), Z, KR(42, 53), DECV, 1000, ATTEN, 7, I(ORCHHIT), Z, KR(54, 65), DECV, 600, ATTEN, 35, I(ORCHHIT), Z, KR(66, 77), DECV, -400, ATTEN, 25, I(ORCHHIT), Z, KR(78, 127), DECV, -1300, ATTEN, 30, I(ORCHHIT), END};   /* program 55 */
#define FIT_P55 {"Orchestra Hit", 0, p_fit_55}
#else
#define FIT_P55 {"Orchestra Hit", 0, p_orchhit}
#endif
#if MM_FIT_STRINGS
static const short p_fit_97[] = {Z, FC, -1500, MEFC, 3700, ATKV, 4000, ATTEN, -341, G_PAN, -169, FINE, 4, I(ENS), Z, FC, -1500, MEFC, 3700, ATKV, 4000, ATTEN, -341, G_PAN, 177, FINE, -4, I(ENS), END};   /* program 97 */
#define FIT_P97 {"Soundtrack FX", 0, p_fit_97}
#else
#define FIT_P97 {"Soundtrack FX", BRASS}
#endif
#if MM_FIT_STRINGS
static const short p_fit_110[] = {Z, FC, -2461, MEFC, 2586, MEDEC, -123, MESUS, -735, ATKV, -1004, RELV, 479, ATTEN, 34, I(VIOLIN), END};   /* program 110 */
#define FIT_P110 {"Fiddle", 0, p_fit_110}
#else
#define FIT_P110 {"Fiddle", STRINGS}
#endif
#if MM_FIT_BRASS
#define FIT_P57 {"Trombone", TROMBONE}
#else
#define FIT_P57 {"Trombone", HORN}
#endif
#if MM_FIT_BRASS
#define FIT_P56 {"Trumpet", TRUMPET}
#else
#define FIT_P56 {"Trumpet", 0, p_trumpet}
#endif
#if MM_FIT_BRASS
static const short p_fit_58[] = {Z, FC, -1258, MEFC, -2237, MEDEC, -2745, DECV, 16003, SUSV, 23, ATTEN, -57, FINE, 38, I(TROMBONE), END};   /* program 58 */
#define FIT_P58 {"Tuba", 0, p_fit_58}
#else
#define FIT_P58 {"Tuba", HORN}
#endif
#if MM_FIT_BRASS
static const short p_fit_59[] = {Z, FC, 3240, RESO, 100, ATTEN, 125, MEFC, -3200, I(MUTEHORN), END};   /* program 59 */
#define FIT_P59 {"Muted Trumpet", 0, p_fit_59}
#else
#define FIT_P59 {"Muted Trumpet", 0, p_mutetpt}
#endif
#if MM_FIT_BRASS
static const short p_fit_60[] = {Z, FC, -1000, MEFC, -800, ATTEN, -157, I(HHORN), END};   /* program 60 */
#define FIT_P60 {"French Horn", 0, p_fit_60}
#else
#define FIT_P60 {"French Horn", 0, p_frhorn}
#endif
#if MM_FIT_BRASS
static const short p_fit_61[] = {Z, FC, 800, ATTEN, 175, I(HHORN), END};   /* program 61 */
#define FIT_P61 {"Brass Section", 0, p_fit_61}
#else
#define FIT_P61 {"Brass Section", 0, p_brasssec}
#endif
#if MM_FIT_BRASS
static const short p_fit_62[] = {Z, FC, 665, MEFC, -288, MEDEC, 2024, MESUS, 453, ATTEN, 25, I(HHORN), END};   /* program 62 */
#define FIT_P62 {"Synth Brass 1", 0, p_fit_62}
#else
#define FIT_P62 {"Synth Brass 1", 0, p_synbrass}
#endif
#if MM_FIT_BRASS
static const short p_fit_63[] = {Z, FC, -2001, MEFC, 850, MEATK, 9347, MEDEC, -2847, MESUS, -63, ATKV, 3143, DECV, 12888, RELV, 1117, G_MODLFO_PITCH, -10, VIB, 14, VIBDLY, -1600, VIBFREQ, -900, ATTEN, -12, FINE, -6, G_PAN, -250, I(TROMBONE), Z, FC, -2001, MEFC, 850, MEATK, 9347, MEDEC, -2847, MESUS, -63, ATKV, 3143, DECV, 12888, RELV, 1117, G_MODLFO_PITCH, -10, VIB, 14, VIBDLY, -1600, VIBFREQ, -900, ATTEN, -12, FINE, 6, G_PAN, 250, I(TROMBONE), END};   /* program 63 */
#define FIT_P63 {"Synth Brass 2", 0, p_fit_63}
#else
#define FIT_P63 {"Synth Brass 2", 0, p_synbrass2}
#endif
#if MM_FIT_REED
static const short p_fit_64[] = {Z, FC, 3886, MEFC, -1912, MEDEC, -14460, MESUS, -548, ATKV, 1943, DECV, -15743, SUSV, -12, RELV, -386, ATTEN, -2, G_MODLFO_PITCH, -9, G_VIBLFO_PITCH, 7, G_MODLFO_VOL, -25, G_MODLFO_DELAY, -7587, G_MODLFO_FREQ, 71, G_VIBLFO_DELAY, -1200, G_VIBLFO_FREQ, 46, I(TENORSAX), END};   /* program 64 */
#define FIT_P64 {"Soprano Sax", 0, p_fit_64}
#else
#define FIT_P64 {"Soprano Sax", WOODWIND}
#endif
#if MM_FIT_REED
static const short p_fit_65[] = {Z, FC, 3886, MEFC, -1912, MEDEC, -874, MESUS, -148, DECV, 42, SUSV, -3, RELV, -884, ATTEN, -2, G_MODLFO_PITCH, -9, G_VIBLFO_PITCH, 7, G_MODLFO_VOL, -25, G_MODLFO_DELAY, 386, G_MODLFO_FREQ, 71, G_VIBLFO_DELAY, -1200, G_VIBLFO_FREQ, 46, I(TENORSAX), END};   /* program 65 */
#define FIT_P65 {"Alto Sax", 0, p_fit_65}
#else
#define FIT_P65 {"Alto Sax", WOODWIND}
#endif
#if MM_FIT_REED
#define FIT_P66 {"Tenor Sax", TENORSAX}
#else
#define FIT_P66 {"Tenor Sax", WOODWIND}
#endif
#if MM_FIT_REED
static const short p_fit_67[] = {Z, KR(0, 40), I(BARILOW), Z, KR(41, 127), FC, -1728, MEFC, -312, MEDEC, 1028, MESUS, -348, ATKV, 4482, DECV, -1242, SUSV, -2, RELV, -884, ATTEN, 73, G_MODLFO_PITCH, -9, G_VIBLFO_PITCH, -9, G_MODLFO_VOL, -5, G_MODLFO_DELAY, 386, G_MODLFO_FREQ, -203, G_VIBLFO_DELAY, 386, G_VIBLFO_FREQ, -228, I(TENORSAX), END};   /* program 67 */
#define FIT_P67 {"Baritone Sax", 0, p_fit_67}
#else
#define FIT_P67 {"Baritone Sax", WOODWIND}
#endif
#if MM_FIT_REED
static const short p_fit_68[] = {Z, KR(0, 64), FC, 4400, MEFC, -2587, MEDEC, -14056, MESUS, -359, ATKV, 1943, DECV, 5454, SUSV, 152, RELV, 835, ATTEN, -17, G_MODLFO_PITCH, -10, G_MODLFO_DELAY, -6897, G_MODLFO_FREQ, 189, G_VIBLFO_DELAY, 10000, G_VIBLFO_FREQ, -1133, VIB, 14, I(CLARINET), Z, KR(65, 127), FC, 5180, MEFC, -2587, MEDEC, -14056, MESUS, -359, ATKV, 1943, DECV, 5454, SUSV, 152, RELV, 835, ATTEN, -17, G_MODLFO_PITCH, -10, G_MODLFO_DELAY, -6897, G_MODLFO_FREQ, 189, G_VIBLFO_DELAY, 10000, G_VIBLFO_FREQ, -1133, VIB, 14, I(CLARINET), END};   /* program 68 */
#define FIT_P68 {"Oboe", 0, p_fit_68}
#else
#define FIT_P68 {"Oboe", WOODWIND}
#endif
#if MM_FIT_REED
static const short p_fit_69[] = {Z, MEDEC, 330, MESUS, 221, ATKV, 3143, DECV, -1912, SUSV, -10, RELV, -367, ATTEN, -30, G_MODLFO_PITCH, 1, G_VIBLFO_PITCH, -9, G_MODLFO_VOL, -25, G_MODLFO_DELAY, -780, G_MODLFO_FREQ, 197, G_VIBLFO_DELAY, -7587, G_VIBLFO_FREQ, 172, FC, -1800, I(TENORSAX), END};   /* program 69 */
#define FIT_P69 {"English Horn", 0, p_fit_69}
#else
#define FIT_P69 {"English Horn", WOODWIND}
#endif
#if MM_FIT_REED
static const short p_fit_70[] = {Z, FC, -3405, MEFC, 338, MEDEC, 330, MESUS, 158, DECV, 1891, SUSV, -10, RELV, -1188, ATTEN, 35, G_MODLFO_PITCH, 2, G_VIBLFO_PITCH, -9, G_MODLFO_VOL, -25, G_MODLFO_DELAY, -690, G_MODLFO_FREQ, 142, G_VIBLFO_DELAY, -7587, G_VIBLFO_FREQ, 117, I(TENORSAX), END};   /* program 70 */
#define FIT_P70 {"Bassoon", 0, p_fit_70}
#else
#define FIT_P70 {"Bassoon", WOODWIND}
#endif
#if MM_FIT_REED
#define FIT_P71 {"Clarinet", CLARINET}
#else
#define FIT_P71 {"Clarinet", WHISTLE}
#endif
#if MM_FIT_REED
#define FIT_P109 {"Bagpipe", BAGPIPE}
#else
#define FIT_P109 {"Bagpipe", WOODWIND}
#endif
#if MM_FIT_REED
static const short p_fit_111[] = {Z, FC, 3886, MEFC, -1912, MEDEC, -14460, MESUS, -548, ATKV, 1943, DECV, -15743, SUSV, -12, RELV, -386, ATTEN, 13, G_MODLFO_PITCH, -9, G_VIBLFO_PITCH, 7, G_MODLFO_VOL, -25, G_MODLFO_DELAY, -7587, G_MODLFO_FREQ, 71, G_VIBLFO_DELAY, -1200, G_VIBLFO_FREQ, 46, I(TENORSAX), END};   /* program 111 */
#define FIT_P111 {"Shanai", 0, p_fit_111}
#else
#define FIT_P111 {"Shanai", WOODWIND}
#endif
#if MM_FIT_PIPE
static const short p_fit_72[] = {Z, FC, -5466, MEFC, 3875, MEDEC, 11812, MESUS, 212, ATKV, -2441, DECV, 1039, SUSV, -34, RELV, -1114, G_MODLFO_PITCH, 10, G_MODLFO_DELAY, 10563, G_MODLFO_FREQ, -741, G_VIBLFO_DELAY, 4027, G_VIBLFO_FREQ, -725, I(FLUTE), Z, ATTEN, 560, FC, 800, I(BREATH), END};   /* program 72 */
#define FIT_P72 {"Piccolo", 0, p_fit_72}
#else
#define FIT_P72 {"Piccolo", WHISTLE}
#endif
#if MM_FIT_PIPE
static const short p_fit_73[] = {Z, I(FLUTE), Z, ATTEN, 520, I(BREATH), END};   /* program 73 */
#define FIT_P73 {"Flute", 0, p_fit_73}
#else
#define FIT_P73 {"Flute", WHISTLE}
#endif
#if MM_FIT_PIPE
static const short p_fit_74[] = {Z, FC, -3646, MEFC, 4275, MEDEC, 11144, MESUS, 97, DECV, 12744, SUSV, 23, RELV, -2545, ATTEN, 40, G_MODLFO_VOL, 5, G_MODLFO_DELAY, 10297, G_MODLFO_FREQ, -780, G_VIBLFO_DELAY, 4027, G_VIBLFO_FREQ, -780, I(HWHISTLE), END};   /* program 74 */
#define FIT_P74 {"Recorder", 0, p_fit_74}
#else
#define FIT_P74 {"Recorder", WHISTLE}
#endif
#if MM_FIT_PIPE
static const short p_fit_75[] = {Z, FC, -5235, RESO, 13, MEFC, 4500, G_MODENV_HOLD, 8571, MEDEC, 9290, MESUS, 2, ATKV, 1586, G_HOLDV, 8571, DECV, -4373, SUSV, -47, RELV, -1774, ATTEN, 45, G_MODLFO_VOL, 1, G_MODLFO_DELAY, 5929, G_MODLFO_FREQ, -725, G_VIBLFO_DELAY, 4027, G_VIBLFO_FREQ, -725, I(FLUTE), Z, ATTEN, 330, DECV, 400, SUSV, -750, I(BREATH), END};   /* program 75 */
#define FIT_P75 {"Pan Flute", 0, p_fit_75}
#else
#define FIT_P75 {"Pan Flute", WOODWIND}
#endif
#if MM_FIT_PIPE
static const short p_fit_76[] = {Z, FC, -2724, RESO, 42, MEFC, 1800, MEDEC, 5747, MESUS, 1000, ATKV, 4338, DECV, -1835, SUSV, -34, RELV, -1774, ATTEN, 22, G_MODLFO_VOL, 1, G_MODLFO_DELAY, 6196, G_MODLFO_FREQ, -699, G_VIBLFO_DELAY, 4027, G_VIBLFO_FREQ, -699, I(FLUTE), Z, ATTEN, 300, DECV, 900, SUSV, -700, FC, -600, I(BREATH), END};   /* program 76 */
#define FIT_P76 {"Bottle Blow", 0, p_fit_76}
#else
#define FIT_P76 {"Bottle Blow", WOODWIND}
#endif
#if MM_FIT_PIPE
static const short p_fit_77[] = {Z, ATKV, -498, DECV, 2182, SUSV, -34, RELV, 788, G_VIBLFO_PITCH, 23, G_MODLFO_VOL, 16, G_MODLFO_DELAY, 12494, G_MODLFO_FREQ, -536, G_VIBLFO_DELAY, 12494, G_VIBLFO_FREQ, -951, FC, 300, MEFC, -3200, I(FLUTE), Z, ATTEN, 330, DECV, 500, FC, -400, I(BREATH), END};   /* program 77 */
#define FIT_P77 {"Shakuhachi", 0, p_fit_77}
#else
#define FIT_P77 {"Shakuhachi", WOODWIND}
#endif
#if MM_FIT_PIPE
#define FIT_P78 {"Whistle", TWHISTLE}
#else
#define FIT_P78 {"Whistle", WHISTLE}
#endif
#if MM_FIT_PIPE
static const short p_fit_79[] = {Z, FC, -4497, MEFC, 3537, MEDEC, 11057, MESUS, 275, ATKV, -386, DECV, 14549, SUSV, 35, RELV, -1078, ATTEN, -15, G_MODLFO_VOL, 3, G_MODLFO_DELAY, 4729, G_MODLFO_FREQ, -1117, G_VIBLFO_DELAY, 4027, G_VIBLFO_FREQ, -1117, I(HWHISTLE), END};   /* program 79 */
#define FIT_P79 {"Ocarina", 0, p_fit_79}
#else
#define FIT_P79 {"Ocarina", WHISTLE}
#endif
#if MM_FIT_ORGAN
#define FIT_P16 {"Drawbar Organ", DRAWBAR}
#else
#define FIT_P16 {"Drawbar Organ", ORGAN}
#endif
#if MM_FIT_ORGAN
#define FIT_P17 {"Perc. Organ", PERCORG}
#else
#define FIT_P17 {"Perc. Organ", ORGAN}
#endif
#if MM_FIT_ORGAN
#define FIT_P18 {"Rock Organ", ROCKORG}
#else
#define FIT_P18 {"Rock Organ", 0, p_rockorg}
#endif
#if MM_FIT_ORGAN
#define FIT_P19 {"Church Organ", CHURCH}
#else
#define FIT_P19 {"Church Organ", ORGAN}
#endif
#if MM_FIT_ORGAN
#define FIT_P20 {"Reed Organ", REEDORG}
#else
#define FIT_P20 {"Reed Organ", ORGAN}
#endif
#if MM_FIT_ORGAN
#define FIT_P21 {"Accordion", ACCORD}
#else
#define FIT_P21 {"Accordion", ORGAN}
#endif
#if MM_FIT_ORGAN
#define FIT_P22 {"Harmonica", HARMON}
#else
#define FIT_P22 {"Harmonica", ORGAN}
#endif
#if MM_FIT_ORGAN
#define FIT_P23 {"Bandoneon", BANDON}
#else
#define FIT_P23 {"Bandoneon", ORGAN}
#endif
#if MM_FIT_LEAD
#define FIT_P80 {"Square Lead", SQUARE}
#else
#define FIT_P80 {"Square Lead", WHISTLE}
#endif
#if MM_FIT_LEAD
#define FIT_P81 {"Saw Lead", SAWLEAD}
#else
#define FIT_P81 {"Saw Lead", BRASS}
#endif
#if MM_FIT_LEAD
#define FIT_P82 {"Calliope Lead", CALLIOPE}
#else
#define FIT_P82 {"Calliope Lead", WOODWIND}
#endif
#if MM_FIT_LEAD
#define FIT_P83 {"Chiff Lead", CHIFF}
#else
#define FIT_P83 {"Chiff Lead", BRASS}
#endif
#if MM_FIT_LEAD
#define FIT_P84 {"Charang Lead", CHARANG}
#else
#define FIT_P84 {"Charang Lead", BRASS}
#endif
#if MM_FIT_LEAD
#define FIT_P85 {"Voice Lead", VOXLEAD}
#else
#define FIT_P85 {"Voice Lead", STRINGS}
#endif
#if MM_FIT_LEAD
#define FIT_P86 {"Fifths Lead", FIFTHS}
#else
#define FIT_P86 {"Fifths Lead", 0, p_fifthsaw}
#endif
#if MM_FIT_LEAD
#define FIT_P87 {"Bass+Lead", BASSLEAD}
#else
#define FIT_P87 {"Bass+Lead", ORGAN}
#endif
#if MM_FIT_CHROM
#define FIT_P8 {"Celesta", CELESTA}
#else
#define FIT_P8 {"Celesta", VIBES}
#endif
#if MM_FIT_CHROM
#define FIT_P9 {"Glockenspiel", GLOCK}
#else
#define FIT_P9 {"Glockenspiel", VIBES}
#endif
#if MM_FIT_CHROM
#define FIT_P10 {"Music Box", MUSICBOX}
#else
#define FIT_P10 {"Music Box", VIBES}
#endif
#if MM_FIT_CHROM
#define FIT_P11 {"Vibraphone", VIBRA}
#else
#define FIT_P11 {"Vibraphone", VIBES}
#endif
#if MM_FIT_CHROM
#define FIT_P12 {"Marimba", MARIMBA}
#else
#define FIT_P12 {"Marimba", VIBES}
#endif
#if MM_FIT_CHROM
#define FIT_P13 {"Xylophone", XYLO}
#else
#define FIT_P13 {"Xylophone", VIBES}
#endif
#if MM_FIT_CHROM
#define FIT_P14 {"Tubular Bells", TUBEBELL}
#else
#define FIT_P14 {"Tubular Bells", 0, p_tubbells}
#endif
#if MM_FIT_CHROM
#define FIT_P15 {"Dulcimer", DULCIMER}
#else
#define FIT_P15 {"Dulcimer", PIANO}
#endif
#if MM_FIT_CHROM
static const short p_fit_96[] = {Z, ATTEN, 8, I(MUSICBOX), END};   /* program 96 */
#define FIT_P96 {"Rain FX", 0, p_fit_96}
#else
#define FIT_P96 {"Rain FX", VIBES}
#endif
#if MM_FIT_CHROM
static const short p_fit_98[] = {Z, ATTEN, -145, I(CELESTA), END};   /* program 98 */
#define FIT_P98 {"Crystal FX", 0, p_fit_98}
#else
#define FIT_P98 {"Crystal FX", VIBES}
#endif
#if MM_FIT_CHROM
static const short p_fit_108[] = {Z, ATTEN, -110, I(MARIMBA), END};   /* program 108 */
#define FIT_P108 {"Kalimba", 0, p_fit_108}
#else
#define FIT_P108 {"Kalimba", VIBES}
#endif
#if MM_FIT_PADS
static const short p_fit_53[] = {Z, ATTEN, 8, I(SPACEVOX), END};   /* program 53 */
#define FIT_P53 {"Voice Oohs", 0, p_fit_53}
#else
#define FIT_P53 {"Voice Oohs", 0, p_frhorn}
#endif
#if MM_FIT_PADS
static const short p_fit_54[] = {Z, ATTEN, 182, I(HALOPAD), END};   /* program 54 */
#define FIT_P54 {"Synth Voice", 0, p_fit_54}
#else
#define FIT_P54 {"Synth Voice", 0, p_frhorn}
#endif
#if MM_FIT_PADS
#define FIT_P88 {"New Age Pad", FANTASIA}
#else
#define FIT_P88 {"New Age Pad", VIBES}
#endif
#if MM_FIT_PADS
#define FIT_P89 {"Warm Pad", WARMPAD}
#else
#define FIT_P89 {"Warm Pad", PAD}
#endif
#if MM_FIT_PADS
#define FIT_P90 {"Polysynth Pad", POLYPAD}
#else
#define FIT_P90 {"Polysynth Pad", 0, p_polypad}
#endif
#if MM_FIT_PADS
#define FIT_P91 {"Choir Pad", SPACEVOX}
#else
#define FIT_P91 {"Choir Pad", STRINGS}
#endif
#if MM_FIT_PADS
#define FIT_P92 {"Bowed Pad", BOWGLASS}
#else
#define FIT_P92 {"Bowed Pad", WHISTLE}
#endif
#if MM_FIT_PADS
#define FIT_P93 {"Metallic Pad", METALPAD}
#else
#define FIT_P93 {"Metallic Pad", BRASS}
#endif
#if MM_FIT_PADS
#define FIT_P94 {"Halo Pad", HALOPAD}
#else
#define FIT_P94 {"Halo Pad", PAD}
#endif
#if MM_FIT_PADS
#define FIT_P95 {"Sweep Pad", SWEEPPAD}
#else
#define FIT_P95 {"Sweep Pad", 0, p_sweep}
#endif
#if MM_FIT_PADS
static const short p_fit_99[] = {Z, ATTEN, -65, I(SWEEPPAD), END};   /* program 99 */
#define FIT_P99 {"Atmosphere FX", 0, p_fit_99}
#else
#define FIT_P99 {"Atmosphere FX", GUITAR}
#endif
#if MM_FIT_PADS
static const short p_fit_100[] = {Z, G_VIBLFO_FREQ, -1183, G_VIBLFO_PITCH, 10, ATTEN, 140, I(BRIGHT), Z, G_VIBLFO_FREQ, -886, G_VIBLFO_PITCH, 10, ATTEN, 140, FINE, 6, I(BRIGHT), END};   /* program 100 */
#define FIT_P100 {"Brightness FX", 0, p_fit_100}
#else
#define FIT_P100 {"Brightness FX", STRINGS}
#endif
#if MM_FIT_PADS
static const short p_fit_101[] = {Z, ATTEN, 5, I(BOWGLASS), END};   /* program 101 */
#define FIT_P101 {"Goblins FX", 0, p_fit_101}
#else
#define FIT_P101 {"Goblins FX", WHISTLE}
#endif
#if MM_FIT_PADS
static const short p_fit_102[] = {Z, ATTEN, -18, I(SPACEVOX), END};   /* program 102 */
#define FIT_P102 {"Echoes FX", 0, p_fit_102}
#else
#define FIT_P102 {"Echoes FX", STRINGS}
#endif
#if MM_FIT_PADS
static const short p_fit_103[] = {Z, ATTEN, -72, I(FANTASIA), END};   /* program 103 */
#define FIT_P103 {"Sci-fi FX", 0, p_fit_103}
#else
#define FIT_P103 {"Sci-fi FX", 0, p_scifi}
#endif
#if MM_FIT_PERC
#define FIT_P112 {"Tinkle Bell", TINKLE}
#else
#define FIT_P112 {"Tinkle Bell", VIBES}
#endif
#if MM_FIT_PERC
#define FIT_P113 {"Agogo", AGOGO}
#else
#define FIT_P113 {"Agogo", VIBES}
#endif
#if MM_FIT_PERC
#define FIT_P114 {"Steel Drums", STEELDRUM}
#else
#define FIT_P114 {"Steel Drums", VIBES}
#endif
#if MM_FIT_PERC
#define FIT_P117 {"Melodic Tom", MELTOM}
#else
#define FIT_P117 {"Melodic Tom", PIANO}
#endif
#if MM_FIT_PERC
#define FIT_P115 {"Woodblock", WOODBLK}
#else
#define FIT_P115 {"Woodblock", VIBES}
#endif
#if MM_FIT_PERC
#define FIT_P116 {"Taiko Drum", TAIKO}
#else
#define FIT_P116 {"Taiko Drum", PIANO}
#endif
#if MM_FIT_PERC
#define FIT_P118 {"Synth Drum", SYNDRUM}
#else
#define FIT_P118 {"Synth Drum", PIANO}
#endif
#if MM_FIT_SFX
#define FIT_P120 {"Gtr Fret Noise", FRETNOISE}
#else
#define FIT_P120 {"Gtr Fret Noise", 0, p_harmonic}
#endif
#if MM_FIT_SFX
static const short p_fit_121[] = {Z, I(BREATHNZ), Z, I(BREATHPF), END};   /* program 121 */
#define FIT_P121 {"Breath Noise", 0, p_fit_121}
#else
#define FIT_P121 {"Breath Noise", 0, p_breath}
#endif
#if MM_FIT_SFX
#define FIT_P122 {"Seashore", SEASHORE}
#else
#define FIT_P122 {"Seashore", 0, p_sea}
#endif
#if MM_FIT_SFX
#define FIT_P123 {"Bird Tweet", BIRDT}
#else
#define FIT_P123 {"Bird Tweet", 0, p_bird}
#endif
#if MM_FIT_SFX
#define FIT_P124 {"Telephone", PHONE}
#else
#define FIT_P124 {"Telephone", 0, p_bird}
#endif
#if MM_FIT_SFX
#define FIT_P125 {"Helicopter", HELI}
#else
#define FIT_P125 {"Helicopter", 0, p_applause}
#endif
#if MM_FIT_SFX
#define FIT_P126 {"Applause", APPLAUSE}
#else
#define FIT_P126 {"Applause", 0, p_applause}
#endif
#if MM_FIT_SFX
#define FIT_P127 {"Gunshot", GUNSHOT}
#else
#define FIT_P127 {"Gunshot", DRUMS}
#endif
#if MM_FIT_DRUMS
#define FIT_P119 {"Reverse Cymbal", REVCYMB}
#else
#define FIT_P119 {"Reverse Cymbal", 0, p_revcymb}
#endif
/*</fit-presets>*/
static const PresetDef gm[128] = {
    FIT_P0, FIT_P1, FIT_P2,
    FIT_P3, FIT_P4, FIT_P5,
    FIT_P6, FIT_P7,
    FIT_P8, FIT_P9, FIT_P10, FIT_P11,
    FIT_P12, FIT_P13, FIT_P14, FIT_P15,
    FIT_P16, FIT_P17, FIT_P18,
    FIT_P19, FIT_P20, FIT_P21,
    FIT_P22, FIT_P23,
    FIT_P24, FIT_P25, FIT_P26,
    FIT_P27, FIT_P28, FIT_P29,
    FIT_P30, FIT_P31,
    FIT_P32, FIT_P33, FIT_P34,
    FIT_P35, FIT_P36, FIT_P37,
    FIT_P38, FIT_P39,
    FIT_P40, FIT_P41, FIT_P42, FIT_P43,
    FIT_P44, FIT_P45, FIT_P46, FIT_P47,
    FIT_P48, FIT_P49, FIT_P50,
    FIT_P51, FIT_P52, FIT_P53,
    FIT_P54, FIT_P55,
    FIT_P56, FIT_P57, FIT_P58,
    FIT_P59, FIT_P60, FIT_P61,
    FIT_P62, FIT_P63,
    FIT_P64, FIT_P65, FIT_P66,
    FIT_P67, FIT_P68, FIT_P69,
    FIT_P70, FIT_P71,
    FIT_P72, FIT_P73, FIT_P74, FIT_P75,
    FIT_P76, FIT_P77, FIT_P78, FIT_P79,
    FIT_P80, FIT_P81, FIT_P82,
    FIT_P83, FIT_P84, FIT_P85,
    FIT_P86, FIT_P87,
    FIT_P88, FIT_P89, FIT_P90,
    FIT_P91, FIT_P92, FIT_P93,
    FIT_P94, FIT_P95,
    FIT_P96, FIT_P97, FIT_P98,
    FIT_P99, FIT_P100, FIT_P101,
    FIT_P102, FIT_P103,
    FIT_P104, FIT_P105, FIT_P106, FIT_P107,
    FIT_P108, FIT_P109, FIT_P110, FIT_P111,
    FIT_P112, FIT_P113, FIT_P114, FIT_P115,
    FIT_P116, FIT_P117, FIT_P118,
    FIT_P119,
    FIT_P120, FIT_P121,
    FIT_P122, FIT_P123, FIT_P124,
    FIT_P125, FIT_P126, FIT_P127,
};

/* ---------- per-program volume trim ----------
 * Level change in dB for each GM program (0 = as designed; use reductions).
 * Applied as preset attenuation, in the player and in the generated .sf2. */
static const signed char gm_vol_db[128] = {
    [87] = -3,                                    /* bass + lead */
/*<fit-voltrims>*/
#if !MM_FIT_PIANO
    [0] = -2, [1] = -2, [2] = -2, [6] = -5, [7] = -3,
#endif
#if !MM_FIT_GUITAR
    [24] = 2, [26] = 3, [27] = -2, [28] = 2, [29] = -5, [30] = -3,
    [104] = -3, [105] = 3, [106] = -3,
#endif
#if !MM_FIT_BASS
    [32] = 2, [34] = -2, [35] = 1, [36] = 2, [37] = -3, [38] = 2,
    [39] = 3,
#endif
#if !MM_FIT_STRINGS
    [40] = -4, [41] = -4, [42] = -4, [43] = -5, [44] = -6, [45] = -3,
    [46] = 5, [47] = -2, [48] = -8, [49] = -7, [50] = -12, [51] = -3,
    [110] = -6,
#endif
#if !MM_FIT_BRASS
    [56] = -6, [57] = -6, [58] = -5, [59] = -10, [60] = 5, [61] = -7,
    [62] = -2, [63] = -4,
#endif
#if !MM_FIT_REED
    [64] = -8, [65] = -8, [66] = -7, [67] = -31, [68] = -6, [69] = -6,
    [70] = -7, [71] = -7, [109] = -7, [111] = -7,
#endif
#if !MM_FIT_PIPE
    [72] = -3, [73] = -4, [74] = -3, [75] = -5, [76] = -4, [77] = -2,
    [78] = -23,
#endif
#if !MM_FIT_ORGAN
    [19] = -2, [21] = -2, [23] = -3,
#endif
#if !MM_FIT_LEAD
    [81] = 2, [83] = 2, [84] = -2, [85] = -2, [87] = 7,
#endif
#if !MM_FIT_CHROM
    [8] = -9, [9] = -6, [10] = -3, [12] = -5, [13] = -6, [14] = -4,
    [96] = -3, [98] = -4,
#endif
#if !MM_FIT_PADS
    [88] = -4, [89] = -3, [90] = -3, [91] = -5, [92] = -7, [94] = 2,
    [95] = -4, [99] = 2, [100] = -3, [101] = -4, [102] = -4, [103] = 2,
#endif
#if !MM_FIT_PERC
    [112] = -5, [113] = -6, [115] = -5, [116] = 4, [118] = 3,
#endif
#if !MM_FIT_SFX
    [120] = -7, [121] = -6, [122] = 3, [123] = -4, [124] = -7, [125] = -9,
    [126] = -11,
#endif
#if !MM_FIT_DRUMS
    [119] = -18,
#endif
/*</fit-voltrims>*/
};

/* ---------- drum choke groups ----------
 * Drum keys with the same nonzero group cut each other off, like a real
 * hi-hat: a closed or pedal hi-hat stops a ringing open one.  Written to the
 * .sf2 as SF2 "exclusive class". */
static const unsigned char gm_drum_excl[128] = {
    [42] = 1, [44] = 1, [46] = 1,                 /* closed / pedal / open hi-hat */
    [71] = 2, [72] = 2,                           /* short / long whistle */
    [73] = 3, [74] = 3,                           /* short / long guiro */
    [78] = 4, [79] = 4,                           /* mute / open cuica */
    [80] = 5, [81] = 5,                           /* mute / open triangle */
};

/* dB -> attenuation generator units: 10 cB per dB, and players (FluidSynth,
   EMU, this one) scale the attenuation generator by 0.4 */
#define GM_DB_TO_ATTEN(db) (-(db) * 25)

/* noise sample: 22050 Hz, decaying burst then a steady loop */
#define GM_NOISE_RATE 22050
#define GM_NOISE_LEN  4366
#define GM_NOISE_LS   2873
#define GM_NOISE_LE   4358

/* fitted noise colours (W_NZ0 ..): white noise through a 2nd-order highpass
   at gm_nz_hp[k] Hz, plus the white noise itself gm_nz_floor[k] dB lower (a
   floor below the cut; 0 = none), a seamless 4096-sample loop at 44.1 kHz.
   The voice's lowpass filter (and its resonance) shapes the top.  Used by
   the drums.  After the colours come the metals (W_MT_..., the cymbals'
   ring): partials measured from Tim's cymbals, gm_mt_db[] holds per metal
   the partial count, then per partial the frequency (2 bytes, Hz) and the
   level (0.5 dB steps below the strongest), each on the nearest of the
   loop's frequencies, with pseudo-random phases. */
#define GM_NZ_RATE 44100
#ifndef GM_NZ_LOOP
#define GM_NZ_LOOP 4096   /* -DGM_NZ_LOOP=2048 halves the drums' .sf2 and memory cost */
#endif
#define GM_NZ_LEN  (GM_NZ_LOOP + 8)
#define GM_NZ_RMS  4000
/*<fit-noise-data>*/
static const unsigned short gm_nz_hp[] = {   /* highpass (Hz) per colour */
#if MM_FIT_DRUMS
    300, 1200, 2500,
#endif
#if MM_FIT_DRUMS2
    6000,
#endif
    0};
static const unsigned char gm_nz_floor[] = {   /* white floor, dB below (0 = none) */
#if MM_FIT_DRUMS
    0, 20, 20,
#endif
#if MM_FIT_DRUMS2
    20,
#endif
    0};
#define GM_MT_COUNT (0 + (MM_FIT_DRUMS ? 3 : 0) + (MM_FIT_DRUMS2 ? 2 : 0))   /* metals */
#define GM_NZ_COUNT (0 + (MM_FIT_DRUMS ? 3 : 0) + (MM_FIT_DRUMS2 ? 1 : 0))   /* colours; the metals follow */
static const unsigned char gm_mt_db[] = {   /* metals: kind, count, bandwidth, then Hz (2 bytes) and 0.5 dB steps per partial */
#if MM_FIT_DRUMS
    /* DCRASH */ 2, 250, 0, 0, 172, 66, 233, 0, 178, 81, 217, 0, 231, 87, 183, 0, 248, 86, 197, 1, 2, 87, 47, 1, 24, 84, 38, 1, 35, 37, 123, 1, 40, 65, 86, 1, 99, 53, 204, 1, 121, 55, 99, 1, 126, 38, 61, 1, 132, 34, 22, 1, 153, 53, 211, 1, 185, 48, 202, 2, 26, 43, 45, 2, 32, 36, 40, 2, 48, 42, 209, 2, 53, 51, 190, 2, 64, 32, 47, 2, 69, 40, 67, 2, 75, 33, 55, 2, 80, 34, 46, 2, 91, 30, 54, 2, 134, 38, 49, 2, 150, 38, 113, 2, 161, 32, 187, 2, 166, 38, 143, 2, 177, 38, 153, 2, 226, 41, 199, 2, 231, 33, 178, 2, 242, 39, 51, 2, 252, 38, 246, 3, 2, 39, 60, 3, 7, 20, 46, 3, 18, 32, 214, 3, 23, 35, 45, 3, 29, 39, 188, 3, 34, 30, 133, 3, 39, 34, 252, 3, 45, 39, 246, 3, 56, 32, 43, 3, 61, 39, 9, 3, 255, 34, 235, 4, 4, 33, 75, 4, 20, 39, 240, 4, 26, 33, 4, 4, 31, 35, 85, 4, 123, 39, 23, 4, 166, 41, 91, 4, 214, 43, 154, 4, 236, 35, 17, 5, 82, 36, 78, 5, 87, 39, 121, 5, 130, 45, 138, 5, 238, 37, 242, 5, 254, 43, 125, 6, 14, 36, 210, 6, 20, 45, 97, 6, 25, 46, 228, 6, 31, 46, 142, 6, 106, 39, 137, 6, 111, 27, 237, 6, 117, 38, 46, 6, 176, 29, 86, 6, 192, 44, 129, 6, 219, 39, 11, 7, 33, 42, 166, 7, 38, 43, 5, 7, 49, 31, 234, 7, 54, 43, 56, 7, 60, 38, 229, 7, 71, 38, 240, 7, 81, 30, 155, 7, 211, 39, 103, 7, 216, 38, 139, 8, 57, 42, 250, 8, 84, 37, 249, 8, 89, 43, 231, 8, 154, 46, 139, 8, 170, 41, 107, 8, 175, 29, 157, 8, 240, 27, 64, 9, 0, 30, 235, 9, 22, 44, 146, 9, 32, 23, 232, 9, 38, 11, 16, 9, 43, 15, 98, 9, 49, 22, 49, 9, 54, 20, 196, 9, 59, 28, 216, 9, 118, 38, 62, 9, 242, 34, 235, 10, 19, 34, 64, 10, 29, 37, 159, 10, 89, 14, 22, 10, 175, 27, 138, 10, 180, 33, 185, 10, 185, 23, 119, 10, 234, 36, 215, 11, 16, 35, 152, 11, 26, 29, 242, 11, 48, 19, 170, 11, 59, 19, 64, 11, 134, 27, 215, 11, 145, 24, 108, 11, 236, 22, 171, 12, 18, 26, 170, 12, 34, 38, 168, 12, 66, 39, 128, 12, 72, 27, 55, 12, 83, 25, 119, 12, 88, 25, 144, 12, 93, 32, 185, 12, 147, 30, 249, 12, 158, 3, 211, 12, 233, 27, 179, 13, 63, 39, 145, 13, 74, 22, 52, 13, 85, 17, 84, 13, 112, 36, 80, 13, 133, 30, 80, 14, 1, 25, 74, 14, 12, 31, 198, 14, 23, 28, 89, 14, 28, 37, 240, 14, 98, 25, 200, 14, 109, 36, 208, 14, 184, 19, 178, 14, 195, 38, 88, 14, 249, 25, 85, 15, 20, 33, 30, 15, 25, 37, 168, 15, 47, 31, 51, 15, 52, 39, 20, 15, 58, 19, 246, 15, 68, 0, 56, 15, 111, 36, 5, 15, 122, 28, 152, 15, 127, 30, 188, 15, 144, 17, 196, 15, 149, 27, 164, 15, 165, 31, 250, 15, 187, 27, 140, 15, 192, 26, 240, 15, 208, 32, 175, 15, 214, 36, 89, 15, 251, 10, 160, 16, 1, 16, 189, 16, 6, 39, 56, 16, 11, 38, 218, 16, 17, 9, 210, 16, 22, 23, 243, 16, 28, 20, 39, 16, 38, 38, 42, 16, 92, 34, 69, 16, 103, 5, 54, 16, 108, 5, 217, 16, 114, 24, 254, 16, 119, 23, 227, 16, 184, 14, 39, 16, 189, 22, 197, 16, 194, 23, 180, 16, 200, 24, 244, 16, 205, 39, 107, 16, 211, 34, 209, 16, 232, 27, 39, 16, 243, 29, 57, 17, 62, 36, 24, 17, 84, 33, 162, 17, 89, 39, 1, 17, 148, 20, 211, 17, 170, 32, 122, 17, 181, 14, 143, 17, 186, 16, 98, 17, 192, 18, 2, 17, 197, 25, 32, 17, 202, 33, 186, 17, 208, 32, 26, 17, 213, 14, 109, 17, 224, 37, 28, 17, 229, 30, 70, 17, 235, 4, 249, 17, 240, 24, 116, 17, 245, 35, 228, 18, 0, 29, 187, 18, 5, 37, 180, 18, 32, 29, 86, 18, 75, 35, 226, 18, 81, 35, 229, 18, 86, 29, 71, 18, 151, 36, 169, 18, 172, 23, 79, 18, 210, 30, 110, 19, 13, 24, 182, 19, 19, 14, 246, 19, 62, 25, 248, 19, 67, 23, 162, 19, 78, 32, 83, 19, 89, 33, 84, 19, 94, 20, 37, 19, 175, 32, 243, 19, 191, 37, 228, 19, 218, 22, 149, 19, 223, 38, 32, 20, 26, 25, 209, 20, 32, 36, 38, 20, 118, 34, 103, 20, 139, 23, 236, 20, 156, 32, 69, 20, 161, 27, 90, 20, 172, 28, 227, 20, 177, 37, 41, 20, 183, 20, 109, 21, 2, 25, 91, 21, 104, 24, 105, 21, 115, 38, 49, 21, 217, 32, 4, 21, 223, 22, 223, 21, 244, 36, 231, 21, 255, 18, 166, 22, 139, 38, 1, 22, 150, 35, 21, 22, 225, 37, 156, 24, 47, 33, 157, 27, 167, 38, 39, 29, 215, 28, 99, 29, 247, 34, 96, 30, 110, 37, 185, 30, 212, 39, 111, 31, 31, 35, 109, 32, 120, 38, 221, 32, 152, 38, 153, 32, 195, 33, 23, 33, 235, 25, 139, 34, 1, 35, 66, 34, 28, 36, 81, 34, 38, 35, 159, 35, 105, 29, 217, 35, 111, 29, 94, 35, 197, 34, 122, 35, 219, 36, 31, 36, 151, 29, 195, 37, 196, 58, 50, 37, 207, 57, 68, 37, 213, 56, 68, 38, 134, 50, 130, 38, 140, 55, 105, 38, 242, 60, 139, 39, 56, 40, 120, 40, 166, 60, 169,
    /* DOHAT */ 2, 250, 0, 0, 167, 77, 130, 0, 194, 77, 121, 0, 248, 72, 135, 1, 2, 74, 138, 1, 8, 75, 123, 1, 13, 67, 229, 1, 24, 78, 64, 1, 29, 78, 107, 1, 45, 86, 167, 1, 51, 96, 226, 1, 56, 76, 220, 1, 62, 69, 52, 1, 67, 76, 5, 1, 72, 80, 123, 1, 78, 68, 33, 1, 83, 75, 58, 1, 89, 85, 119, 1, 99, 76, 188, 1, 110, 61, 86, 1, 121, 71, 51, 1, 126, 61, 182, 1, 132, 65, 148, 1, 137, 63, 9, 1, 142, 57, 188, 1, 148, 53, 191, 1, 153, 39, 82, 1, 164, 56, 158, 1, 169, 60, 71, 1, 175, 68, 234, 1, 180, 69, 27, 1, 185, 66, 53, 1, 191, 47, 115, 1, 196, 61, 117, 1, 202, 43, 15, 1, 207, 45, 209, 1, 212, 43, 165, 1, 218, 50, 39, 1, 223, 39, 236, 1, 228, 38, 65, 1, 239, 25, 54, 1, 250, 14, 102, 1, 255, 31, 182, 2, 5, 0, 194, 2, 16, 24, 68, 2, 21, 27, 221, 2, 26, 31, 135, 2, 32, 29, 28, 2, 37, 20, 199, 2, 42, 36, 250, 2, 48, 37, 182, 2, 59, 21, 242, 2, 64, 46, 155, 2, 69, 32, 193, 2, 80, 35, 248, 2, 91, 53, 91, 2, 112, 49, 92, 2, 123, 55, 154, 2, 134, 55, 11, 2, 145, 30, 107, 2, 150, 38, 70, 2, 156, 32, 240, 2, 166, 6, 193, 2, 172, 26, 251, 2, 177, 33, 8, 2, 182, 17, 123, 2, 188, 41, 84, 2, 199, 30, 255, 2, 209, 26, 182, 2, 220, 43, 70, 2, 231, 37, 20, 2, 242, 45, 29, 2, 247, 48, 230, 2, 252, 54, 70, 3, 18, 55, 194, 3, 29, 41, 186, 3, 34, 46, 62, 3, 39, 52, 214, 3, 50, 37, 89, 3, 147, 48, 7, 3, 153, 48, 49, 3, 158, 38, 19, 3, 163, 45, 57, 3, 179, 54, 202, 3, 185, 48, 173, 3, 190, 46, 248, 3, 196, 45, 169, 3, 201, 45, 71, 3, 212, 40, 37, 3, 223, 20, 56, 3, 228, 12, 71, 3, 233, 19, 11, 3, 244, 45, 226, 3, 255, 43, 226, 4, 4, 36, 246, 4, 10, 50, 34, 4, 15, 48, 142, 4, 20, 24, 225, 4, 26, 29, 212, 4, 31, 47, 152, 4, 42, 35, 152, 4, 47, 34, 228, 4, 53, 22, 31, 4, 63, 1, 53, 4, 80, 52, 64, 4, 85, 40, 63, 4, 90, 54, 17, 4, 96, 36, 165, 4, 225, 36, 69, 5, 71, 47, 40, 5, 77, 39, 229, 5, 98, 45, 67, 5, 114, 46, 4, 5, 125, 45, 107, 5, 173, 47, 53, 5, 190, 28, 159, 5, 195, 7, 182, 5, 200, 16, 85, 5, 211, 40, 178, 5, 217, 36, 237, 6, 4, 44, 116, 6, 9, 47, 207, 6, 95, 22, 172, 6, 101, 43, 252, 6, 117, 48, 143, 6, 122, 43, 192, 6, 127, 20, 243, 6, 133, 46, 77, 6, 138, 46, 90, 6, 192, 44, 151, 6, 197, 48, 177, 6, 208, 37, 62, 6, 224, 44, 188, 6, 230, 46, 126, 6, 240, 41, 154, 6, 251, 41, 36, 7, 1, 46, 247, 7, 28, 45, 212, 8, 30, 39, 208, 8, 41, 44, 231, 8, 46, 43, 221, 8, 51, 37, 1, 8, 213, 37, 75, 9, 124, 36, 220, 9, 178, 36, 178, 9, 183, 34, 178, 9, 194, 19, 164, 9, 205, 24, 79, 9, 237, 23, 226, 9, 248, 32, 134, 10, 29, 31, 23, 10, 35, 28, 244, 10, 46, 28, 136, 10, 56, 38, 73, 10, 89, 31, 235, 10, 110, 39, 71, 10, 116, 26, 94, 10, 169, 24, 1, 10, 218, 36, 132, 11, 113, 38, 219, 12, 104, 35, 192, 12, 115, 27, 30, 13, 155, 24, 52, 14, 1, 34, 122, 14, 7, 25, 208, 14, 12, 11, 73, 14, 34, 16, 143, 14, 44, 10, 131, 14, 77, 10, 77, 14, 82, 13, 209, 14, 87, 36, 8, 14, 98, 36, 54, 14, 152, 22, 206, 14, 195, 37, 199, 14, 206, 26, 141, 14, 217, 38, 38, 14, 244, 33, 29, 15, 20, 39, 120, 15, 25, 38, 230, 15, 31, 29, 169, 15, 41, 37, 163, 15, 47, 39, 254, 15, 79, 29, 193, 15, 90, 38, 32, 15, 101, 20, 238, 16, 119, 31, 170, 16, 211, 27, 72, 17, 19, 21, 158, 18, 22, 35, 64, 18, 27, 38, 37, 18, 65, 27, 24, 18, 97, 26, 145, 18, 167, 33, 214, 18, 172, 16, 113, 18, 178, 22, 128, 18, 183, 33, 59, 18, 189, 39, 98, 19, 24, 41, 31, 19, 35, 34, 134, 19, 40, 32, 63, 19, 46, 36, 138, 19, 51, 22, 191, 19, 56, 20, 200, 19, 62, 38, 232, 19, 72, 33, 149, 19, 78, 42, 128, 19, 110, 35, 200, 19, 121, 11, 149, 19, 126, 36, 109, 19, 132, 42, 101, 19, 142, 35, 83, 19, 148, 26, 177, 19, 153, 7, 88, 19, 169, 41, 146, 19, 229, 28, 251, 20, 10, 34, 223, 20, 150, 21, 48, 20, 156, 36, 118, 21, 40, 28, 233, 21, 126, 29, 64, 21, 131, 34, 43, 21, 158, 40, 237, 21, 201, 41, 231, 22, 139, 39, 129, 22, 144, 29, 11, 22, 150, 40, 155, 22, 220, 27, 73, 22, 225, 32, 70, 23, 195, 38, 236, 24, 192, 42, 137, 25, 38, 38, 107, 26, 73, 42, 23, 26, 143, 42, 80, 27, 178, 42, 218, 29, 253, 35, 77, 30, 72, 38, 85, 31, 177, 42, 156, 32, 66, 35, 57, 33, 58, 26, 147, 33, 95, 31, 192, 33, 160, 39, 70, 33, 165, 41, 119, 34, 38, 41, 159, 38, 59, 54, 107, 38, 134, 40, 59, 38, 140, 57, 33, 38, 172, 44, 150, 38, 177, 55, 241, 38, 183, 50, 2, 38, 199, 46, 220, 38, 210, 58, 212,
    /* DRIDE */ 2, 250, 0, 0, 242, 83, 202, 0, 248, 66, 226, 1, 8, 73, 148, 1, 19, 74, 90, 1, 24, 62, 155, 1, 29, 46, 209, 1, 35, 62, 106, 1, 40, 67, 74, 1, 45, 47, 138, 1, 67, 41, 16, 1, 78, 51, 206, 1, 89, 34, 149, 1, 94, 45, 147, 1, 115, 49, 213, 1, 121, 18, 29, 1, 126, 36, 5, 1, 132, 47, 162, 1, 164, 34, 179, 1, 218, 51, 104, 1, 223, 46, 35, 1, 239, 42, 229, 1, 250, 39, 6, 1, 255, 40, 6, 2, 5, 41, 180, 2, 16, 51, 85, 2, 26, 26, 111, 2, 32, 42, 128, 2, 37, 24, 102, 2, 48, 43, 203, 2, 53, 29, 43, 2, 107, 35, 209, 2, 177, 38, 119, 2, 182, 42, 225, 2, 236, 33, 27, 2, 242, 27, 49, 2, 252, 47, 31, 3, 13, 42, 69, 3, 18, 38, 113, 3, 39, 25, 99, 3, 50, 33, 185, 3, 56, 52, 170, 3, 66, 54, 153, 3, 104, 44, 129, 4, 96, 18, 76, 4, 101, 51, 30, 4, 106, 43, 246, 4, 112, 45, 193, 4, 117, 49, 20, 4, 150, 54, 88, 4, 155, 52, 210, 4, 171, 52, 123, 4, 187, 48, 2, 4, 193, 37, 78, 4, 198, 56, 120, 4, 203, 35, 203, 5, 44, 37, 34, 5, 179, 55, 40, 5, 184, 51, 69, 6, 41, 48, 38, 6, 47, 33, 219, 6, 52, 57, 126, 6, 74, 39, 75, 6, 79, 55, 71, 6, 111, 53, 173, 6, 117, 41, 67, 6, 122, 15, 154, 6, 127, 52, 232, 6, 154, 56, 18, 6, 176, 52, 46, 7, 205, 49, 7, 8, 68, 51, 254, 8, 73, 42, 228, 8, 78, 45, 163, 8, 84, 38, 8, 8, 89, 31, 91, 8, 154, 53, 17, 8, 170, 50, 116, 8, 181, 4, 132, 8, 191, 54, 5, 8, 202, 50, 209, 8, 224, 57, 212, 8, 229, 34, 141, 8, 235, 47, 74, 9, 5, 16, 87, 9, 11, 54, 216, 9, 27, 46, 5, 9, 32, 30, 221, 9, 92, 47, 236, 9, 97, 43, 94, 9, 113, 40, 67, 9, 118, 2, 220, 9, 129, 44, 18, 9, 135, 31, 52, 9, 242, 36, 152, 10, 229, 31, 151, 11, 220, 33, 47, 12, 45, 39, 183, 12, 136, 45, 128, 12, 212, 44, 70, 12, 217, 46, 52, 12, 228, 20, 168, 12, 233, 43, 4, 13, 107, 33, 212, 13, 117, 45, 225, 13, 128, 29, 131, 13, 203, 41, 241, 13, 209, 44, 162, 13, 214, 25, 72, 13, 220, 42, 50, 13, 225, 36, 48, 13, 236, 30, 113, 13, 241, 36, 18, 14, 23, 28, 245, 14, 55, 27, 120, 14, 60, 29, 215, 14, 71, 18, 163, 14, 82, 46, 167, 14, 104, 11, 121, 14, 109, 21, 147, 14, 114, 21, 92, 14, 120, 31, 29, 14, 125, 41, 171, 14, 130, 33, 95, 14, 136, 16, 147, 14, 141, 31, 143, 14, 152, 44, 144, 14, 163, 33, 246, 15, 14, 16, 230, 15, 25, 43, 182, 15, 58, 26, 12, 15, 79, 43, 88, 16, 6, 46, 165, 16, 221, 19, 146, 17, 46, 41, 222, 17, 84, 21, 80, 17, 224, 26, 234, 17, 240, 38, 79, 18, 43, 36, 94, 18, 54, 26, 62, 18, 59, 33, 203, 18, 70, 37, 28, 18, 86, 46, 182, 18, 92, 46, 174, 18, 97, 44, 34, 18, 151, 23, 189, 18, 156, 35, 27, 19, 35, 15, 101, 19, 89, 21, 210, 19, 105, 30, 65, 19, 110, 23, 165, 19, 116, 24, 125, 19, 121, 28, 8, 19, 212, 36, 152, 19, 218, 34, 246, 20, 102, 34, 253, 20, 123, 23, 39, 20, 156, 35, 3, 22, 96, 31, 136, 22, 209, 30, 82, 22, 225, 30, 21, 23, 23, 18, 13, 23, 66, 20, 20, 23, 104, 35, 125, 23, 195, 0, 34, 23, 201, 35, 217, 23, 222, 32, 149, 24, 4, 35, 84, 24, 14, 29, 241, 24, 36, 24, 200, 24, 101, 23, 79, 24, 133, 36, 165, 25, 65, 25, 159, 25, 71, 26, 241, 25, 76, 28, 241, 25, 81, 36, 180, 25, 178, 17, 38, 26, 89, 36, 147, 26, 138, 34, 3, 26, 143, 28, 114, 27, 215, 12, 196, 28, 29, 32, 216, 28, 62, 37, 95, 28, 99, 29, 79, 28, 110, 15, 185, 28, 137, 35, 241, 29, 0, 31, 243, 29, 37, 20, 155, 29, 48, 14, 96, 29, 134, 36, 66, 29, 140, 21, 195, 29, 156, 36, 158, 29, 161, 30, 255, 29, 210, 22, 129, 30, 126, 37, 241, 30, 131, 17, 75, 30, 137, 17, 253, 30, 142, 28, 193, 31, 15, 36, 146, 31, 69, 19, 32, 31, 220, 35, 147, 31, 225, 10, 235, 31, 230, 7, 4, 32, 88, 17, 111, 32, 147, 32, 57, 32, 152, 37, 221, 32, 190, 24, 10, 33, 68, 12, 66, 34, 60, 32, 246, 34, 65, 36, 184, 34, 168, 37, 56, 34, 173, 28, 193, 34, 184, 20, 234, 34, 189, 35, 237, 34, 243, 35, 246, 35, 197, 37, 136, 36, 33, 30, 28, 36, 38, 35, 129, 36, 43, 32, 47, 37, 51, 32, 148, 37, 89, 35, 36, 37, 153, 12, 177, 37, 159, 42, 29, 37, 250, 33, 68, 38, 0, 40, 198, 38, 5, 33, 31, 38, 10, 47, 45, 38, 21, 46, 109, 38, 86, 23, 90, 38, 91, 39, 225, 38, 199, 38, 255, 39, 24, 45, 93, 39, 244, 30, 184, 40, 91, 46, 212, 40, 101, 35, 243, 40, 150, 47, 252, 40, 155, 20, 2, 40, 161, 41, 122, 41, 125, 44, 201, 41, 131, 44, 238, 41, 136, 45, 91, 42, 15, 46, 97, 42, 25, 37, 119, 42, 36, 24, 5, 42, 42, 33, 123, 42, 47, 37, 205, 42, 79, 39, 98, 43, 17, 42, 180, 43, 33, 40, 166, 43, 178, 42, 204, 43, 222, 40, 160,
#endif
#if MM_FIT_DRUMS2
    /* BELL */ 0, 48, 0, 1, 50, 37, 1, 91, 51, 1, 122, 24, 1, 163, 45, 1, 240, 38, 2, 30, 23, 2, 175, 34, 2, 247, 17, 3, 50, 22, 4, 11, 41, 4, 95, 28, 4, 196, 45, 5, 47, 49, 5, 145, 32, 6, 45, 41, 6, 83, 28, 6, 144, 5, 6, 174, 27, 6, 220, 0, 8, 144, 26, 8, 192, 11, 8, 233, 50, 10, 226, 14, 11, 64, 25, 11, 135, 47, 11, 168, 18, 11, 227, 34, 12, 13, 12, 12, 59, 14, 12, 187, 17, 12, 219, 8, 13, 107, 50, 13, 223, 39, 14, 159, 29, 15, 12, 20, 15, 63, 34, 16, 215, 46, 17, 190, 28, 18, 187, 50, 19, 68, 47, 21, 7, 40, 24, 34, 28, 24, 204, 29, 27, 231, 51, 31, 48, 47, 33, 226, 50, 36, 19, 42, 36, 226, 51,
    /* DCHINA */ 2, 250, 0, 0, 156, 74, 243, 0, 161, 67, 54, 0, 172, 33, 118, 0, 178, 79, 8, 0, 188, 70, 167, 0, 194, 78, 97, 0, 199, 35, 252, 0, 205, 52, 208, 0, 210, 58, 23, 0, 221, 22, 80, 0, 231, 9, 191, 0, 237, 49, 210, 0, 248, 71, 67, 0, 253, 66, 46, 1, 2, 63, 143, 1, 13, 77, 244, 1, 19, 49, 156, 1, 24, 42, 201, 1, 29, 74, 172, 1, 78, 49, 27, 1, 132, 40, 2, 1, 137, 47, 86, 1, 142, 61, 80, 1, 175, 68, 116, 1, 180, 68, 27, 1, 223, 60, 35, 1, 228, 46, 1, 2, 199, 60, 251, 2, 204, 63, 123, 2, 242, 58, 118, 2, 252, 47, 43, 3, 18, 58, 196, 3, 29, 51, 41, 3, 39, 58, 108, 3, 56, 64, 250, 3, 72, 67, 24, 3, 77, 60, 39, 3, 83, 37, 187, 3, 93, 60, 58, 3, 99, 61, 18, 3, 104, 48, 74, 3, 109, 41, 215, 3, 115, 50, 182, 3, 126, 7, 246, 3, 136, 19, 133, 3, 142, 17, 168, 3, 147, 42, 128, 3, 153, 19, 220, 3, 163, 45, 229, 3, 169, 44, 172, 3, 174, 43, 60, 3, 190, 33, 20, 3, 201, 7, 33, 3, 212, 37, 81, 3, 223, 18, 9, 3, 233, 58, 184, 3, 244, 36, 62, 4, 10, 45, 74, 4, 15, 51, 130, 4, 20, 46, 5, 4, 26, 56, 58, 4, 31, 52, 73, 4, 42, 33, 6, 4, 47, 28, 130, 4, 53, 12, 67, 4, 63, 45, 87, 4, 69, 31, 0, 4, 74, 32, 102, 4, 80, 63, 80, 4, 85, 52, 190, 4, 90, 60, 203, 4, 96, 53, 209, 4, 101, 65, 120, 4, 106, 40, 153, 4, 112, 41, 189, 4, 117, 28, 229, 4, 123, 30, 43, 4, 128, 21, 222, 4, 133, 23, 53, 4, 144, 25, 32, 4, 150, 33, 211, 4, 155, 7, 19, 4, 160, 3, 180, 4, 166, 2, 155, 4, 171, 10, 189, 4, 176, 25, 244, 4, 182, 31, 241, 4, 193, 8, 233, 4, 236, 32, 138, 5, 1, 21, 102, 5, 7, 29, 143, 5, 44, 25, 161, 5, 50, 13, 254, 5, 55, 30, 114, 5, 60, 25, 186, 5, 66, 30, 125, 5, 77, 25, 78, 5, 104, 3, 238, 5, 120, 21, 197, 5, 125, 9, 42, 5, 130, 24, 52, 5, 141, 11, 1, 5, 152, 25, 94, 5, 157, 19, 253, 5, 163, 19, 243, 5, 168, 5, 194, 5, 173, 5, 62, 5, 179, 9, 138, 5, 190, 10, 93, 5, 195, 33, 241, 5, 206, 27, 78, 5, 222, 28, 206, 5, 227, 29, 158, 5, 238, 26, 198, 6, 4, 19, 91, 6, 9, 23, 162, 6, 14, 23, 163, 6, 25, 14, 58, 6, 31, 30, 168, 6, 36, 12, 206, 6, 79, 11, 212, 6, 84, 29, 152, 6, 90, 26, 49, 6, 101, 29, 92, 6, 106, 22, 69, 6, 117, 23, 167, 6, 122, 16, 80, 6, 133, 15, 127, 6, 144, 22, 127, 6, 160, 14, 155, 6, 165, 33, 238, 6, 176, 4, 47, 6, 197, 18, 164, 6, 203, 25, 186, 6, 208, 26, 195, 6, 240, 31, 236, 6, 246, 13, 168, 7, 6, 12, 25, 7, 38, 28, 17, 7, 54, 25, 123, 7, 71, 29, 189, 7, 76, 27, 119, 7, 103, 30, 22, 7, 200, 23, 79, 7, 243, 22, 108, 7, 254, 0, 226, 8, 8, 29, 226, 8, 25, 32, 211, 8, 30, 27, 128, 8, 41, 31, 153, 8, 46, 26, 167, 8, 57, 33, 223, 8, 121, 22, 221, 8, 127, 32, 158, 8, 175, 25, 9, 8, 181, 33, 194, 8, 186, 30, 80, 8, 235, 33, 232, 8, 251, 25, 183, 9, 27, 27, 137, 9, 49, 30, 111, 9, 54, 27, 84, 9, 70, 33, 10, 9, 75, 25, 34, 9, 86, 18, 107, 9, 124, 31, 128, 9, 151, 23, 114, 9, 156, 29, 97, 9, 162, 27, 215, 9, 183, 32, 147, 9, 194, 28, 221, 9, 199, 26, 10, 9, 205, 21, 245, 9, 253, 29, 210, 10, 19, 23, 146, 10, 24, 30, 180, 10, 29, 23, 2, 10, 94, 22, 187, 10, 164, 32, 89, 10, 202, 14, 224, 10, 223, 25, 146, 10, 229, 25, 163, 10, 255, 3, 76, 11, 10, 18, 14, 11, 16, 20, 120, 11, 129, 32, 227, 11, 139, 29, 141, 11, 156, 22, 118, 11, 161, 11, 237, 11, 188, 21, 118, 12, 7, 26, 155, 12, 13, 26, 69, 12, 23, 27, 169, 12, 45, 13, 194, 12, 104, 30, 95, 12, 115, 25, 219, 12, 120, 25, 122, 12, 228, 29, 191, 12, 233, 23, 4, 13, 20, 32, 138, 13, 31, 26, 136, 13, 182, 26, 75, 13, 225, 24, 126, 13, 247, 17, 153, 14, 7, 31, 183, 14, 12, 32, 117, 14, 55, 31, 114, 14, 82, 32, 117, 14, 104, 30, 157, 14, 136, 28, 57, 14, 174, 31, 46, 14, 184, 28, 233, 14, 190, 27, 51, 15, 14, 24, 128, 15, 36, 30, 246, 15, 41, 32, 213, 15, 106, 25, 42, 15, 165, 32, 127, 15, 197, 27, 71, 17, 213, 28, 56, 18, 199, 41, 145, 18, 205, 26, 229, 18, 215, 17, 203, 18, 221, 35, 177, 18, 226, 21, 137, 18, 242, 28, 148, 19, 13, 23, 165, 19, 24, 38, 200, 19, 153, 41, 102, 19, 239, 41, 158, 19, 245, 36, 232, 20, 64, 31, 179, 20, 91, 37, 186, 20, 102, 30, 21, 20, 107, 38, 81, 21, 104, 41, 104, 26, 143, 40, 106, 26, 181, 41, 175, 27, 237, 36, 38, 28, 24, 34, 89, 28, 29, 36, 124, 28, 35, 37, 192, 37, 164, 65, 136, 37, 175, 66, 196, 38, 123, 66, 104, 38, 247, 49, 103, 39, 255, 67, 103, 40, 74, 60, 35, 41, 77, 65, 80, 41, 141, 69, 86,
#endif
    0};
/*</fit-noise-data>*/

/* ---------- zone table parsing ---------- */
typedef struct { int op, val; } GmGen;
typedef struct { GmGen g[24]; int n; } GmZone;
#define GM_MAXZONES 96   /* zones per instrument (the fitted drum kit has the most) */

static int gm_parse_zones(const short *def, GmZone *zs) {
    int nz = -1;
    for (const short *p = def; *p != END; ) {
        if (*p == Z) { zs[++nz].n = 0; p++; continue; }
        zs[nz].g[zs[nz].n].op = p[0];
        zs[nz].g[zs[nz].n].val = p[1];
        zs[nz].n++;
        p += 2;
    }
    return nz + 1;
}
static int gm_zget(const GmZone *z, int op, int *v) {
    for (int i = 0; i < z->n; i++) if (z->g[i].op == op) { *v = z->g[i].val; return 1; }
    return 0;
}
static int gm_zone_has(const GmZone *z, int op) { int v; return gm_zget(z, op, &v); }

/* one point of a tonal wave: t in cycles, r = remaining attack (1 -> 0) */
static double gm_wave_point(int w, int nh, double t, double r) {
    const WaveDef wdv = gm_wave(w), *wd = &wdv;
    double v = 0;
    for (int h = 1; h <= nh; h++) {
        double a, p;
        if (wd->db) {
            if (wd->db[h - 1] == 255) continue;
            a = pow(10, -wd->db[h - 1] / 40.0);
            p = wd->ph8 ? 2 * M_PI * wd->ph8[h - 1] / 256.0
              : wd->randph ? 2 * M_PI * ((h * 2654435761u >> 16 & 0xffff) / 65536.0)
                           : M_PI * h * h / wd->nharm;
        }
        else if (wd->amp) { a = wd->amp[h - 1]; p = h <= 8 ? wd->phase[h - 1] : 0; }
        else { a = 1.0 / h; p = -M_PI / 2; }      /* sawtooth */
        if (h > 1) a *= 1 + wd->atk_bright * r;
        v += a * cos(2 * M_PI * h * t + p);
    }
    return v * (1 + wd->atk_gain * r);
}

/* harmonics allowed for band b so its top note stays below 0.45 * rate */
static int gm_band_harmonics(int w, int b, double rate) {
    int top = band_top[b];
    if (w < W_FIT0 && top < 64) top = 64;      /* the original waves: as before, one band up to E4 */
    double ftop = 440 * pow(2, (top - 69) / 12.0);
    int nh = (int)(0.45 * rate / ftop);
    if (nh > gm_wave(w).nharm) nh = gm_wave(w).nharm;
    return nh < 1 ? 1 : nh;
}

static int gm_band_for(double note) {
    for (int b = 0; b < NBANDS; b++) if (note <= band_top[b] + .5) return b;
    return NBANDS - 1;
}

/* is band b of tonal wave w played by some instrument zone?  The original
   waves are always built in all bands; a fitted wave only in the bands its
   key ranges reach (they are played in few key ranges each). */
static int gm_band_used(int w, int b) {
    if (w < W_FIT0) return 1;
    GmZone zs[GM_MAXZONES];
    for (int k = 0; k < NINST; k++) {
        int nz = gm_parse_zones(insts[k].def, zs), z0 = gm_zone_has(&zs[0], G_SAMPLE) ? 0 : 1;
        for (int z = z0; z < nz; z++) {
            int ws = -1, kr = 127 << 8, coarse = 0, fine = 0, scale = 100;
            if (z0) { gm_zget(&zs[0], G_COARSE, &coarse); gm_zget(&zs[0], G_FINE, &fine); gm_zget(&zs[0], G_SCALE, &scale); }
            gm_zget(&zs[z], G_SAMPLE, &ws);
            if (ws != w) continue;
            gm_zget(&zs[z], G_KEYRANGE, &kr); gm_zget(&zs[z], G_COARSE, &coarse);
            gm_zget(&zs[z], G_FINE, &fine); gm_zget(&zs[z], G_SCALE, &scale);
            for (int key = kr & 255; key <= kr >> 8; key++)
                if (gm_band_for(60 + (key - 60) * scale / 100.0 + coarse + fine / 100.0) == b) return 1;
        }
    }
    return 0;
}

/* metal j in gm_mt_db: m[0] = kind (0 partials played as oscillators, 1 a
   ring: noise through resonators at the partials, m[2] = their bandwidth in
   4 Hz steps, 2 a dense loop: many partials in a GM_MT_LOOP table), m[1] =
   partial count; then per partial the Hz (2 bytes) and the level (0.5 dB
   steps down), and for a dense loop its phase (1/256 turns, chosen by
   drumfit so that the loop's level stays even: no pulsing) */
#ifndef GM_MT_RATE               /* dense metals: a 0.19 s loop at 44.1 kHz, partials on a 5.4 Hz */
#define GM_MT_RATE 44100         /* grid; -DGM_MT_RATE=22050 -DGM_MT_LOOP=4096 halves the cymbals' */
#define GM_MT_LOOP 8192          /* memory and .sf2 cost (partials above about 10 kHz are left out) */
#endif
#define GM_MT_LEN  (GM_MT_LOOP + 8)
static const unsigned char *gm_metal(int j, int *n, double *bw, int *kind) {
    const unsigned char *m = gm_mt_db;
    for (int i = 0; i < j; i++) m += 3 + (m[0] == 2 ? 4 : 3) * m[1];
    *kind = m[0]; *n = m[1]; *bw = m[0] == 1 ? 4.0 * m[2] : 0;
    return m + 3;
}
/* a dense metal as a loop: its partials on the loop's grid, at their phases */
static void gm_make_dense(const unsigned char *m, int n, int16_t *s) {
    static double x[GM_MT_LOOP];
    double e = 0;
    for (int i = 0; i < GM_MT_LOOP; i++) x[i] = 0;
    for (int p = 0; p < n; p++) {
        const unsigned char *q = m + 4 * p;
        if ((q[0] << 8 | q[1]) > 0.45 * GM_MT_RATE) continue;
        int bin = (int)((q[0] << 8 | q[1]) * (double)GM_MT_LOOP / GM_MT_RATE + .5);
        double amp = pow(10, -q[2] / 40.0), ph = 2 * M_PI * q[3] / 256.0;
        double c = cos(2 * M_PI * bin / GM_MT_LOOP), sn = sin(2 * M_PI * bin / GM_MT_LOOP);
        double re = amp * cos(ph), im = amp * sin(ph);
        for (int i = 0; i < GM_MT_LOOP; i++) { x[i] += re; double r2 = re * c - im * sn; im = re * sn + im * c; re = r2; }
    }
    for (int i = 0; i < GM_MT_LOOP; i++) e += x[i] * x[i];
    e = sqrt(e / GM_MT_LOOP) + 1e-9;
    for (int i = 0; i < GM_MT_LEN; i++) {
        double v = x[i % GM_MT_LOOP] / e * GM_NZ_RMS;
        s[i] = (int16_t)gm_round(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
    }
}
/* a resonator at f Hz, bandwidth bw: y = g x - a1 y1 - a2 y2, peak gain about 1 */
static void gm_ring_coef(double f, double bw, double rate, double *a1, double *a2, double *g) {
    double r = exp(-M_PI * bw / rate), w = 2 * M_PI * f / rate;
    *a1 = -2 * r * cos(w); *a2 = r * r;
    *g = (1 - r) * sqrt(1 - 2 * r * cos(2 * w) + r * r);
}

#ifdef GM_WANT_LOOPS                  /* mksf2: the colours and metals as loops (the player makes them live) */
static void gm_make_colour(int k, int16_t *s) {
    static double x[GM_NZ_LOOP];
    if (k >= GM_NZ_COUNT) {                     /* a metal: a sum of its partials, or a ring */
        int np, kind; double bw;
        const unsigned char *m = gm_metal(k - GM_NZ_COUNT, &np, &bw, &kind);
        if (kind == 2) { gm_make_dense(m, np, s); return; }
        double e = 0;
        for (int i = 0; i < GM_NZ_LOOP; i++) x[i] = 0;
        if (bw > 0) {                           /* ring: noise through the resonators, twice round */
            static double u[GM_NZ_LOOP];
            uint32_t sd = 4711 + k;
            for (int i = 0; i < GM_NZ_LOOP; i++) { sd = sd * 1664525u + 1013904223u; u[i] = (int32_t)sd / 2147483648.0; }
            for (int p = 0; p < np; p++) {
                double a1, a2, g, y1 = 0, y2 = 0, amp = pow(10, -m[3 * p + 2] / 40.0);
                gm_ring_coef(m[3 * p] << 8 | m[3 * p + 1], bw, GM_NZ_RATE, &a1, &a2, &g);
                for (int r = 0; r < 2; r++)
                    for (int i = 0; i < GM_NZ_LOOP; i++) {
                        double y = g * u[i] - a1 * y1 - a2 * y2; y2 = y1; y1 = y;
                        if (r) x[i] += amp * y;
                    }
            }
        }
        for (int p = 0; bw == 0 && p < np; p++) {
            const unsigned char *q = m + 3 * p;
            int bin = (int)((q[0] << 8 | q[1]) * (double)GM_NZ_LOOP / GM_NZ_RATE + .5);
            double amp = pow(10, -q[2] / 40.0), ph = 2 * M_PI * ((p * 2654435761u >> 16 & 0xffff) / 65536.0);
            for (int i = 0; i < GM_NZ_LOOP; i++) x[i] += amp * sin(2 * M_PI * bin * i / GM_NZ_LOOP + ph);
        }
        for (int i = 0; i < GM_NZ_LOOP; i++) e += x[i] * x[i];
        e = sqrt(e / GM_NZ_LOOP) + 1e-9;
        for (int i = 0; i < GM_NZ_LEN; i++) {
            double v = x[i % GM_NZ_LOOP] / e * GM_NZ_RMS;
            s[i] = (int16_t)gm_round(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
        }
        return;
    }
    uint32_t seed = 777 + 31 * k;
    double w0 = 2 * M_PI * gm_nz_hp[k] / GM_NZ_RATE, al = sin(w0) / (2 * 0.7071), c = cos(w0);
    double b0 = (1 + c) / 2, b1 = -(1 + c), b2 = b0, a0 = 1 + al, a1 = -2 * c, a2 = 1 - al;
    double x1 = 0, x2 = 0, y1 = 0, y2 = 0, e = 0, fl = gm_nz_floor[k] ? pow(10, -gm_nz_floor[k] / 20.0) : 0;
    for (int i = 0; i < GM_NZ_LOOP; i++) {
        double u = 0;
        for (int j = 0; j < 4; j++) { seed = seed * 1664525u + 1013904223u; u += (seed >> 8) / 16777216.0 - .5; }
        x[i] = u;
    }
    for (int p = 0; p < 2; p++)           /* twice round: the loop joins without a click */
        for (int i = 0; i < GM_NZ_LOOP; i++) {
            double u = x[i], y = (b0 * u + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2) / a0;
            x2 = x1; x1 = u; y2 = y1; y1 = y;
            if (p) { y += fl * u; x[i] = y; e += y * y; }   /* (x[i] is read before it is replaced) */
        }
    e = sqrt(e / GM_NZ_LOOP);
    for (int i = 0; i < GM_NZ_LEN; i++) {
        double v = x[i % GM_NZ_LOOP] / e * GM_NZ_RMS;
        s[i] = (int16_t)gm_round(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
    }
}
#endif

static void gm_make_noise(int16_t *s) {
    static const float env[] = {10886, 7059, 7624, 5875, 3821, 2094, 1518, 1473, 1498, 1498};
    const int fs = GM_NOISE_RATE, len = GM_NOISE_LEN, ls = GM_NOISE_LS, le = GM_NOISE_LE;
    static double x[GM_NOISE_LEN];
    uint32_t seed = 12345;
    /* biquad lowpass ~8 kHz, Q 0.707 */
    double w0 = 2 * M_PI * 8000 / fs, al = sin(w0) / (2 * 0.7071), c = cos(w0);
    double b0 = (1 - c) / 2, b1 = 1 - c, b2 = b0, a0 = 1 + al, a1 = -2 * c, a2 = 1 - al;
    double x1 = 0, x2 = 0, y1 = 0, y2 = 0, e = 0;
    for (int i = 0; i < len; i++) {
        double u = 0;
        for (int k = 0; k < 4; k++) { seed = seed * 1664525u + 1013904223u; u += (seed >> 8) / 16777216.0 - .5; }
        double y = (b0 * u + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2) / a0;
        x2 = x1; x1 = u; y2 = y1; y1 = y;
        x[i] = y; e += y * y;
    }
    e = sqrt(e / len);
    for (int i = 0; i < len; i++) {
        double p = i / 500.0; int k = (int)p; double f = p - k;
        double g = i >= ls ? 1498 : env[k] + (env[k + 1] - env[k]) * f;
        double v = x[i] / e * g;
        s[i] = (int16_t)gm_round(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
    }
    for (int i = le; i < len; i++) s[i] = s[ls + i - le];   /* guard points = loop start */
}

#endif
