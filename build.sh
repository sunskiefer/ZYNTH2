#!/usr/bin/env bash
# Build ZYNTH2 for MPC OS (armv7-a hard-float, glibc <= 2.31 so it also loads on MPC OS 2.x).
#   ./build.sh                     (MPC_VST=../mpc-vst-plugins to use another framework checkout)
# Needs: python3 + Pillow, numpy and scipy, a host gcc (for shadow_art), and Zig (pip install ziglang): it compiles the C
# and the C++ (the ymfm chip cores, third_party/chips). No Docker.
# Output: build/package/L'Cronx - VST - ZYNTH2/  (skin + zynth2.so)
set -euo pipefail
cd "$(dirname "$0")"
MPC_VST="${MPC_VST:-$PWD/third_party/mpc-vst-plugins}"
ZIG="${ZIG:-python3 -m ziglang}"
NAME="L'Cronx - VST - ZYNTH2"
. ./build_srcs.sh
python3 tools/lab_tables.py
python3 tools/gen_params.py
python3 tools/panel.py --check

mkdir -p build/tools build/arm
[ -x build/tools/shadow_art ] || gcc -O2 -w -I"$MPC_VST/tools/vendor/force-shadow/tools" -x c -o build/tools/shadow_art "$MPC_VST/tools/shadow_art.c" -lm
rm -rf build/skin
SHADOW_ART="$PWD/build/tools/shadow_art" \
  python3 "$MPC_VST/tools/gen_vst.py" vst.json 2>&1 | grep -v -e "TOUCH" -e "EDGE" -e "MODULE_DIR" || true
[ -f build/params.h ] && [ -d "build/skin/$NAME/Plugin Skins" ]
python3 tools/panel_art.py "build/skin/$NAME/Plugin Skins"     # both pages from the artwork
python3 "$MPC_VST/tools/skin_check.py" "build/skin/$NAME"        # touch boxes, edges, Q-Links, as MPC loads it

ARCH="${ARCH:-armv7}"     # armv7 (Force, MPC Live/One/X/Key Gen1) or aarch64 (Gen2: MPC Live III, XL, One G2, Key 37 G2; glibc <= 2.36 here, the device has 2.39)
if [ "$ARCH" = aarch64 ]; then
  TGT="-target aarch64-linux-gnu.2.36 -ffp-contract=off"; BD=build/arm64
else
  TGT="-target arm-linux-gnueabihf.2.31 -mcpu=generic+v7a+vfp3d16-d32-neon+thumb2 -ffp-contract=off"; BD=build/arm
fi
mkdir -p "$BD"
COMMON="-O2 -fPIC -fvisibility=hidden -ffunction-sections -fdata-sections -DNDEBUG -w -std=gnu11"
OBJS=""
for f in $LXR_SRCS $PLUGIN_SRCS $CHIP_SRCS src/wrapper/vst2_wrap.c; do
  o="$BD/$(echo "$f" | tr / _).o"
  $ZIG cc $TGT $COMMON -Ibuild -I"$MPC_VST/wrapper" $INCS -c "$f" -o "$o"
  OBJS="$OBJS $o"
done
CXXCOMMON="-O2 -fPIC -fvisibility=hidden -ffunction-sections -fdata-sections -DNDEBUG -w $CXXFLAGS_MI"
for f in $CXX_SRCS; do
  o="$BD/$(echo "$f" | tr / _).o"
  $ZIG c++ $TGT $CXXCOMMON $CXXINCS -c "$f" -o "$o"
  OBJS="$OBJS $o"
done
printf '{\n  global: VSTPluginMain;\n  local: *;\n};\n' > $BD/exports.map
$ZIG c++ $TGT -shared -fPIC -Wl,--no-undefined -Wl,--version-script=$BD/exports.map -Wl,--gc-sections -Wl,-s \
  $OBJS -lm -ldl -lpthread -o $BD/zynth2.so
PKGROOT=build/package; [ "$ARCH" = aarch64 ] && PKGROOT=build/package-aarch64
PKG="$PKGROOT/$NAME"
rm -rf "$PKGROOT" && mkdir -p "$PKG"
cp -r "build/skin/$NAME/." "$PKG/"
cp $BD/zynth2.so "$PKG/"
# every license notice, to go with the binary (release.py --extra build/LICENSES.txt:LICENSES.txt)
{ cat LICENSE; for d in emu2149 emu76489 emu2212 emu2413 ymfm; do printf '\n\n==== third_party/chips/%s ====\n\n' "$d"; cat "third_party/chips/$d/LICENSE"; done
  printf '\n\n==== third_party/mpc-vst-plugins ====\n\n'; cat third_party/mpc-vst-plugins/LICENSE
  printf '\n\n==== third_party/lxr02open ====\n\n'; cat third_party/lxr02open/LICENSE; } > build/LICENSES.txt
echo "-> $PKG"
