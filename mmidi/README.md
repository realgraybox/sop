# mmidi (bundled)

Version: v2.2.1 (API 2.2.1)

These files are `v2/mmidi.c`, `v2/mmidi.h`, `v2/mmmodel.c`, `v2/mmmodel.h` and
`LICENSE` from [mmidi](https://github.com/realgraybox/mmidi), unchanged, at
the version above (v2.2.1 is commit e5c9d50). sop builds them with
`-DMM_NO_MODELS -DMM_NO_OSS`.

To update them to another released version of mmidi:

    mmidi/update.sh v2.2.1 ../mmidi        # from a local clone of mmidi

The mmidi repository is private, so the script cannot download the files
without a clone (`mmidi/update.sh v2.2.1`). The clone needs the version's
tag: run `git fetch --tags` in it first.

The script copies the files and sets the Version line above; then rebuild,
test, and check `git diff`. mmidi's versions are listed in its
`v2/README.txt`, section 3.3.

`v1bank/` holds `v1/mksf2.c`, `v1/mksf2.h` and `v1/gm_tables.h` from the
same repository: mmidi v1's bank generator, built without its main()
(`-DMKSF2_NO_MAIN`). sop calls `mksf2_bank()` at start-up for its
built-in bank - the v1 General MIDI bank of synthesized waves, public
domain - and loads it with `mm_load_bank_mem()`. See mmidi's
`v1/README.txt`, section 4.1. update.sh copies these too when the version
has them (v2.1.2 is the first that does).

The full documentation, build options and API reference are in mmidi's
`v2/README.txt`; section 3.4 maps TinySoundFont and TinyMidiLoader calls to
mmidi.

i386 builds with SSE2 maths (`-msse2 -mfpmath=sse`) need a 16-byte aligned
stack: the Makefile adds `-mstackrealign` (gcc 4.2 and later) or
`-mpreferred-stack-boundary=4` (older gcc).
