# Build wrapper for the PS4 to PS5 Converter (firmware 14.05).
#
# The prebuilt ps4-payload-sdk release zip (v0.9) does not know the
# 13.52+ firmware offsets, so a payload linked with its crt1.o dies
# before main() on newer firmware. This Makefile rebuilds crt1.o from
# the current SDK source and links the payload with gcc, so no clang
# or lld is needed.
#
# Usage:
#   make SDK_SRC=/path/to/ps4-payload-sdk-src SDK_BIN=/path/to/extracted-sdk
#   (or ./build.sh, which downloads both for you)

CC     ?= gcc
LD     ?= ld

SDK_SRC ?= $(CURDIR)/../.ps4-sdk/ps4-payload-sdk-src
SDK_BIN ?= $(CURDIR)/../.ps4-sdk/sdk-bin/ps4-payload-sdk

BUILD   := build
# The ELF name has spaces, so it is not a normal make target.
# `make` and `make verify` always rebuild it.
TARGET  := ps4 to ps5 converter (WORKING).elf

CRT_SRCS := crt.c klog.c kernel.c rtld.c patch.c mdbg.c nid.c
CRT_DIR  := $(BUILD)/crt-src

# Adds the 14.05 kernel offsets (the SDK source has 14.04 only).
CRT_PATCH := crt-1405.patch

# Freestanding flags for the CRT and the payload.
BASEFLAGS := -ffreestanding -fno-builtin -nostdlib -fPIC -fno-plt \
             -fno-stack-protector -fvisibility=default -fcf-protection=none \
             -march=btver2 -mtune=btver2 -O2

CRT_CFLAGS  := $(BASEFLAGS) -O1 -Wall -I$(CRT_DIR) \
               -isystem $(SDK_BIN)/target/include
JOKE_CFLAGS := $(BASEFLAGS) -Wall -O2 -isystem $(SDK_BIN)/target/include \
               $(EXTRA_CFLAGS)

LDFLAGS := -nostdlib -pie \
           -Wl,-T,$(SDK_BIN)/ldscripts/elf_x86_64.x \
           -Wl,--eh-frame-hdr -Wl,-z,max-page-size=0x4000 \
           -Wl,--no-warn-rwx-segments -Wl,--build-id=none -Wl,-e,_start

LDLIBS := $(BUILD)/crt1.o \
          -L $(SDK_BIN)/target/lib -Wl,-rpath-link,$(SDK_BIN)/target/lib \
          -lkernel_web -lc -lSceLibcInternal -lSceNet

.PHONY: all clean verify

all: $(BUILD)/main.o $(BUILD)/crt1.o
	$(CC) $(LDFLAGS) -o "$(TARGET)" $(BUILD)/main.o $(LDLIBS)

# Rebuild the SDK CRT from current source (has the 14.x firmware offsets),
# then apply the 14.05 patch to a copy of the CRT sources.
$(CRT_DIR)/.stamp: $(addprefix $(SDK_SRC)/crt/,$(CRT_SRCS)) $(CRT_PATCH) | $(BUILD)
	rm -rf $(CRT_DIR)
	mkdir -p $(CRT_DIR)
	cp $(SDK_SRC)/crt/*.c $(SDK_SRC)/crt/*.h $(CRT_DIR)/
	patch -p1 -d $(CRT_DIR) < $(CRT_PATCH)
	touch $@

$(BUILD)/crt1.o: $(CRT_DIR)/.stamp
	@for f in $(CRT_SRCS); do \
	  $(CC) -c $(CRT_CFLAGS) $(CRT_DIR)/$$f -o $(BUILD)/$${f%.c}.o || exit 1; \
	done
	$(LD) -r -o $@ $(addprefix $(BUILD)/,$(CRT_SRCS:.c=.o))

$(BUILD)/main.o: main.c | $(BUILD)
	$(CC) $(JOKE_CFLAGS) -c main.c -o $@

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD) "$(TARGET)"

# Quick checks that the built ELF is a valid SDK payload for 14.05.
verify: all
	@echo "== ELF header =="
	@readelf -h "$(TARGET)" | grep -E "Class|Type:|Machine:|Entry"
	@echo "== entry point matches _start =="
	@entry=$$(readelf -h "$(TARGET)" | awk '/Entry point/{print $$4}' | sed 's/^0x//; s/^0*//'); \
	 start=$$(nm "$(TARGET)" | awk '$$3=="_start"{print $$1}' | sed 's/^0*//'); \
	 echo "entry=0x$$entry _start=0x$$start"; [ "$$entry" = "$$start" ] || { echo "FAIL: entry != _start"; exit 1; }
	@echo "== needed libraries =="
	@readelf -d "$(TARGET)" | grep NEEDED
	@echo "== syscalls resolved from libkernel =="
	@nm -D --undefined-only "$(TARGET)" | grep -E "sceKernel(SendNotificationRequest|IccSetBuzzer)"
	@echo "== text present =="
	@strings "$(TARGET)" | grep -E "PS4 Joke Payload 14\.05|I ps4 your ps4"
	@echo "== CRT has 14.05 offsets =="
	@grep -q "case 0x14050000" $(CRT_DIR)/kernel.c || { echo "FAIL: no 14.05 in kernel.c"; exit 1; }
	@grep -q "case 0x1405" $(CRT_DIR)/patch.c || { echo "FAIL: no 14.05 in patch.c"; exit 1; }
	@grep -q "0x002BE3B0" $(CRT_DIR)/kernel.c && echo "kernel.c: 14.05 copyout 0x2BE3B0"
	@grep -q "0x002BE4A0" $(CRT_DIR)/kernel.c && echo "kernel.c: 14.05 copyin 0x2BE4A0"
	@objdump -d "$(TARGET)" | grep -q "14050000" || { echo "FAIL: ELF has no 14.05 kernel case"; exit 1; }
	@echo "ELF contains the 14.05 kernel case"
	@echo "OK"
