# The voice map: from LXRXXL ZYNTH to ZYNTH2

ZYNTH2 keeps LXRXXL ZYNTH's track (the chain after the voice, the sequencer, the effects) and puts a sound chip where
each of ZYNTH's voices was. No voice of ZYNTH's is left, and with them went Mutable Instruments' code and the DX7
algorithm table.

## 1. One track's voice

```mermaid
flowchart LR
  CH["the CHIP (one of 23):<br/>a core (src/chipx.cc) or<br/>a model (src/eng_chips.c)"] --> PM["FM LVL x FM RATIO"]
  PM --> MIX((mix))
  SUB["SUB"] --> MIX
  NOISE["NOISE"] --> MIX
  MIX --> SW["SWARM"] --> PRE["DRIVE (PRE)"] --> FLT["FILTER<br/>Polivoks / Diode"] --> POST["DRIVE (POST)"] --> VCA["VCA<br/>ADSR"] --> OUT["LEVEL, PAN"]
```

Everything after the chip is LXRXXL ZYNTH's (`src/voice.c`), unchanged. Each engine slot owns one bank of chip cores,
made once when the plugin loads (`mi_new`): nothing is allocated while playing.

## 2. The 23 voices

| Voice | Where from | How it works |
|---|---|---|
| AY | emu2149 (MIT) | the core's three tone channels on the note (STACK, SPREAD), its noise generator and mixer; the 12-bit periods from the note and the CLOCK; volumes in the chip's 16 steps |
| AY BUZZ | emu2149 (MIT) | channel A's volume handed to the hardware envelope, whose period is set from the note (clock / 256 or 512 / f); channel B a tone beside it, channel C noise |
| TURBO AY | emu2149 (MIT) | one, two or three cores, each with three channels, detuned against each other |
| SN76489 | emu76489 (MIT) | three tone channels (10-bit periods), the noise channel white or periodic at its three rates or tied to tone 3; BASS BUZZ plays the periodic noise at the note |
| SAA1099 | written here | three squares at the chip's frequencies (15625 * 2^octave / (511 - n)), an 18-bit noise register, the envelope generator in 16 steps shaping the channels |
| POKEY | written here | four dividers on the chip's clock, each tick sampling the 4, 5, 9 and 17-bit polynomial counters as the distortion says; the chip's time counted in its own clocks, each output sample the mean over them; the high-pass flip-flop |
| VIC-20 | written here | three squares and a noise register on 7-bit dividers (clock / D / (128 - x), D by voice), an extra bass voice |
| SID 6581 | written here | three 24-bit accumulators, waveforms from their bits (combined ones as the AND, weakened as on the 6581), the 23-bit noise register clocked by bit 19, sync, ring, a two-integrator multimode filter with the 6581's range and distortion; 4x oversampled |
| SID 8580 | written here | the same model with the 8580's clean combined waveforms and even filter range |
| SCC | emu2212 (MIT) | the core's five channels; the 32-byte wave written to the chip from the wave bank (WAVE A to B, SKEW, FOLD, SMOOTH, BITS) whenever those controls move |
| OPLL | emu2413 (MIT) | channel 1 of the core, clocked for a 44.1 kHz native rate; the USER patch (registers 0-7) from the faders, or one of the chip's fifteen ROM patches |
| VRC7 | emu2413 (MIT) | the same core set to the VRC7's patch ROM |
| Y8950 | ymfm (BSD-3-Clause) | channel 1 of ymfm's Y8950: two sine operators, separate modulator and carrier envelopes |
| OPL2 | ymfm (BSD-3-Clause) | channel 1 of ymfm's YM3812: two operators, the four waveforms |
| OPL3 | ymfm (BSD-3-Clause) | ymfm's YMF262 in its own (NEW) mode: channel 1 as two operators, or channels 1 + 4 paired as four; the eight waveforms |
| OPN2 | ymfm (BSD-3-Clause) | channel 1 of ymfm's YM2612: four operators, eight algorithms, the chip's LFO |
| OPM | ymfm (BSD-3-Clause) | channel 1 of ymfm's YM2151: four operators, eight algorithms, the note as key code and key fraction |
| PAULA | written here | up to four 8-bit channels reading a wave of 8 to 128 bytes at an integer period of the 3.55 MHz clock, no interpolation; a second channel modulating volume (6-bit) or period |
| ATARI STE | written here | four software-mixed voices written to an 8-bit DMA stream at 6.25, 12.5, 25 or 50 kHz, held (or interpolated) to the output |
| BEEPER | written here | one bit: pulse channels sharing it (OR, XOR or a count against a threshold), changing only at the engine's LOOP RATE |
| DAC6 | written here | three software voices from the wave bank, written to a DAC of 1 to 6 bits at the program's loop rate |
| NES 2A03 | written here | the pulse channels on 11-bit timers with the four duties, the 32-step 4-bit triangle, the 15-bit noise register at its 16 periods (long or 93-step) |
| GAME BOY | written here | the pulse channels (131072 / (2048 - x)), the 32-sample 4-bit wave channel, the 15 or 7-bit noise register |

The FM chips are clocked so that their own sample rate is 44.1 kHz (an OPL makes a sample every 72 clocks), and the
F-numbers are worked out for that clock: the same tuning, no resampling. Their key stays on while the note is held or
the plugin's amp envelope is still open, so the chip's own envelope and the plugin's ADSR work together.

Every voice has **20 controls** (`tools/voices.py`): V1-V6 its main ones, V7-V12 its deeper ones (read by the
engine itself), V13-V20 the same eight kinds on every voice (OCTAVE, FINE, VIBRATO, a modulation envelope's ATTACK
and DECAY, the envelope to two of the voice's controls, velocity to one), applied in `src/voice.c`.

## 3. What came from LXRXXL ZYNTH (unchanged)

The sequencer (`seq.c`), the front panel's logic (`ui.c`), the delay (`fx.c`), CHAOS and SHIFT (`alien.c`), the mixer,
the presets (`preset.c`), the state chunk (`store.c`), the randomizers (`random.c`, `seqgen.c`: only which voices get
which style changed), the layout (`layout.conf`: every control where it was) and the Force integration (`engine.c`,
the VST2 wrapper).
