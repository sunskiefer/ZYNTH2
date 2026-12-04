# The source lists, shared by build.sh and the test scripts.
L=third_party/lxr02open/Core
K=third_party/chips
# the LXR's band-limited oscillator tables (const data only: the SUB oscillator)
LXR_SRCS="$L/DSPAudio/wavetable.c"
# the plugin (C)
PLUGIN_SRCS="src/voice.c src/fx.c src/seq.c src/ui.c src/bl.c src/factory.c src/store.c src/preset.c src/engine.c src/sound.c src/random.c src/seqgen.c src/alien.c src/engines.c src/eng_chips.c src/lab.c"
# the engines alone (test/eng_test.c)
ENG_SRCS="src/engines.c src/eng_chips.c"
# the chip cores (C, MIT): AY-3-8910 / YM2149, SN76489, Konami SCC, YM2413 / VRC7
CHIP_SRCS="$K/emu2149/emu2149.c $K/emu76489/emu76489.c $K/emu2212/emu2212.c $K/emu2413/emu2413.c"
INCS="-Isrc -Isrc/shim -Ithird_party/lxr02open -I$L -I$L/DSPAudio"
# the chip cores (C++, BSD-3-Clause): ymfm (Y8950, YM3812, YMF262, YM2612, YM2151), through src/chipx.cc
CXX_SRCS="src/chipx.cc $K/ymfm/ymfm_opl.cpp $K/ymfm/ymfm_opn.cpp $K/ymfm/ymfm_opm.cpp $K/ymfm/ymfm_adpcm.cpp $K/ymfm/ymfm_ssg.cpp $K/ymfm/ymfm_misc.cpp $K/ymfm/ymfm_pcm.cpp"
CXXINCS="-Isrc -I$K/emu2149 -I$K/emu76489 -I$K/emu2212 -I$K/emu2413 -I$K/ymfm"
CXXFLAGS_MI="-std=c++17 -fno-exceptions -fno-rtti -fno-threadsafe-statics"
