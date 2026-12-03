# ZYNTH2 v0.1.0

![ZYNTH2, the front panel](docs/img/panel.png)

**A chip synth for Force and MPC: 23 retro sound chips as voices.** The second ZYNTH by L'Cronx: LXRXXL ZYNTH's
eight tracks, sequencer, filter, delay, CHAOS and SHIFT, with every voice replaced by a sound chip of the home
computers and consoles: the AY and its buzzer, three AYs at once, the SN76489, the SAA1099, POKEY, the VIC-20, both
SIDs, the Konami SCC, the OPLL and the VRC7, the Y8950, OPL2 and OPL3, the Mega Drive's OPN2, the OPM, Paula, the
Atari STe's DMA sound, a 1-bit beeper, a 6-bit DAC, the NES and the Game Boy.

A native VST2 instrument for the Akai Force and MPC standalone (MPC OS 3.x, through
[mpc-vst-plugins](https://github.com/open-mpc/mpc-vst-plugins)), with four full-screen pages of artwork by Suns Kiefer.

**The full manual: [docs/USER_GUIDE.md](docs/USER_GUIDE.md)** (every page and control, the 23 voices and their 184
starter sounds, the sequencer, the randomizers, CHAOS and SHIFT, presets, Q-Links, recipes, every key combination).

**Status: 0.1.0, not yet tested on a device** (`tested.json` is empty). Every build is tested offline as ARM code
under qemu (see [Testing](#testing)). Report anything odd under Issues.

## What it is

- **Eight tracks, each a monophonic synth with its own step sequence** (up to 64 steps, 64 patterns), on MPC's tempo
  and transport.
- **Each track picks one of 23 chips**, each with **20 controls of its own** in two rows of faders on the VOICE page
  (the label windows name them per chip) and **8 starter sounds** (184 in all). Each track remembers every voice's
  whole sound.
- **A chip with several channels uses them all on the one note:** STACK (unison, octaves, fifths, chords), SPREAD,
  and the chip-tune ARP.
- **The chips keep their own arithmetic:** the period registers that quantise the pitch, the polynomial counters, the
  bit depths, the 4-bit volume steps, the FM chips' own operators and envelopes.
- **The shared chain, unchanged from LXRXXL ZYNTH:** FM on any voice, SUB, NOISE, the swarm (BBD or UNISON), DRIVE,
  the Polivoks or diode-ladder filter with its ADSR, the amp ADSR, the pitch envelope, a modulator, accent and slide.
- **The same effects:** the tape / digital delay, CHAOS (a Lorenz attractor moving every track's pitch, cutoff,
  timbre or pan) and SHIFT (a frequency shifter / ring modulator on a send bus).
- **STEP RANDOM** writes parts over a harmony each pattern keeps; **SOUND RANDOM** makes a new sound that suits the voice.
- **An 8-track mixer, sound and performance presets** on the device (64 slots each).

**The four pages:**

| PANEL | VOICE | FX MOD | MIXER |
|---|---|---|---|
| ![PANEL](docs/img/panel.png) | ![VOICE](docs/img/voice.png) | ![FX MOD](docs/img/fx_mod.png) | ![MIXER](docs/img/mixer.png) |

## Quick start

1. Install it (see [Installing](#installing)) and load **ZYNTH2** (L'Cronx) on a plugin track.
2. Press play: the factory project plays. TRACK 1-8 pick the track every knob shows.
3. Turn **TIMBRE** and **MORPH**. On the **VOICE** page, the arrows change the chip and **SOUND** its starter sounds.
4. Tap **STEP RANDOM** (the yellow "?" key) on a few tracks: new parts over the pattern's harmony.
5. Turn **CHAOS** and **SHIFT** (top right of the PANEL) up a little.
6. Save it: FX MOD, **PERF**, a **SLOT**, **SAVE**, **SAVE**.

## The voices

**Looking for a machine?** The voices are named after the chip, so here is which voice to pick for each machine:

| Machine | Pick this voice |
|---|---|
| **Commodore Amiga** | **PAULA** |
| **Commodore 64** | **SID 6581** |
| **Commodore 64C, Commodore 128** | **SID 8580** |
| **Commodore VIC-20** | **VIC-20** |
| ZX Spectrum 48K (the beeper) | BEEPER |
| ZX Spectrum 128, Amstrad CPC, MSX (built-in sound) | AY, AY BUZZ |
| ZX Spectrum with TurboSound, ZX Spectrum Next | TURBO AY |
| Atari ST | AY (CLOCK on 2.00 MHZ ST, DAC on YM2149), AY BUZZ |
| Atari STe | ATARI STE (and AY) |
| Atari 400 / 800 / XL / XE | POKEY |
| MSX with a Konami SCC cartridge | SCC |
| MSX with FM-PAC (MSX-MUSIC) | OPLL |
| MSX with MSX-AUDIO | Y8950 |
| MSX with Moonsound (FM half) | OPL3 |
| IBM PC with AdLib or Sound Blaster | OPL2 |
| IBM PC with Sound Blaster Pro 2 or 16 | OPL3 |
| Sega Master System, BBC Micro, TI-99/4A, ColecoVision | SN76489 |
| Sega Mega Drive / Genesis | OPN2 |
| Sharp X68000, arcade boards | OPM |
| Sam Coupe | SAA1099 |
| TRS-80 Color Computer, Dragon 32/64 | DAC6 |
| Nintendo NES / Famicom | NES 2A03 |
| Famicom with Konami's VRC7 (Lagrange Point) | VRC7 |
| Nintendo Game Boy | GAME BOY |

On the VOICE page, tap the arrows beside the voice's name to step through them. The same list by chip:

| Voice | The chip | Core |
|---|---|---|
| **AY** | AY-3-8910 / YM2149: ZX Spectrum 128, Amstrad CPC, MSX, Atari ST | emu2149 (MIT) |
| **AY BUZZ** | the same chip's hardware envelope used as the oscillator: the Atari ST and Spectrum "buzzer" bass | emu2149 (MIT) |
| **TURBO AY** | TurboSound and the ZX Spectrum Next: up to three AY chips, nine voices on one note | emu2149 (MIT) |
| **SN76489** | TI-99/4A, BBC Micro, Sega Master System | emu76489 (MIT) |
| **SAA1099** | Sam Coupe | written here |
| **POKEY** | Atari 800 / XL | written here |
| **VIC-20** | the VIC-20's VIC chip | written here |
| **SID 6581** | Commodore 64 (the first SID) | written here |
| **SID 8580** | Commodore 64C and 128 (the later SID) | written here |
| **SCC** | Konami SCC+ (MSX): five channels of 32-byte waves | emu2212 (MIT) |
| **OPLL** | YM2413: MSX-MUSIC / FM-PAC | emu2413 (MIT) |
| **VRC7** | Konami VRC7: the OPLL's sibling with its own fifteen patches | emu2413 (MIT) |
| **Y8950** | MSX-AUDIO | ymfm (BSD-3-Clause) |
| **OPL2** | YM3812: AdLib and Sound Blaster | ymfm (BSD-3-Clause) |
| **OPL3** | YMF262: Sound Blaster 16; also the FM half of the Moonsound's OPL4 | ymfm (BSD-3-Clause) |
| **OPN2** | YM2612: Sega Mega Drive | ymfm (BSD-3-Clause) |
| **OPM** | YM2151: Sharp X68000 and arcade boards | ymfm (BSD-3-Clause) |
| **PAULA** | Amiga | written here |
| **ATARI STE** | the Atari STe's 8-bit DMA sound | written here |
| **BEEPER** | the ZX Spectrum's 1-bit speaker | written here |
| **DAC6** | the 6-bit DAC of the TRS-80 Color Computer and the Dragon | written here |
| **NES 2A03** | Nintendo Entertainment System | written here |
| **GAME BOY** | Game Boy | written here |

**Every fader of every voice: [docs/VOICES.md](docs/VOICES.md).** **What each chip is, how it sounds and where it came from: [docs/CHIPS.md](docs/CHIPS.md).** Who made what, and
every license: [CREDITS.md](CREDITS.md).

The full control list of every voice is in the [user guide](docs/USER_GUIDE.md#5-the-23-chip-voices); how each is
made is in [docs/VOICE_MAP.md](docs/VOICE_MAP.md). The models written here are not cycle-exact emulations and use no
other emulator's code (the SIDs are not reSID). The OPL4's sample half needs its ROM and is not included; its FM half
is the OPL3.

## The licenses

ZYNTH2, like LXRXXL ZYNTH, LXRXXL BAZZLINE and LXRXXL, is under the **LXR02 Open-Source license** (`LICENSE`): **not
for sale or commercial use**, and every binary comes with its complete source (each release has a `-source.zip`).
The parts under `third_party/` keep their own licenses, all of which allow this use:

- `third_party/chips/emu2149`, `emu76489`, `emu2212`, `emu2413`: Mitsutaka Okazaki, MIT.
- `third_party/chips/ymfm`: Aaron Giles, BSD-3-Clause.
- `third_party/lxr02open` (the SUB oscillator's tables): LXR02 Open-Source license.
- `third_party/mpc-vst-plugins`: MIT.
- The fonts: SIL OFL 1.1. Artwork by Suns Kiefer: ask before reusing it.

No GPL code is used (the LXR02 license cannot be combined with it), which is why the SIDs are models written here.
The release zip carries `LICENSES.txt` with every notice.

*(This is a plain-language summary, not legal advice. The `LICENSE` files are what count.)*

## Installing

Needs root SSH access to the device (for example MockbaMod) and MPC OS 3.x. Unzip the release, then:

```
scp -r ZYNTH2-<version> root@<device-ip>:/tmp/
ssh -t root@<device-ip> sh /tmp/ZYNTH2-<version>/install.sh
```

The installer:
1. stops MPC (save first);
2. copies the plugin to `/sdcard/Synths/L'Cronx - VST - ZYNTH2/`;
3. adds it to MPC's plugin list;
4. starts MPC again.

Load **ZYNTH2** (L'Cronx) as a plugin instrument. `uninstall.sh` removes it. INSTALL.md in the zip has
the manual steps.

## Building

Python 3 with Pillow, numpy and scipy, a host gcc (for the skin tool), Zig (`pip install ziglang`); qemu-user for the
tests. No Docker. Only the ARM binary is built and tested.

```
git clone https://github.com/sunskiefer/ZYNTH2
cd ZYNTH2
./build.sh             # build/arm/zynth2.so + the skin -> build/package/
test/arm_eng.sh        # every chip voice on its own, built for ARM, run under qemu-arm
test/arm_sim.sh        # the plugin driven as MPC drives it, built for ARM, run under qemu-arm
```

The tools:
- `tools/gen_params.py`: the parameter list. From now on parameters are only ever appended, because MPC stores
  automation by index.
- `tools/panel.py`: where every control of the artwork sits, and the Q-Link pages from `qlinks.json`. It writes `layout.conf`.
- `tools/zynth_art.py`: the artwork from BAZZLINE's (`art/bazzline/`): the vein texture (`art/texture/`), the green
  accent (one constant), the ZYNTH2 logo (writes `art/panel/`).
- `tools/voices.py` and `tools/starters.py`: the voices, their twenty controls, the options' names and the starter
  sounds (writes `src/voice_defs.h`, `src/voice_opts.h` and `src/starter_defs.h`).
- `tools/panel_art.py`: builds the four pages from the artwork (`art/panel/`), with the voice selector and the label
  windows (each voice's labels, from `tools/voices.py`).
- `tools/preview.py`: draws a page with chosen values.

## Testing

Offline, every build, as ARM code under qemu-arm (and in CI):
- **Every voice on its own** (`test/arm_eng.sh`, `test/eng_test.c`): each of the 23 at its defaults plays in tune (its
  partials on the note; the VIC-20 and AY BUZZ are checked for level only, their registers put A3 up to 2 % off, as on
  the machines), at a sensible level, with no NaN; each deeper control changes the sound; 1140 random settings and
  notes never blow up.
- **The MPC simulation** (`test/arm_sim.sh`, through the VST2 wrapper only): MPC's play and the panel's PLAY, the
  display, TRACK, the VOICE selector (its keys, the data wheel and a Q-Link), CHAOS DEST stepped, SHIFT MIX, all 23
  voices played through the whole plugin, the readout, the encoders, SHIFT functions, the project saved and loaded,
  RESET.

On a device: not yet (`tested.json`). The cost of each voice was compared with LXRXXL ZYNTH's voices under the same
qemu run: the heaviest chips (OPL3, OPN2, OPM) cost about what ZYNTH's DRONE does, the others less. That is a
comparison, not a measurement on the Force: start a heavy project with a few tracks and add from there.

## Credits and license

- **Developer:** L'Cronx.
- **Artwork by Suns Kiefer**
- **emu2149, emu76489, emu2212, emu2413:** Mitsutaka Okazaki (Digital Sound Antiques), MIT.
- **ymfm:** Aaron Giles, BSD-3-Clause.
- **The LXR's oscillator tables:** Julian Schmidt (Sonic Potions LXR) and Brendan Clarke (LXR02Open), LXR02
  Open-Source license.
- **The sequencer, the voice chain, the delay, CHAOS, SHIFT, the mixer, the presets:** from LXRXXL ZYNTH, LXRXXL
  BAZZLINE and LXRXXL.
- **SHIFT's Hilbert transformer:** Olli Niemitalo's all-pass coefficients (public).
- **VST2 wrapper, skin builder and installer:** [mpc-vst-plugins](https://github.com/open-mpc/mpc-vst-plugins) (MIT).
- **Fonts:** DSEG14 Classic by keshikan; Michroma by Vernon Adams (SIL Open Font License 1.1).

ZYNTH2 is not affiliated with or endorsed by General Instrument, Microchip, Yamaha, Texas Instruments, Philips,
Atari, Commodore, MOS Technology, Konami, Nintendo, Sega, Sinclair, Amstrad, Tandy, Dragon Data, Erica Synths, Sonic
Potions or Akai Professional. Their names only say which chip or machine a voice follows; all trademarks are their
owners'.
