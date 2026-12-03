#!/usr/bin/env bash
# The engine tests (test/engine_test.c: the patterns, 20 000 random edits, the state, every voice and starter sound,
# the randomizers, CHAOS, SHIFT, the delay, the mixer, presets) built for ARM with the plugin's own target flags
# (static musl) and run under qemu-arm. Needs qemu-user and Zig.
set -euo pipefail
cd "$(dirname "$0")/.."
. ./build_srcs.sh
ZIG="${ZIG:-python3 -m ziglang}"
MPC_VST=third_party/mpc-vst-plugins
python3 $MPC_VST/tools/gen_vst.py vst.json --params-h >/dev/null
TGT="-target arm-linux-musleabihf -mcpu=generic+v7a+vfp3d16-d32-neon+thumb2 -ffp-contract=off"
FL="-O2 -w -std=gnu11 -Ibuild -I$MPC_VST/wrapper $INCS"
mkdir -p build/armengine
OBJS=""
for f in $LXR_SRCS $PLUGIN_SRCS $CHIP_SRCS test/engine_test.c; do o="build/armengine/$(echo $f | tr / _).o"; $ZIG cc $TGT $FL -c $f -o $o; OBJS="$OBJS $o"; done
for f in $CXX_SRCS; do o="build/armengine/$(echo $f | tr / _).o"; $ZIG c++ $TGT -O2 -w $CXXFLAGS_MI $CXXINCS -c $f -o $o; OBJS="$OBJS $o"; done
$ZIG c++ $TGT -static $OBJS -lm -o build/armengine/engine_test
(cd build/armengine && qemu-arm ./engine_test)
