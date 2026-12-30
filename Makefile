# sop - see README.md
#
#   make                                 build ./sop
#   make CC=i386-musl-gcc                small static i386 build
#   make BANK_FIT=-DMM_FIT_NONE          smaller built-in bank (hand-made
#                                        instruments only)
#   CFLAGS="-DMM_NO_CHORUS" make         more options, see README.md

CC = gcc
BINDIR = /usr/bin
BANK_FIT ?=

TARGET_MACHINE := $(shell $(CC) -dumpmachine)

# i386 with SSE2 maths (CFLAGS="-msse2 -mfpmath=sse" in the environment) needs
# a 16-byte aligned stack: -mstackrealign on gcc 4.2 and later, else every
# frame kept 16-byte aligned (gcc 3.4 of uClibc toolchains). No cost on x87.
I386_CFLAGS = $(shell $(CC) -mstackrealign -E -x c /dev/null >/dev/null 2>&1 && echo -mstackrealign || echo -mpreferred-stack-boundary=4)

ifeq ($(findstring x86_64,$(TARGET_MACHINE)),x86_64)

else ifneq ($(findstring i386,$(TARGET_MACHINE)),)

STATIC = -static
ARCH_CFLAGS = $(I386_CFLAGS)

else ifneq ($(findstring i686,$(TARGET_MACHINE)),)

ARCH_CFLAGS = $(I386_CFLAGS)

else

$(error Unsupported target: $(TARGET_MACHINE))

endif

TARGET = sop
SRCS = sop.c mmidi/mmidi.c mmidi/mmmodel.c mmidi/v1bank/mksf2.c audio/audio.c audio/pcm.c
OBJS = $(SRCS:.c=.o)

# mmidi: .sf2 banks only (-DMM_NO_MODELS), and sop has its own audio output
# (-DMM_NO_OSS). The built-in bank is made at start-up by mmidi v1's bank
# generator (mmidi/v1bank/, no main()).
CFLAGS += -Wall -Wextra --std=gnu99 -Os -ffunction-sections -fdata-sections \
	-Wno-deprecated-declarations -I./audio -I./mmidi -I./mmidi/v1bank \
	-DAUDIO_HAVE_PULSE -DAUDIO_PULSE_APP_NAME="\"sop\"" \
	-DAUDIO_HAVE_OSS -DAUDIO_HAVE_TINYALSA \
	-DMM_NO_MODELS -DMM_NO_OSS

LDFLAGS += $(STATIC) -Wl,--gc-sections,--sort-common,-s -lm

# last of all: once CFLAGS is overridden, plain "CFLAGS +=" lines below it are ignored
override CFLAGS += $(ARCH_CFLAGS)

.PHONY: all clean install

all: $(TARGET)

# The tables in gm_tables.h use short initializers, which -Wextra warns about.
# gcc 4.1 and later can switch just that warning off; older ones (some
# uClibc toolchains) do not know the option, so that file is built without
# -Wextra instead.
NO_MFI := $(shell $(CC) -Werror -Wno-missing-field-initializers -c -x c /dev/null -o /dev/null 2>/dev/null && echo yes)
ifeq ($(NO_MFI),yes)
mmidi/v1bank/mksf2.o: CFLAGS += $(BANK_FIT) -DMKSF2_NO_MAIN -Wno-missing-field-initializers
else
mmidi/v1bank/mksf2.o: override CFLAGS := $(filter-out -Wextra -W,$(CFLAGS)) $(BANK_FIT) -DMKSF2_NO_MAIN
endif
mmidi/v1bank/mksf2.o sop.o: mmidi/v1bank/mksf2.h
mmidi/v1bank/mksf2.o: mmidi/v1bank/gm_tables.h

$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS) $(CFLAGS)

install: $(TARGET)
	install -d $(DESTDIR)$(BINDIR)
	install -m 755 $(TARGET) $(DESTDIR)$(BINDIR)/

clean:
	rm -f $(TARGET) $(OBJS)
