#!/usr/bin/env bash
# Every voice engine on its own (test/eng_test.c), built for ARM with the plugin's own target flags (static musl) and
# run under qemu-arm: levels, tuning, every control doing something, random settings. Needs qemu-user and Zig.
#   test/arm_eng.sh [wav_dir]
set -euo pipefail
cd "$(dirname "$0")/.."
. ./build_srcs.sh
ZIG="${ZIG:-python3 -m ziglang}"
TGT="-target arm-linux-musleabihf -mcpu=generic+v7a+vfp3d16-d32-neon+thumb2 -ffp-contract=off"
mkdir -p build/armeng
OBJS=""
for f in $ENG_SRCS $CHIP_SRCS test/eng_test.c; do o="build/armeng/$(echo $f | tr / _).o"; $ZIG cc $TGT -O2 -w -std=gnu11 -Isrc -c $f -o $o; OBJS="$OBJS $o"; done
for f in $CXX_SRCS; do o="build/armeng/$(echo $f | tr / _).o"; $ZIG c++ $TGT -O2 -w $CXXFLAGS_MI $CXXINCS -c $f -o $o; OBJS="$OBJS $o"; done
$ZIG c++ $TGT -static $OBJS -lm -o build/armeng/eng_test
qemu-arm build/armeng/eng_test "$@"
