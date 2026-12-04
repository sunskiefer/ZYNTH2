#!/usr/bin/env bash
# Every voice engine on its own (test/eng_test.c), built for ARM with the plugin's own target flags (static musl) and
# run under qemu-arm: levels, tuning, every control doing something, random settings. Needs qemu-user and Zig.
#   test/arm_eng.sh [wav_dir]
set -euo pipefail
cd "$(dirname "$0")/.."
. ./build_srcs.sh
ZIG="${ZIG:-python3 -m ziglang}"
# ARCH=aarch64: the Gen2 (64-bit) code, under qemu-aarch64
if [ "${ARCH:-armv7}" = aarch64 ]; then TGT="-target aarch64-linux-musl -ffp-contract=off"; QEMU="${QEMU:-qemu-aarch64-static}"; BT=build/armeng64
else TGT="-target arm-linux-musleabihf -mcpu=generic+v7a+vfp3d16-d32-neon+thumb2 -ffp-contract=off"; QEMU="${QEMU:-qemu-arm}"; BT=build/armeng; fi
mkdir -p $BT
OBJS=""
for f in $ENG_SRCS $CHIP_SRCS test/eng_test.c; do o="$BT/$(echo $f | tr / _).o"; $ZIG cc $TGT -O2 -w -std=gnu11 -Isrc -c $f -o $o; OBJS="$OBJS $o"; done
for f in $CXX_SRCS; do o="$BT/$(echo $f | tr / _).o"; $ZIG c++ $TGT -O2 -w $CXXFLAGS_MI $CXXINCS -c $f -o $o; OBJS="$OBJS $o"; done
$ZIG c++ $TGT -static $OBJS -lm -o $BT/eng_test
$QEMU $BT/eng_test "$@"
