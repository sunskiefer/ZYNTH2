# ZYNTH2 v0.2.1

![ZYNTH2, the front panel](docs/img/panel.png)

**A chip synth for Force and MPC: 23 retro sound chips as voices.** The second ZYNTH by L'Cronx: LXRXXL ZYNTH's
eight tracks, sequencer, filter, delay, CHAOS and SHIFT, with every voice replaced by a sound chip of the home
computers and consoles: the AY and its buzzer, three AYs at once, the SN76489, the SAA1099, POKEY, the VIC-20, both
SIDs, the Konami SCC, the OPLL and the VRC7, the Y8950, OPL2 and OPL3, the Mega Drive's OPN2, the OPM, Paula, the
Atari STe's DMA sound, a 1-bit beeper, a 6-bit DAC, the NES and the Game Boy.

A native VST2 instrument for the Akai Force and MPC standalone, both generations (32-bit ARMv7 and 64-bit aarch64; MPC OS 3.x, through
[mpc-vst-plugins](https://github.com/open-mpc/mpc-vst-plugins)), with five full-screen pages (artwork by Suns Kiefer).

**The full manual: [docs/USER_GUIDE.md](docs/USER_GUIDE.md)** (every page and control, the 23 voices and their 184
starter sounds, the sequencer, the randomizers, CHAOS and SHIFT, the LAB page, presets, Q-Links, recipes, every key combination).

**Status: 0.2.1. It comes for both generations of MPC: a 32-bit ARMv7 build (the Force and the other 32-bit MPCs), a 64-bit aarch64 build (MPC Live III, XL, One G2, Key 37 G2), and an SDK zip for MPC OS 3.10.1 and later. The 32-bit build was run on a Force by its author (0.1.0 and 0.2.0); the aarch64 build has not been run on a device yet** (`tested.json` waits for the MPC OS version of that test). Every build is tested offline as ARM code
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
  four filter models (Polivoks, diode ladder, and the Wasp as low-pass / band-pass or high-pass / notch) with an ADSR, the amp ADSR, the pitch envelope, a modulator, accent and slide.
- **The same effects:** the tape / digital delay, CHAOS (a Lorenz attractor moving every track's pitch, cutoff,
  timbre or pan) and SHIFT (a frequency shifter / ring modulator on a send bus).
- **STEP RANDOM** writes parts over a harmony each pattern keeps; **SOUND RANDOM** makes a new sound that suits the voice.
- **An 8-track mixer, sound and performance presets** on the device (64 slots each).
- **The LAB page (new in 0.2.0): a different kind of synthesis, the chip players' own.** Per track:
  - **TABLE**: an instrument table as chip-music trackers have them. A note steps through up to 16 frames, each
    setting its pitch (semitones), level (the chips' 16 volume steps), TIMBRE, MORPH and WAVE. 32 factory tables
    (arpeggio chords, trills, slides, kick, laser, coin, gates, echoes, sweeps) and 8 USER tables you draw on
    sixteen faders; 25 to 200 frames a second or in time with MPC's tempo.
  - **WAVE SEQ**: eight slots, each a whole setting of the voice's twelve controls; every new note plays the next
    slot (forwards, ping-pong or random, with glide).
  - **BEND**: circuit bending. GLITCH, BIT ERROR, STUCK registers, a starved CLOCK and a SAGging supply, on every
    voice, free or locked to repeat.
  - SOUND RANDOM takes the LAB page along, lightly at low amounts.

**The five pages:**

| PANEL | VOICE | FX MOD | MIXER | LAB |
|---|---|---|---|---|
| ![PANEL](docs/img/panel.png) | ![VOICE](docs/img/voice.png) | ![FX MOD](docs/img/fx_mod.png) | ![MIXER](docs/img/mixer.png) | ![LAB](docs/img/lab.png) |

## Quick start

1. Install it (see [Installing](#installing)) and load **ZYNTH2** (L'Cronx) on a plugin track.
2. Press play: the factory project plays. TRACK 1-8 pick the track every knob shows.
3. Turn **TIMBRE** and **MORPH**. On the **VOICE** page, the arrows change the chip and **SOUND** its starter sounds.
4. Tap **STEP RANDOM** (the yellow "?" key) on a few tracks: new parts over the pattern's harmony.
5. Turn **CHAOS** and **SHIFT** (top right of the PANEL) up a little.
6. On the **LAB** page tap **TABLE >** to `MAJ ARP` and play a note: a chord from one voice. Turn **SAG** up.
7. Save it: FX MOD, **PERF**, a **SLOT**, **SAVE**, **SAVE**.

## The voices

**Looking for a machine?** The voices are named after the chip, so here is every machine, the chip it carries and the
voice to pick for it:

| Machine | Who made it, where, when | The sound chip inside | Pick this voice |
|---|---|---|---|
| **Commodore Amiga** | Commodore (USA), 1985 | MOS 8364 "Paula" | **PAULA** |
| **Commodore 64** | Commodore (USA), 1982 | MOS 6581 SID | **SID 6581** |
| **Commodore 64C** and later Commodore 128s | Commodore (USA), 1986 | MOS 8580 SID | **SID 8580** |
| **Commodore VIC-20** | Commodore (USA), 1980 | MOS 6560 / 6561 VIC | **VIC-20** |
| ZX Spectrum 16K / 48K | Sinclair (UK), 1982 | no sound chip: a 1-bit speaker | BEEPER |
| ZX Spectrum 128, +2, +3 | Sinclair / Amstrad (UK), 1985 | General Instrument AY-3-8912 | AY, AY BUZZ |
| Amstrad CPC | Amstrad (UK), 1984 | General Instrument AY-3-8912 | AY, AY BUZZ |
| MSX (built-in sound) | Microsoft / ASCII standard (Japan), 1983 | General Instrument AY-3-8910 | AY, AY BUZZ |
| ZX Spectrum with TurboSound | add-on, 1990s | two AY / YM chips | TURBO AY |
| ZX Spectrum Next | SpecNext (UK), 2017 | three AY chips | TURBO AY |
| Atari ST | Atari (USA), 1985 | Yamaha YM2149 | AY (CLOCK on 2.00 MHZ ST, DAC on YM2149), AY BUZZ |
| Atari STe | Atari (USA), 1989 | Yamaha YM2149 plus 8-bit DMA sound | ATARI STE, AY |
| Atari 400 / 800 / XL / XE | Atari (USA), 1979 | Atari POKEY | POKEY |
| MSX with a Konami sound cartridge | Konami (Japan), 1987 | Konami SCC / SCC+ | SCC |
| MSX with FM-PAC (MSX-MUSIC) | Panasoft (Japan), 1988 | Yamaha YM2413 (OPLL) | OPLL |
| MSX with MSX-AUDIO | Philips, Panasonic, Toshiba, 1980s | Yamaha Y8950 | Y8950 |
| MSX with Moonsound | Sunrise (Switzerland), 1995 | Yamaha YMF278 (OPL4); ZYNTH2 has its FM half | OPL3 |
| IBM PC with AdLib | Ad Lib (Canada), 1987 | Yamaha YM3812 (OPL2) | OPL2 |
| IBM PC with Sound Blaster | Creative (Singapore), 1989 | Yamaha YM3812 (OPL2) | OPL2 |
| IBM PC with Sound Blaster Pro 2 / 16 | Creative (Singapore), 1991 | Yamaha YMF262 (OPL3) | OPL3 |
| IBM PC with Game Blaster | Creative (Singapore), 1987 | two Philips SAA1099 | SAA1099 |
| Sam Coupe | Miles Gordon Technology (UK), 1989 | Philips SAA1099 | SAA1099 |
| TI-99/4A | Texas Instruments (USA), 1981 | Texas Instruments SN76489 family | SN76489 |
| BBC Micro | Acorn (UK), 1981 | Texas Instruments SN76489 | SN76489 |
| ColecoVision | Coleco (USA), 1982 | Texas Instruments SN76489 | SN76489 |
| Sega Master System | Sega (Japan), 1985 | an SN76489 copy inside Sega's video chip | SN76489 |
| Sega Master System FM unit (Japan) | Sega (Japan), 1987 | Yamaha YM2413 (OPLL) | OPLL |
| Sega Mega Drive / Genesis | Sega (Japan), 1988 | Yamaha YM2612 (OPN2) | OPN2 |
| Sharp X68000 | Sharp (Japan), 1987 | Yamaha YM2151 (OPM) | OPM |
| Arcade boards of the 1980s | Sega, Capcom, Konami and others | Yamaha YM2151 (OPM) | OPM |
| TRS-80 Color Computer | Tandy (USA), 1980 | no sound chip: a 6-bit DAC | DAC6 |
| Dragon 32 / 64 | Dragon Data (UK), 1982 | no sound chip: a 6-bit DAC | DAC6 |
| Nintendo Famicom / NES | Nintendo (Japan), 1983 | Ricoh 2A03 | NES 2A03 |
| Famicom, Lagrange Point cartridge | Konami (Japan), 1991 | Konami VRC7 | VRC7 |
| Nintendo Game Boy | Nintendo (Japan), 1989 | the sound unit inside its Sharp CPU | GAME BOY |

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

## Every chip in full

One sheet per voice: the real chip, who made it, what it has inside, the machines it was in, how it sounds, and how
ZYNTH2 makes it (with whose code and under which license).

### AY

| | |
|---|---|
| **The chip** | General Instrument AY-3-8910 (Yamaha's copy: YM2149) |
| **Made by** | General Instrument, USA |
| **Year** | 1978 |
| **What it has** | 3 square-wave channels, 1 noise generator, 1 shared volume envelope, 16 volume steps, 12-bit pitch |
| **Machines** | ZX Spectrum 128, Amstrad CPC, MSX, Atari ST, Vectrex, Intellivision |
| **Its sound** | bright, hollow, very clean |
| **In ZYNTH2** | emu2149 by Mitsutaka Okazaki, MIT |
| **Its 12 own faders** | MIXER, NOISE, STACK, SPREAD, ARP, ARP SPEED, CLOCK, DAC, CH 2 LEVEL, CH 3 LEVEL, TREMOLO, TREM RATE |
| **TIMBRE / MORPH knobs** | NOISE / SPREAD |
| **Starter sounds** | AY, ZX ARP, CPC LEAD, ST CHIP, NOISE HAT, POWER FIFTH, MINOR ARP, WIDE PAD |

### AY BUZZ

| | |
|---|---|
| **The chip** | the same AY / YM chip, with its volume envelope run fast enough to be an oscillator |
| **Made by** | General Instrument, USA |
| **Year** | 1978 |
| **What it has** | 1 envelope "buzz" (saw or triangle), 1 square beside it, 1 noise |
| **Machines** | Atari ST and ZX Spectrum music |
| **Its sound** | a thick growling bass |
| **In ZYNTH2** | emu2149 by Mitsutaka Okazaki, MIT |
| **Its 12 own faders** | SHAPE, TONE LEVEL, TONE RATIO, NOISE LEVEL, NOISE RATE, DETUNE, CLOCK, DAC, TONE FOLLOW, BUZZ DEPTH, BUZZ RATE, SYNC SHIFT |
| **TIMBRE / MORPH knobs** | SHAPE / DETUNE |
| **Starter sounds** | AY BUZZ, BUZZ BASS, TRI BUZZ, ST BASS, SQUEAL LEAD, NOISE BUZZ, FIFTH BUZZ, DRONE BUZZ |

### TURBO AY

| | |
|---|---|
| **The chip** | two or three AY / YM chips together |
| **Made by** | add-on makers; SpecNext, UK |
| **Year** | 1990s; 2017 |
| **What it has** | 6 or 9 square-wave channels |
| **Machines** | ZX Spectrum with TurboSound, ZX Spectrum Next |
| **Its sound** | wide, detuned walls of squares |
| **In ZYNTH2** | emu2149 by Mitsutaka Okazaki, MIT |
| **Its 12 own faders** | CHIPS, SPREAD, STACK, MIXER, NOISE, CHIP DETUNE, ARP, ARP SPEED, CLOCK, DAC, TREMOLO, TREM RATE |
| **TIMBRE / MORPH knobs** | SPREAD / CHIP DETUNE |
| **Starter sounds** | TURBO AY, TURBO PAD, SUPER CHORD, DOUBLE LEAD, OCTAVE WALL, ARP CHOIR, NOISE WASH, SINGLE CHIP |

### SN76489

| | |
|---|---|
| **The chip** | Texas Instruments SN76489 |
| **Made by** | Texas Instruments, USA |
| **Year** | 1979 |
| **What it has** | 3 square-wave channels, 1 noise channel (white or periodic), 16 volume steps, 10-bit pitch, no envelope |
| **Machines** | TI-99/4A, BBC Micro, ColecoVision, IBM PCjr, Sega Master System |
| **Its sound** | simple and slightly rough, with a buzzy bass |
| **In ZYNTH2** | emu76489 by Mitsutaka Okazaki, MIT |
| **Its 12 own faders** | NOISE MODE, NOISE RATE, NOISE LEVEL, SPREAD, STACK, ARP, ARP SPEED, CLOCK, BASS BUZZ, TREMOLO, TREM RATE, CH 3 LEVEL |
| **TIMBRE / MORPH knobs** | NOISE LEVEL / SPREAD |
| **Starter sounds** | SN76489, PERIODIC BASS, TI LEAD, SMS ARP, WHITE HIT, BBC BUZZ, FIFTH CHORD, BELL PAD |

### SAA1099

| | |
|---|---|
| **The chip** | Philips SAA1099 |
| **Made by** | Philips, Netherlands |
| **Year** | 1980s |
| **What it has** | 6 square-wave channels in stereo, 2 noise generators, 2 envelope generators, 8-bit pitch with a 3-bit octave |
| **Machines** | Sam Coupe, Creative Game Blaster |
| **Its sound** | like a bigger, softer AY |
| **In ZYNTH2** | ZYNTH2 uses 3 channels, the noise and the envelope: a model written for ZYNTH2 by L'Cronx (LXR02 Open-Source license) |
| **Its 12 own faders** | MIXER, NOISE, STACK, SPREAD, ENVELOPE, ENV RATE, NOISE RATE, OCTAVE SPREAD, ARP, ARP SPEED, CH 2 LEVEL, TREMOLO |
| **TIMBRE / MORPH knobs** | NOISE / ENVELOPE |
| **Starter sounds** | SAA1099, SAM LEAD, ENV SAW, ENV TRI BASS, WIDE CHORD, NOISE SNARE, ZIGZAG, STEREO PAD |

### POKEY

| | |
|---|---|
| **The chip** | Atari POKEY |
| **Made by** | Atari, USA |
| **Year** | 1979 |
| **What it has** | 4 channels, 8-bit dividers (two can join into 16-bit), polynomial counters of 4, 5, 9 and 17 bits for distortion, a high-pass trick, 16 volume steps |
| **Machines** | Atari 400 / 800 / XL / XE, Atari arcade boards |
| **Its sound** | from clean squares to gritty buzz to noise |
| **In ZYNTH2** | a model written for ZYNTH2 by L'Cronx (LXR02 Open-Source license) |
| **Its 12 own faders** | MODE, HI PASS, STACK, SPREAD, RESOLUTION, CLOCK, POLY RATE, HP DETUNE, ARP, ARP SPEED, TREMOLO, CH 2 LEVEL |
| **TIMBRE / MORPH knobs** | MODE / HI PASS |
| **Starter sounds** | POKEY, BUZZ BASS, POLY5 LEAD, DISTORTED, POLY17 HIT, SIREN, HI PASS PAIR, ATARI ARP |

### VIC-20

| | |
|---|---|
| **The chip** | MOS 6560 (NTSC) / 6561 (PAL) "VIC" |
| **Made by** | MOS Technology (Commodore), USA |
| **Year** | 1980 |
| **What it has** | 3 square-wave voices an octave apart, 1 noise voice, 7-bit pitch, one 16-step volume for all |
| **Machines** | Commodore VIC-20 |
| **Its sound** | thin and never quite in tune |
| **In ZYNTH2** | a model written for ZYNTH2 by L'Cronx (LXR02 Open-Source license) |
| **Its 12 own faders** | VOICE, STACK, SPREAD, NOISE, PERIOD STEP, CLOCK, VOLUME STEPS, ARP, ARP SPEED, TREMOLO, TREM RATE, BASS MIX |
| **TIMBRE / MORPH knobs** | NOISE / PERIOD STEP |
| **Starter sounds** | VIC-20, BASS VOICE, SOPRANO LEAD, PERIOD STEP, NOISE CRASH, ARP CHORD, VOLUME STAIRS, BASS PAD |

### SID 6581

| | |
|---|---|
| **The chip** | MOS 6581 SID |
| **Made by** | MOS Technology (Commodore), USA; designed by Bob Yannes |
| **Year** | 1982 |
| **What it has** | 3 oscillators (triangle, saw, pulse, noise and combinations), ring modulation, hard sync, an ADSR per voice, an analogue multimode filter, 16-bit pitch |
| **Machines** | Commodore 64 |
| **Its sound** | a small analogue synth: fat, dirty, alive |
| **In ZYNTH2** | not reSID; a model written for ZYNTH2 by L'Cronx (LXR02 Open-Source license) |
| **Its 12 own faders** | WAVE, PULSE WIDTH, PWM, PWM RATE, RING, SYNC, OSC 2 INTERVAL, OSC 3 INTERVAL, DETUNE, FILTER, FILTER CUTOFF, FILTER RESO |
| **TIMBRE / MORPH knobs** | PULSE WIDTH / FILTER CUTOFF |
| **Starter sounds** | SID 6581, SAW LEAD, PULSE BASS, SYNC LEAD, RING BELL, COMBINED, NOISE DRUM, PWM PAD |

### SID 8580

| | |
|---|---|
| **The chip** | MOS 8580 SID |
| **Made by** | MOS Technology (Commodore), USA |
| **Year** | 1986 |
| **What it has** | the same as the 6581, with working combined waveforms and a cleaner, more even filter |
| **Machines** | Commodore 64C, later Commodore 128s |
| **Its sound** | cleaner and brighter than the 6581 |
| **In ZYNTH2** | not reSID; a model written for ZYNTH2 by L'Cronx (LXR02 Open-Source license) |
| **Its 12 own faders** | WAVE, PULSE WIDTH, PWM, PWM RATE, RING, SYNC, OSC 2 INTERVAL, OSC 3 INTERVAL, DETUNE, FILTER, FILTER CUTOFF, FILTER RESO |
| **TIMBRE / MORPH knobs** | PULSE WIDTH / FILTER CUTOFF |
| **Starter sounds** | SID 8580, CLEAN SAW, PULSE LEAD, TRI PAD, HIGH PASS, NOTCH SWEEP, SYNC BASS, COMBI PAD |

### SCC

| | |
|---|---|
| **The chip** | Konami SCC (051649) and SCC+ (052539) |
| **Made by** | Konami, Japan |
| **Year** | 1987 |
| **What it has** | 5 channels, each playing a 32-byte 8-bit waveform the program can redraw, 12-bit pitch, 16 volume steps |
| **Machines** | Konami's MSX cartridges (Nemesis 2, Salamander, Snatcher) |
| **Its sound** | smooth, organ-like, bell-like |
| **In ZYNTH2** | emu2212 by Mitsutaka Okazaki, MIT |
| **Its 12 own faders** | WAVE A, WAVE B, MORPH, STACK, SPREAD, BITS, SMOOTH, FOLD, WAVE SKEW, ARP, ARP SPEED, CH LEVELS |
| **TIMBRE / MORPH knobs** | MORPH / SMOOTH |
| **Starter sounds** | SCC, KONAMI LEAD, ORGAN, MORPH PAD, BASS WAVE, CRUSHED, FOLD SAW, BELL ARP |

### OPLL

| | |
|---|---|
| **The chip** | Yamaha YM2413 (OPLL) |
| **Made by** | Yamaha, Japan |
| **Year** | 1986 |
| **What it has** | 9 channels of 2-operator FM, 15 built-in instruments and 1 user instrument |
| **Machines** | MSX-MUSIC / FM-PAC, Sega Master System FM unit |
| **Its sound** | soft, slightly toy-like FM |
| **In ZYNTH2** | emu2413 by Mitsutaka Okazaki, MIT |
| **Its 12 own faders** | PRESET, MOD MULT, CAR MULT, MOD LEVEL, FEEDBACK, ATTACK, DECAY, SUSTAIN, MOD WAVE, CAR WAVE, LFO, KEY SCALE |
| **TIMBRE / MORPH knobs** | MOD LEVEL / FEEDBACK |
| **Starter sounds** | OPLL, PIANO, VIOLIN, TRUMPET, SYN BASS, VIBRAPHONE, USER FM, ORGAN |

### VRC7

| | |
|---|---|
| **The chip** | Konami VRC7 |
| **Made by** | Konami, Japan |
| **Year** | 1991 |
| **What it has** | 6 channels of 2-operator FM, its own 15 built-in instruments and 1 user instrument |
| **Machines** | the Famicom game Lagrange Point |
| **Its sound** | like the OPLL, brighter and more metallic |
| **In ZYNTH2** | emu2413 by Mitsutaka Okazaki, MIT |
| **Its 12 own faders** | PRESET, MOD MULT, CAR MULT, MOD LEVEL, FEEDBACK, ATTACK, DECAY, SUSTAIN, MOD WAVE, CAR WAVE, LFO, KEY SCALE |
| **TIMBRE / MORPH knobs** | MOD LEVEL / FEEDBACK |
| **Starter sounds** | VRC7, BELL, CASTLEVANIA ORGAN, SLAP BASS, BRASS, SQUARE LEAD, USER FM, HARPSICHORD |

### Y8950

| | |
|---|---|
| **The chip** | Yamaha Y8950 |
| **Made by** | Yamaha, Japan |
| **Year** | 1980s |
| **What it has** | 9 channels of 2-operator FM (sine only), plus an ADPCM sample channel that ZYNTH2 does not use |
| **Machines** | MSX-AUDIO cartridges (Philips, Panasonic, Toshiba) |
| **Its sound** | warm, plain FM |
| **In ZYNTH2** | ymfm by Aaron Giles, BSD-3-Clause |
| **Its 12 own faders** | CONNECT, MOD MULT, CAR MULT, MOD LEVEL, FEEDBACK, MOD ATTACK, MOD DECAY, CAR ATTACK, CAR DECAY, SUSTAIN, LFO, KEY SCALE |
| **TIMBRE / MORPH knobs** | MOD LEVEL / FEEDBACK |
| **Starter sounds** | Y8950, FM PIANO, ADD ORGAN, FM BASS, MSX AUDIO LEAD, BELL, PAD, TREMOLO EP |

### OPL2

| | |
|---|---|
| **The chip** | Yamaha YM3812 (OPL2) |
| **Made by** | Yamaha, Japan |
| **Year** | 1985 |
| **What it has** | 9 channels of 2-operator FM, 4 waveforms, tremolo and vibrato |
| **Machines** | AdLib, Sound Blaster |
| **Its sound** | the buzzy, nasal sound of early PC games |
| **In ZYNTH2** | ymfm by Aaron Giles, BSD-3-Clause |
| **Its 12 own faders** | CONNECT, MOD MULT, CAR MULT, MOD LEVEL, FEEDBACK, MOD WAVE, CAR WAVE, ATTACK, DECAY, SUSTAIN, LFO, KEY SCALE |
| **TIMBRE / MORPH knobs** | MOD LEVEL / FEEDBACK |
| **Starter sounds** | OPL2, ADLIB LEAD, SQUARE BASS, FM BELL, ORGAN, PWM BUZZ, VIBE, FEEDBACK GROWL |

### OPL3

| | |
|---|---|
| **The chip** | Yamaha YMF262 (OPL3) |
| **Made by** | Yamaha, Japan |
| **Year** | about 1990 |
| **What it has** | 18 channels of 2-operator FM or up to 6 of 4-operator, 8 waveforms, stereo |
| **Machines** | Sound Blaster Pro 2, Sound Blaster 16; the FM half of the Moonsound's OPL4 |
| **Its sound** | richer and deeper than the OPL2 |
| **In ZYNTH2** | ymfm by Aaron Giles, BSD-3-Clause |
| **Its 12 own faders** | ALGORITHM, MULT 1, MULT 3, MULT 4, LEVEL 1, LEVEL 3, WAVE, FEEDBACK, ATTACK, DECAY, SUSTAIN, LFO |
| **TIMBRE / MORPH knobs** | LEVEL 1 / LEVEL 3 |
| **Starter sounds** | OPL3, 4-OP PIANO, DOOM BASS, PARALLEL ORGAN, SINGLE OP, SYNTH PAD, METAL BELL, OPL4 STYLE |

### OPN2

| | |
|---|---|
| **The chip** | Yamaha YM2612 (OPN2) |
| **Made by** | Yamaha, Japan |
| **Year** | 1988 |
| **What it has** | 6 channels of 4-operator FM, 8 algorithms, an LFO, one channel usable as a sample DAC |
| **Machines** | Sega Mega Drive / Genesis |
| **Its sound** | punchy, gritty, aggressive |
| **In ZYNTH2** | ymfm by Aaron Giles, BSD-3-Clause |
| **Its 12 own faders** | ALGORITHM, MULT 1, MULT 2, MOD LEVEL, FEEDBACK, ATTACK, DECAY, SUSTAIN, DETUNE, MULT 3, LFO AM, LFO PM |
| **TIMBRE / MORPH knobs** | MOD LEVEL / FEEDBACK |
| **Starter sounds** | OPN2, GENESIS BASS, SLAP, ELEC PIANO, BRASS, CLEAN GUITAR, SYNTH LEAD, BELL PAD |

### OPM

| | |
|---|---|
| **The chip** | Yamaha YM2151 (OPM) |
| **Made by** | Yamaha, Japan |
| **Year** | 1983 |
| **What it has** | 8 channels of 4-operator FM, 8 algorithms, an LFO, a noise generator |
| **Machines** | arcade boards (Sega, Capcom, Konami and others), Sharp X68000, Yamaha CX5M |
| **Its sound** | clean, glassy, polished |
| **In ZYNTH2** | ymfm by Aaron Giles, BSD-3-Clause |
| **Its 12 own faders** | ALGORITHM, MULT 1, MULT 2, MOD LEVEL, FEEDBACK, ATTACK, DECAY, SUSTAIN, DETUNE, MULT 3, LFO AM, LFO PM |
| **TIMBRE / MORPH knobs** | MOD LEVEL / FEEDBACK |
| **Starter sounds** | OPM, X68000 LEAD, ARCADE BASS, ELEC PIANO, STRINGS, TUBULAR BELL, DETUNE KEYS, LFO WOBBLE |

### PAULA

| | |
|---|---|
| **The chip** | MOS 8364 "Paula" |
| **Made by** | Commodore, USA |
| **Year** | 1985 |
| **What it has** | 4 channels of 8-bit samples (2 left, 2 right), 6-bit volume, pitch set by an integer period, channels can modulate each other |
| **Machines** | Commodore Amiga |
| **Its sound** | real samples, a little crunchy |
| **In ZYNTH2** | a model written for ZYNTH2 by L'Cronx (LXR02 Open-Source license) |
| **Its 12 own faders** | WAVE A, WAVE B, MORPH, LENGTH, BITS, MODULATION, MOD AMOUNT, MOD RATIO, STACK, SPREAD, ARP, ARP SPEED |
| **TIMBRE / MORPH knobs** | MORPH / MODULATION |
| **Starter sounds** | PAULA, PROTRACKER STRINGS, SAW BASS, AM TREMOLO, FM METAL, CHORD STACK, LOW RES, MORPH PAD |

### ATARI STE

| | |
|---|---|
| **The chip** | the Atari STe's DMA sound |
| **Made by** | Atari, USA |
| **Year** | 1989 |
| **What it has** | 8-bit stereo sample playback at 6.25, 12.5, 25 or 50 kHz |
| **Machines** | Atari STe |
| **Its sound** | lo-fi at the low rates, clean at the top |
| **In ZYNTH2** | a model written for ZYNTH2 by L'Cronx (LXR02 Open-Source license) |
| **Its 12 own faders** | WAVE A, WAVE B, MORPH, RATE, BITS, INTERPOLATE, STACK, SPREAD, ARP, ARP SPEED, TREMOLO, TREM RATE |
| **TIMBRE / MORPH knobs** | MORPH / RATE |
| **Starter sounds** | ATARI STE, DMA STRINGS, 25K BRASS, 6K GRIT, 12K ORGAN, INTERPOLATED, STACKED, TREMOLO PAD |

### BEEPER

| | |
|---|---|
| **The chip** | no chip: one speaker bit |
| **Made by** | Sinclair, UK |
| **Year** | 1982 |
| **What it has** | 1 bit, on or off; several notes are faked by switching very fast |
| **Machines** | ZX Spectrum 16K / 48K |
| **Its sound** | harsh, fizzy, thin |
| **In ZYNTH2** | a model written for ZYNTH2 by L'Cronx (LXR02 Open-Source license) |
| **Its 12 own faders** | MODE, PULSE WIDTH, WIDTH SWEEP, DETUNE, STACK, ARP, ARP SPEED, NOISE, LOOP RATE, CLICK, PHASE, DRUM |
| **TIMBRE / MORPH knobs** | PULSE WIDTH / WIDTH SWEEP |
| **Starter sounds** | BEEPER, TRITONE, 1 BIT LEAD, PHASER, SQUEEKER, OCTODE, 1 BIT DRUM, BEEP ARP |

### DAC6

| | |
|---|---|
| **The chip** | no chip: a 6-bit digital-to-analogue converter |
| **Made by** | Tandy, USA; Dragon Data, UK |
| **Year** | 1980; 1982 |
| **What it has** | 6 bits, every sample written by the CPU |
| **Machines** | TRS-80 Color Computer, Dragon 32 / 64 |
| **Its sound** | stepped and grainy |
| **In ZYNTH2** | a model written for ZYNTH2 by L'Cronx (LXR02 Open-Source license) |
| **Its 12 own faders** | WAVE A, WAVE B, MORPH, RATE, BITS, STACK, SPREAD, ARP, ARP SPEED, NOISE, TREMOLO, TREM RATE |
| **TIMBRE / MORPH knobs** | MORPH / RATE |
| **Starter sounds** | DAC6, COCO SQUARE, DRAGON TRI, 6 BIT ORGAN, LOW RATE, NOISE SNARE, BIT BASS, STACK LEAD |

### NES 2A03

| | |
|---|---|
| **The chip** | Ricoh 2A03 (PAL: 2A07) |
| **Made by** | Ricoh for Nintendo, Japan |
| **Year** | 1983 |
| **What it has** | 2 pulse channels (4 widths), 1 triangle (16 steps), 1 noise (long or short), 1 sample channel that ZYNTH2 does not use |
| **Machines** | Nintendo Famicom / NES |
| **Its sound** | the classic console sound |
| **In ZYNTH2** | a model written for ZYNTH2 by L'Cronx (LXR02 Open-Source license) |
| **Its 12 own faders** | CHANNEL, DUTY, DUTY SWEEP, DETUNE, SWEEP, ARP, ARP SPEED, VOLUME STEPS, STACK, SPREAD, TREMOLO, TREM RATE |
| **TIMBRE / MORPH knobs** | DUTY / DUTY SWEEP |
| **Starter sounds** | NES 2A03, PULSE LEAD, TRIANGLE BASS, NOISE HAT, NOISE SNARE, ARP PULSE, DETUNED DUO, CHORD |

### GAME BOY

| | |
|---|---|
| **The chip** | the sound unit inside the Game Boy's Sharp CPU |
| **Made by** | Nintendo / Sharp, Japan |
| **Year** | 1989 |
| **What it has** | 2 pulse channels (4 widths), 1 wave channel (32 four-bit samples), 1 noise (15 or 7 bit), stereo |
| **Machines** | Nintendo Game Boy |
| **Its sound** | like the NES, softer, rounder bass |
| **In ZYNTH2** | a model written for ZYNTH2 by L'Cronx (LXR02 Open-Source license) |
| **Its 12 own faders** | CHANNEL, DUTY, WAVE, NOISE WIDTH, NOISE CLOCK, DUTY SWEEP, VOLUME STEPS, SWEEP, STACK, SPREAD, ARP, ARP SPEED |
| **TIMBRE / MORPH knobs** | DUTY / WAVE |
| **Starter sounds** | GAME BOY, PULSE LEAD, WAVE BASS, NOISE HIT, 7 BIT NOISE, WAVE LEAD, SWEEP ZAP, ARP |

What every fader does is in [docs/VOICES.md](docs/VOICES.md); each chip's story is in [docs/CHIPS.md](docs/CHIPS.md).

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

**Which zip:** `-mpc-armv7.zip` for the Force and the 32-bit MPCs; `-mpc-aarch64.zip` for the 64-bit MPCs (MPC Live
III, XL, One G2, Key 37 G2); `-mpc-sdk.zip` on MPC OS 3.10.1 and later for any MPC: it is one plugin folder holding
both builds, copied as it is into a `VST2 Plugins` (Synths) folder, no script. On a 64-bit MPC, where `/sdcard` is not
there, presets are kept in `ZYNTH2 Data` inside the plugin folder.

With the armv7 or aarch64 zip: needs root SSH access to the device (for example MockbaMod) and MPC OS 3.x. Unzip the
release, then:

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

## MIDI control

Every parameter can be moved by MIDI from a controller, a sequencer or the AXiS phone app, with no MIDI Learn. Any MIDI channel the track receives works.

- **CC 20-27** move the first panel's Q-Links:

| CC | Parameter |
|---|---|
| CC 20 | STEP RND AMT |
| CC 21 | DRY/WET |
| CC 22 | DELAY TIME |
| CC 23 | SELECT/GATE |
| CC 24 | BACK/NOTE |
| CC 25 | CHAOS |
| CC 26 | SHIFT MIX |
| CC 27 | SOUND RND AMT |

- **NRPN** reaches every parameter: NRPN number = the parameter's number below (CC 99 = number ÷ 128, CC 98 = number mod 128, then the value on CC 6, fine on CC 38). The numbers never change between versions.

<details><summary>NRPN numbers</summary>

| NRPN | Parameter | Key |
|---|---|---|
| 0 | DRIVE | `drive` |
| 1 | DETUNE | `detune` |
| 2 | DECAY | `vca_env` |
| 3 | VCF ENV | `vcf_env` |
| 4 | RESONANCE | `resonance` |
| 5 | CUTOFF | `cutoff` |
| 6 | FM LVL | `fm_lvl` |
| 7 | SUB LVL | `sub_lvl` |
| 8 | NOISE LVL | `noise_lvl` |
| 9 | MOD RATE | `lfo_rate` |
| 10 | MOD DEPTH | `lfo_lvl` |
| 11 | ENV/CV LVL | `env_cv` |
| 12 | WAVE | `wave` |
| 13 | FILTER | `fmode` |
| 14 | VOICE | `voice` |
| 15 | VOICE CTRL 1 | `v1` |
| 16 | VOICE CTRL 2 | `v2` |
| 17 | VOICE CTRL 3 | `v3` |
| 18 | VOICE CTRL 4 | `v4` |
| 19 | VOICE CTRL 5 | `v5` |
| 20 | VOICE CTRL 6 | `v6` |
| 21 | FM RATIO | `fm_ratio` |
| 22 | DRIVE POS | `drive_pos` |
| 23 | CURVE | `curve` |
| 24 | ACCENT | `acc_amt` |
| 25 | SWEEP | `acc_sweep` |
| 26 | SLIDE TIME | `slide_time` |
| 27 | VCF ATK | `vcf_atk` |
| 28 | VCF DEC | `vcf_dec` |
| 29 | ATTACK | `vca_atk` |
| 30 | PITCH DEC | `pitch_dec` |
| 31 | LEVEL | `level` |
| 32 | PAN | `pan` |
| 33 | FILTER MODEL | `fmodel` |
| 34 | KEY TRACK | `keytrack` |
| 35 | SWARM MODE | `sw_mode` |
| 36 | SWARM RATE | `sw_rate` |
| 37 | SWARM MIX | `sw_mix` |
| 38 | MOD WAVE | `mod_wave` |
| 39 | MOD DEST | `mod_dest` |
| 40 | MOD SYNC | `mod_sync` |
| 41 | RELEASE | `vca_rel` |
| 42 | SELECT/GATE | `sel` |
| 43 | BACK/NOTE | `note` |
| 44 | DELAY TIME | `dly_time` |
| 45 | DELAY IN LVL | `dly_in` |
| 46 | FEEDBACK | `dly_fb` |
| 47 | DRY/WET | `dly_wet` |
| 48 | DELAY MODE | `dly_mode` |
| 49 | GATE/DUCK | `gd_mode` |
| 50 | DEPTH | `gd_depth` |
| 51 | HOLD | `gd_hold` |
| 52 | ATTACK | `gd_atk` |
| 53 | RELEASE | `gd_rel` |
| 54 | DUCK MIDI CH | `gd_ch` |
| 55 | TRACK | `track` |
| 120 | LEVEL 1 | `mix_lvl1` |
| 121 | LEVEL 2 | `mix_lvl2` |
| 122 | LEVEL 3 | `mix_lvl3` |
| 123 | LEVEL 4 | `mix_lvl4` |
| 124 | LEVEL 5 | `mix_lvl5` |
| 125 | LEVEL 6 | `mix_lvl6` |
| 126 | LEVEL 7 | `mix_lvl7` |
| 127 | LEVEL 8 | `mix_lvl8` |
| 128 | PAN 1 | `mix_pan1` |
| 129 | PAN 2 | `mix_pan2` |
| 130 | PAN 3 | `mix_pan3` |
| 131 | PAN 4 | `mix_pan4` |
| 132 | PAN 5 | `mix_pan5` |
| 133 | PAN 6 | `mix_pan6` |
| 134 | PAN 7 | `mix_pan7` |
| 135 | PAN 8 | `mix_pan8` |
| 136 | DLY SEND 1 | `mix_snd1` |
| 137 | DLY SEND 2 | `mix_snd2` |
| 138 | DLY SEND 3 | `mix_snd3` |
| 139 | DLY SEND 4 | `mix_snd4` |
| 140 | DLY SEND 5 | `mix_snd5` |
| 141 | DLY SEND 6 | `mix_snd6` |
| 142 | DLY SEND 7 | `mix_snd7` |
| 143 | DLY SEND 8 | `mix_snd8` |
| 144 | MASTER | `mix_master` |
| 146 | PRESET SLOT | `pr_slot` |
| 156 | SOUND RND AMT | `rnd_amt` |
| 157 | STEP RND AMT | `srnd_amt` |
| 158 | TIMBRE | `timbre` |
| 159 | MORPH | `morph` |
| 163 | SUSTAIN | `sustain` |
| 164 | VOICE CTRL 7 | `v7` |
| 165 | VOICE CTRL 8 | `v8` |
| 166 | VOICE CTRL 9 | `v9` |
| 167 | VOICE CTRL 10 | `v10` |
| 168 | VOICE CTRL 11 | `v11` |
| 169 | VOICE CTRL 12 | `v12` |
| 170 | VOICE CTRL 13 | `v13` |
| 171 | VOICE CTRL 14 | `v14` |
| 172 | VOICE CTRL 15 | `v15` |
| 173 | VOICE CTRL 16 | `v16` |
| 174 | VOICE CTRL 17 | `v17` |
| 175 | VOICE CTRL 18 | `v18` |
| 176 | VOICE CTRL 19 | `v19` |
| 177 | VOICE CTRL 20 | `v20` |
| 178 | VCF SUSTAIN | `vcf_sus` |
| 179 | VCF RELEASE | `vcf_rel` |
| 180 | CHAOS RATE | `chaos_rate` |
| 181 | CHAOS WILD | `chaos_wild` |
| 182 | CHAOS DEST | `chaos_dest` |
| 183 | CHAOS | `chaos_depth` |
| 184 | SHIFT FREQ | `shift_freq` |
| 185 | SHIFT FEEDBACK | `shift_fb` |
| 186 | SHIFT MODE | `shift_mode` |
| 187 | SHIFT MIX | `shift_mix` |
| 188 | CHAOS 1 | `mix_chs1` |
| 189 | CHAOS 2 | `mix_chs2` |
| 190 | CHAOS 3 | `mix_chs3` |
| 191 | CHAOS 4 | `mix_chs4` |
| 192 | CHAOS 5 | `mix_chs5` |
| 193 | CHAOS 6 | `mix_chs6` |
| 194 | CHAOS 7 | `mix_chs7` |
| 195 | CHAOS 8 | `mix_chs8` |
| 196 | SHIFT SEND 1 | `mix_shs1` |
| 197 | SHIFT SEND 2 | `mix_shs2` |
| 198 | SHIFT SEND 3 | `mix_shs3` |
| 199 | SHIFT SEND 4 | `mix_shs4` |
| 200 | SHIFT SEND 5 | `mix_shs5` |
| 201 | SHIFT SEND 6 | `mix_shs6` |
| 202 | SHIFT SEND 7 | `mix_shs7` |
| 203 | SHIFT SEND 8 | `mix_shs8` |
| 204 | TABLE | `tbl` |
| 205 | TABLE SPEED | `tbl_speed` |
| 206 | TABLE DEPTH | `tbl_depth` |
| 207 | TABLE LENGTH | `tbl_len` |
| 208 | TABLE LOOP | `tbl_loop` |
| 209 | TABLE LANE | `tbl_lane` |
| 210 | FRAME 1 | `tf1` |
| 211 | FRAME 2 | `tf2` |
| 212 | FRAME 3 | `tf3` |
| 213 | FRAME 4 | `tf4` |
| 214 | FRAME 5 | `tf5` |
| 215 | FRAME 6 | `tf6` |
| 216 | FRAME 7 | `tf7` |
| 217 | FRAME 8 | `tf8` |
| 218 | FRAME 9 | `tf9` |
| 219 | FRAME 10 | `tf10` |
| 220 | FRAME 11 | `tf11` |
| 221 | FRAME 12 | `tf12` |
| 222 | FRAME 13 | `tf13` |
| 223 | FRAME 14 | `tf14` |
| 224 | FRAME 15 | `tf15` |
| 225 | FRAME 16 | `tf16` |
| 226 | WAVE SEQ | `seq_on` |
| 227 | SEQ SLOT | `seq_slot` |
| 228 | SEQ LENGTH | `seq_len` |
| 229 | SEQ ORDER | `seq_order` |
| 230 | SEQ GLIDE | `seq_glide` |
| 231 | BEND GLITCH | `bend_glitch` |
| 232 | BEND BIT ERROR | `bend_bit` |
| 233 | BEND STUCK | `bend_stuck` |
| 234 | BEND CLOCK | `bend_clock` |
| 235 | BEND SAG | `bend_sag` |
| 236 | BEND SEED | `bend_seed` |

</details>

## Building

Python 3 with Pillow, numpy and scipy, a host gcc (for the skin tool), Zig (`pip install ziglang`); qemu-user for the
tests. No Docker. Only the ARM binary is built and tested.

```
git clone https://github.com/sunskiefer/ZYNTH2
cd ZYNTH2
./build.sh             # build/arm/zynth2.so + the skin -> build/package/
ARCH=aarch64 ./build.sh   # build/arm64/zynth2.so -> build/package-aarch64/  (Gen2, 64-bit)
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
- `tools/lab_tables.py`: the LAB page's 32 factory tables (writes `src/lab_tables.h`).
- `tools/panel_art.py`: builds the five pages from the artwork (`art/panel/`), with the voice selector and the label
  windows (each voice's labels, from `tools/voices.py`).
- `tools/preview.py`: draws a page with chosen values.

## Testing

Offline, every build, as ARM code under qemu-arm and again as ARM64 code under qemu-aarch64 (`ARCH=aarch64 test/...`), and in CI:
- **Every voice on its own** (`test/arm_eng.sh`, `test/eng_test.c`): each of the 23 at its defaults plays in tune (its
  partials on the note; the VIC-20 and AY BUZZ are checked for level only, their registers put A3 up to 2 % off, as on
  the machines), at a sensible level, with no NaN; each deeper control changes the sound; 1140 random settings and
  notes never blow up.
- **The MPC simulation** (`test/arm_sim.sh`, through the VST2 wrapper only): MPC's play and the panel's PLAY, the
  display, TRACK, the VOICE selector (its keys, the data wheel and a Q-Link), CHAOS DEST stepped, SHIFT MIX, all 23
  voices played through the whole plugin, the readout, the encoders, SHIFT functions, the project saved and loaded,
  RESET.

- **The LAB page** (in `test/arm_engine.sh` and `test/arm_sim.sh`): with the page off the output is sample for
  sample the same as without it; a 0.1.x state loads with it off; the table's PITCH, LEVEL and TIMBRE lanes are heard
  on all 23 voices; the wave sequence alternates its slots; each of the bend's five faults changes the sound on all 23
  voices and nothing leaves bounds with all five full; SOUND RANDOM's reach at 10 % and 100 %; a preset's LAB lines
  read back the same; the table's keys, the data wheel and a Q-Link on a frame fader through the wrapper.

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
