# sop

A small, self-contained MIDI player for the Linux command line. It plays
MIDI files through a SoundFont (SF2) synthesizer and has a General MIDI
bank built in, so it needs no other files.

It is the wavetable "cousin" of [mop](https://github.com/realgraybox/mop):
where mop emulates an OPL3 FM chip for the classic AdLib sound, sop plays
sampled instruments.

## Usage

```
sop [-r N] [-s POS] [bank.sf2] file.mid

sop song.mid                   # with the built-in bank
sop bank.sf2 song.mid          # with a SoundFont of your own
sop -r 3 song.mid              # three times, without gaps
sop -r 0 song.mid              # until stopped
sop -s 1:30 song.mid           # start 1 minute 30 seconds into the song
```

| Option | Meaning |
| ------ | ------- |
| `-r N` | Play N times, gapless; 0 = until stopped |
| `-s POS` | Start at POS: seconds, `m:ss` or `h:mm:ss`; with `-r`, the first time only |

Ctrl+C stops at once.

## Building

```
make
```

makes `./sop`. It needs only a C compiler and make: no libraries, no
development packages. For a small static binary that runs on any x86 Linux,
build it with [i386-musl-kit](https://github.com/realgraybox/i386-musl-kit):

```
make CC=i386-musl-gcc
```

Sizes on x86_64 (dynamically linked, gcc 13) / i386 musl (static linked):

| Build | Size |
| ----- | ---- |
| `make` | 142 KB / 175 KB |
| `make BANK_FIT=-DMM_FIT_NONE` | 84 KB / 123 KB |

The second has a simpler built-in bank: the hand-made instruments only. Run
`make clean` before changing options. More of them can be given in `CFLAGS` in
the environment, e.g. `CFLAGS="-DMM_NO_CHORUS" make`:

| Option | Meaning |
| ------ | ------- |
| `-DMM_NO_REVERB` | Leave out the reverb |
| `-DMM_NO_CHORUS` | Leave out the chorus |
| `-DMAXVOICE=n` | Notes that can sound at once (default 64) |

The sound outputs are chosen in the Makefile: `-DAUDIO_HAVE_PULSE`,
`-DAUDIO_HAVE_OSS` and `-DAUDIO_HAVE_TINYALSA`, all three by default.

## What it plays

- Standard MIDI files, format 0, 1 and 2 (the sequences of format 2 one after
  the other), also as RIFF RMID (`.rmi`) or MacBinary, and files damaged by a
  text transfer
- SoundFont 2 banks (`.sf2`), with their own reverb and chorus levels.
  mmidi's `.sfm` banks and compressed `.sf3`/`.sfo` banks are not supported
- Files without program changes: every channel starts as General MIDI says
  (piano, channel 10 = drums)

A silence of more than 32 seconds inside a song, as damaged files can have, is
shortened. SysEx, aftertouch, lyrics and other text are ignored.

## How it works

- **MIDI and synthesis:** [mmidi](mmidi/) version 2 reads the song and plays
  it: SoundFont 2 voices with envelopes, LFOs and filters, a stereo reverb and
  a chorus.
- **Built-in bank:** all sounds are synthesized, there are no recorded
  samples. mmidi's bank generator (`mmidi/v1bank/`) makes the bank in memory at
  start-up from small tables, in about 0.2 seconds on a modern PC. As a
  finished `.sf2` it would be 487 KB. It is not made when you give a bank.
- **Sound output:** [audio](https://github.com/realgraybox/audio) (in
  `audio/`) sends 48 kHz stereo to PulseAudio/PipeWire, OSS or ALSA, whichever
  works first in that order. No sound libraries are needed. For OSS and ALSA,
  `AUDIO_OSS_DEVICE=/dev/dsp1` or `AUDIO_TINYALSA_CARD=1` in the environment
  picks another card.

`mmidi/README.md` tells which version of mmidi is bundled and how to update it.

## License

zlib, see `LICENSE`; mmidi too (`mmidi/LICENSE`). The built-in bank is public
domain. The TinyALSA part of `audio/` (`pcm.c`, `pcm.h`, `asoundlib.h`) has the
BSD license stated in those files.
