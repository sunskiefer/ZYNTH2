ZYNTH2 0.2.1: MIDI control is on again. MIDI CC 20-35 move the first panel's Q-Links and NRPN reaches every parameter by its fixed number (table in the README), on any channel, with no MIDI Learn. Installs over the previous version in place.

**ZYNTH2 0.2.0: the LAB page, and builds for every MPC.**

A chip synth for Force and MPC: 23 retro sound chips as voices, eight tracks, a step sequencer. New in 0.2.0:

- **LAB, a fifth page**, the chip players' own way of making sound, per track: **TABLE** (tracker-style instrument
  tables: 16 frames of pitch, level, timbre, morph and wave; 32 factory tables, 8 of your own), **WAVE SEQ** (eight
  slots of the voice's controls, each new note the next) and **BEND** (circuit bending: GLITCH, BIT ERR, STUCK, CLOCK,
  SAG). SOUND RANDOM takes it along.
- 0.1.x projects and presets load, with the LAB page off.

**Which file:**

| File | For |
|---|---|
| `ZYNTH2-0.2.0-mpc-armv7.zip` | Akai Force and the 32-bit MPCs (Live, Live II, One, One+, X, X SE, Key 61, Key 37), MPC OS 3.x. With `install.sh`. |
| `ZYNTH2-0.2.0-mpc-aarch64.zip` | the 64-bit MPCs (MPC Live III, XL, One G2, Key 37 G2). With `install.sh`. |
| `ZYNTH2-0.2.0-mpc-sdk.zip` | MPC OS 3.10.1 and later, any MPC: one plugin folder with both builds, to copy into a `VST2 Plugins` / Synths folder. |
| `ZYNTH2-0.2.0-source.zip` | the complete source of this build. |

The 32-bit build's 0.2.0 was run on a Force by its author. The 64-bit build passes the same tests as ARM64 code under
qemu and has not been run on a device yet. The manual: [docs/USER_GUIDE.md](https://github.com/sunskiefer/ZYNTH2/blob/main/docs/USER_GUIDE.md).

Free, not for sale (LXR02 Open-Source license, non-commercial). Tips: [ko-fi.com/lcronx](https://ko-fi.com/lcronx)
