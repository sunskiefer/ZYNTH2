# Changelog

## 0.2.1
- MIDI control switched back on (it had been off since the first version): MIDI CC 20-35 move the first panel's Q-Links and NRPN reaches every parameter by its fixed number, on any channel, with no MIDI Learn. The table of numbers is in the README. This is what lets the AXiS phone app's ZYNTH2 presets move the knobs straight away. Nothing else changed; installs over the last version in place.

## 0.2.0
"Something is needed to give it a different style of synthesis": a fifth page, **LAB**, with the three ways the chips'
own music players made sound. Per track, all off until switched on.
- **TABLE: instrument tables**, as chip-music trackers have them. A note steps through up to 16 frames; each frame
  sets the pitch (semitones, -24..+24), the level (the chips' 16 volume steps), the voice's TIMBRE and MORPH controls
  and its WAVE (its first control, options up or down). SPEED 25 / 50 / 60 / 100 / 200 frames a second or a 16th,
  32nd or 64th of MPC's tempo; LEN 1-16; DEPTH; ONCE / LOOP / PING. **32 factory tables** (arpeggio chords, trills,
  slides, KICK DROP, LASER, COIN, POWER UP, gates, echoes, sweeps) and **8 USER tables** drawn on sixteen faders.
- **WAVE SEQ: eight slots**, each the voice's twelve own controls; every new note plays the next slot. STORE, LEN 1-8,
  FWD / PING / RND, GLIDE. A slot's tap puts it on the VOICE page's faders.
- **BEND: circuit bending** on every voice: GLITCH, BIT ERR, STUCK, CLOCK, SAG, and SEED FREE / LOCK.
- **SOUND RANDOM takes the LAB page along**, scaled by its amount: a table (gentle ones only below 35 %), the bend's
  faults (at most 0.85 x the amount squared), and with WAVE SEQ on its slots. VOICE RESET clears the track's LAB page.
- Q-Links for the page (LAB 1-4), the data wheel on every control of it, the readout naming each frame.
- **For the new MPC OS and the next generation of MPC:** a 64-bit aarch64 build for the Gen2 MPCs (MPC Live III, XL,
  One G2, Key 37 G2) beside the 32-bit ARMv7 one (`ZYNTH2-0.2.0-mpc-armv7.zip`, `ZYNTH2-0.2.0-mpc-aarch64.zip`), and
  `ZYNTH2-0.2.0-mpc-sdk.zip` for MPC OS 3.10.1 and later: one folder for every MPC, with both builds in it. The zips
  carry `plugin.json`. The 64-bit code passes the same three test suites under qemu-aarch64; it has not been run on a
  Gen2 device yet. A project saved on one generation loads on the other. `ARCH=aarch64 ./build.sh` builds it.
- Nothing was moved or removed on the four existing pages. **0.1.x projects and presets load**, with the LAB page off;
  with it off the sound is sample for sample 0.1.1's (a test checks this). The state chunk is version 3 (version 2 is
  read). 34 parameters and 3 keys were appended (240 in all); the existing ones keep their numbers.

## 0.1.1
After the first test on a Force (0.1.0: "most voices make the same sounds", "MOD RATE and MOD DEPTH don't do anything").
- **Every voice has its own home sound.** In 0.1.0 OPLL and VRC7 were the same patch, as were Y8950 and OPL2; the two
  SIDs and most of the square-wave chips were nearly the same. Each voice now starts on what is particular to its chip
  (the SN76489's periodic-noise bass, POKEY's high-pass ring, the VIC-20's bass voice, the SID 6581's filtered PWM
  pulse, the 8580's combined waveform, a different FM patch on every FM chip, the Game Boy's wave channel...). A test
  now fails if two voices' home sounds are less than 4 dB apart.
- **The chain is open on every home sound:** CUTOFF fully up and no filter envelope. In 0.1.0 every voice went through
  the filter at 0.6, which rounded the chips off.
- **A new filter: the Wasp**, as two more FILTER MODELs beside POLIV and DIODE: **WASP** (low-pass / band-pass) and
  **W.HP** (high-pass / notch; the PANEL's LP / BP switch picks). It is the home filter of every voice. No control
  was added or moved: the MODEL bar has four cells in the place of two.
- **MOD RATE / MOD DEPTH:** the modulator starts aimed at PITCH (heard on every voice), and its WAVE destination now
  moves a control that is always heard (it was aimed at controls that are silent at many settings, such as the AY's
  noise pitch with the noise off). A test checks PITCH, CUTOFF and WAVE on all 23 voices.
- The voices' home sounds are balanced in level. Starter sounds updated for the new homes.

## 0.1.0
- **ZYNTH2: LXRXXL ZYNTH with every voice replaced by a retro sound chip.** 23 voices: AY, AY BUZZ, TURBO AY, SN76489,
  SAA1099, POKEY, VIC-20, SID 6581, SID 8580, SCC, OPLL, VRC7, Y8950, OPL2, OPL3, OPN2, OPM, PAULA, ATARI STE, BEEPER,
  DAC6, NES 2A03, GAME BOY. Each has 20 controls of its own and 8 starter sounds (184 in all).
- Twelve voices run on chip cores (emu2149, emu76489, emu2212, emu2413: MIT; ymfm: BSD-3-Clause); eleven are models
  written for ZYNTH2. No GPL code.
- The sequencer, the voice chain (SUB, NOISE, FM, SWARM, DRIVE, filter, ADSRs), the delay, CHAOS, SHIFT, the mixer,
  the presets and the layout are LXRXXL ZYNTH 0.2.2's, unchanged: every control is where it was.
- The accent is green (#66D64E) and the logo reads ZYNTH2. A new factory project: one chip per track, six patterns.
- A new plugin beside LXRXXL ZYNTH (its own name, id and data folder `/sdcard/ZYNTH2`): both can be installed.
  ZYNTH's projects and presets do not load in ZYNTH2.
- Built on the wrapper with the Q-Link and automation fix (mpc-vst-plugins #486-#489) and the L'Cronx-safe release tools.
- Not yet tested on a device.
