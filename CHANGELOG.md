# Changelog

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
