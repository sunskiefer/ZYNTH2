# Changelog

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
