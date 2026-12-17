# ZYNTH2: the user guide

**A chip synth for Force and MPC: 23 retro sound chips as voices.** The AY and its buzzer, the SID, POKEY, the SCC, the
OPL and OPN families, Paula, the NES, the Game Boy, a 1-bit beeper and more, each with its own controls, through
ZYNTH2's sequencer, filter, delay, CHAOS and SHIFT.

This guide covers everything: the pages, every control, the 23 voices and their 184 starter sounds, the sequencer,
the two randomizers, CHAOS and SHIFT, the mixer, presets, Q-Links and automation, and some recipes. The
[README](../README.md) has the short version, installing and building.

---

## Contents

1. [The idea in one minute](#1-the-idea-in-one-minute)
2. [First five minutes](#2-first-five-minutes)
3. [How a track makes sound](#3-how-a-track-makes-sound)
4. [The five pages](#4-the-five-pages)
   - [PANEL: the performance front](#41-panel-the-performance-front)
   - [VOICE: the voice and its envelopes](#42-voice-the-voice-and-its-envelopes)
   - [FX MOD: delay, CHAOS, SHIFT, drive, filter, swarm, modulator, presets](#43-fx-mod)
   - [MIXER](#44-mixer)
   - [LAB](#45-lab)
5. [The 23 chip voices](#5-the-23-chip-voices)
6. [Starter sounds, home sounds and each voice's memory](#6-starter-sounds-home-sounds-and-each-voices-memory)
7. [The sequencer](#7-the-sequencer)
8. [STEP RANDOM: the melodic generator](#8-step-random-the-melodic-generator)
9. [SOUND RANDOM](#9-sound-random)
10. [CHAOS and SHIFT](#10-chaos-and-shift)
11. [Presets: sounds and performances](#11-presets-sounds-and-performances)
12. [Playing it from MPC: notes, tracks, automation, Q-Links](#12-playing-it-from-mpc)
13. [Recipes](#13-recipes)
14. [Every key combination](#14-every-key-combination)
15. [Questions and troubleshooting](#15-questions-and-troubleshooting)
16. [Lessons: step by step](#16-lessons-step-by-step)
17. [The LAB page: tables, wave sequence, bend](#17-the-lab-page-tables-wave-sequence-bend)

---

## 1. The idea in one minute

- **Eight tracks**, each a monophonic synth with its own step sequence (up to 64 steps), like the LXR-02 or a
  DB-01, running in MPC's tempo and transport.
- **Each track picks a voice** (one of 23). The voice is the oscillator: a sound chip (an AY, a SID, an FM chip, a
  wavetable chip, a 1-bit beeper...). Everything after it is shared: SUB, NOISE, FM, SWARM, DRIVE, the
  filter (Polivoks, diode or Wasp), the amp ADSR, the delay, CHAOS and SHIFT.
- **Each voice has 20 controls of its own** on the VOICE page, and **8 starter sounds**. Each track remembers every
  voice's whole sound: switch from SID 6581 to OPL3 and back and the SID is as you left it.
- **The front page is for playing:** TIMBRE and MORPH (the voice's two most expressive controls), the filter, the
  ADSR, the modulator, CHAOS and SHIFT, the randomizers.
- **STEP RANDOM writes music** (chords, arpeggios, leads, bass lines, hits over a harmony the pattern keeps);
  **SOUND RANDOM** makes a new sound that suits the voice.

---

## 2. First five minutes

1. Load **ZYNTH2** (L'Cronx) on a plugin track. The factory project is loaded: one voice per track.
2. Press **play** on MPC (or ▷ on the PANEL). Pattern A1 plays.
3. Tap **TRACK 1..8** on the PANEL to pick a track. Every knob now shows that track's sound.
4. Turn **TIMBRE** and **MORPH**: they are the voice's two most expressive controls (the readout names them).
5. Go to the **VOICE** tab. Tap **◄ ►** next to the voice's name to change voice. Tap **SOUND ◄ ►** (the middle
   column) to step through that voice's eight starter sounds.
6. Back on the PANEL, tap the yellow **STEP RANDOM** key (the "?" left of the big green button): the selected track
   gets a new line that fits the pattern's harmony. Tap it on a few tracks: they play together.
7. Turn **CHAOS** (top right of the PANEL) up a little: every track starts to drift on its own. Turn **SHIFT** up:
   the tracks' frequency-shifted copies join in.
8. Save it: **FX MOD** tab, **PERF**, pick a **SLOT**, **SAVE**, **SAVE** again.

---

## 3. How a track makes sound

```
 VOICE (one of 19, its 20 controls)
   │  + UNISON: a second, detuned copy of the voice (SWARM MODE)
   ▼
 FM LVL × FM RATIO (phase modulation of any voice)
   ▼
 + SUB (an octave down, SQR / SAW / TRI)  + NOISE
   ▼
 SWARM (BBD detune)  →  DRIVE (PRE)  →  FILTER (Polivoks 12 dB or diode ladder, LP / BP)  →  DRIVE (POST)
   ▼
 VCA (the amp ADSR)  →  LEVEL, PAN  →  the mix
                                   ├─ DLY SEND  → the DELAY  ─┐
                                   ├─ SHIFT SEND → SHIFT ─────┼→ MASTER
                                   └─ (dry) ──────────────────┘
 CHAOS moves PITCH, CUTOFF, TIMBRE, PAN or ALL of every track, each from its own angle.
```

The modulators of a track: the **filter envelope** (ADSR, amount VCF ENV), the **amp envelope** (ADSR), the **pitch
envelope** (PITCH AMT, PITCH DEC), the **modulator** (an LFO: TRI SAW SQR S&H NOISE, to PITCH CUTOFF DRIVE or WAVE),
the voice's own **modulation envelope** (ENV ATTACK, ENV DECAY, to two of the voice's controls), **velocity** (to one
of the voice's controls), **accent** (ACCENT AMOUNT, SWEEP), **slide**, **vibrato**, and the shared **CHAOS**.

---

## 4. The five pages

MPC shows five tabs: **PANEL**, **VOICE**, **FX MOD**, **MIXER**, **LAB**. PANEL, VOICE and LAB (and FX MOD's DRIVE,
FILTER, SWARM and MODULATOR) edit the **selected track**. The delay, CHAOS and SHIFT are shared by all tracks. MIXER shows
all eight tracks at once.

A **readout** strip at the bottom of VOICE, FX MOD, MIXER and LAB shows the last control you touched, its track and its
value in words (`T3   CUTOFF   75`, `T1   SID 6581 PULSE WIDTH   50`, `SHIFT FREQ   +250 Hz`). The PANEL's three-character
display shows the tempo, or a value while you turn it.

### 4.1 PANEL: the performance front

![PANEL](img/panel.png)

| Control | What it does |
|---|---|
| **DELAY: DRY/WET, TIME** | the delay's mix and time (TIME's ring: musical divisions when the delay follows the beat) |
| **STEP RANDOM** (yellow key, "?") and its knob | a new line on the selected track; **SHIFT + it**: its setup ([§8](#8-step-random-the-melodic-generator)). The knob: the density |
| **The big green key** | **VOICE RESET**: the selected track's voice back to its home sound. **SHIFT + it**: MUTE ALL (again: all back) |
| **SOUND RANDOM** (green key, warning sign) and its knob | a new sound for the selected track; **SHIFT + it**: every track ([§9](#9-sound-random)). The knob: how far |
| **CHAOS** | how much CHAOS moves every track ([§10](#10-chaos-and-shift)) |
| **SHIFT** | how loud the SHIFT bus comes back into the mix |
| **DRIVE** | the overdrive (before or after the filter: FX MOD) |
| **TIMBRE / MORPH** | the voice's two most expressive controls (they move the same faders as the VOICE page; table in [§5](#5-the-23-chip-voices)) |
| **SUB: SQR / SAW / TRI** | the SUB oscillator's wave |
| **BP / LP** | the filter's band-pass or low-pass (with the model W.HP: notch or high-pass) |
| **VCF ENV / RESONANCE / CUTOFF** | the filter envelope's amount, the resonance (it sings near the top), the cutoff |
| **ATTACK / DECAY / SUSTAIN / RELEASE** | the amp ADSR. SUSTAIN at the top: the note holds while the key or step does. SUSTAIN at 0: it dies away over DECAY (plucks, keys) |
| **MOD RATE / MOD DEPTH** | the modulator's speed and amount (its wave and destination: FX MOD) |
| **SUB LVL** | the sub oscillator, an octave down |
| **SELECT/GATE, BACK/NOTE** | the step encoders: the selected step, and its note (it plays) |
| **The display** | the tempo (its last dot lit: MPC's tempo), a value while you turn it, the function in use |
| **TRACK 1-8, LINK, MUTE** | the selected track; LINK: this track plays the steps of the track before it; MUTE. **SHIFT + MUTE** = RESET (the factory project) |
| **SHIFT, ▷, □, ○** | SHIFT; play, stop, record (with MPC stopped the panel runs its own clock) |
| **◄ BAR ►, -1 OCT / +1 OCT, TAP** | the bar of a long pattern you see; the octave of the step keys' notes; tap tempo |
| **The 16 step keys** | toggle steps; with SHIFT: the 16 functions printed under them ([§7](#7-the-sequencer)) |

### 4.2 VOICE: the voice and its envelopes

![VOICE](img/voice.png)

**Top left: VOICE** (the display) with **◄ ►**: the selected track's voice. Tap the arrows, drag the display, turn the
data wheel or a Q-Link.

**The voice's 20 faders.** Each has a label window that names it; names and meanings change with the voice ([§5](#5-the-23-chip-voices)).

| Where | Faders | What they are |
|---|---|---|
| Top row, left | **V1-V6** | the voice's main controls |
| Bottom row, left | **V7-V12** | the voice's deeper controls |
| Bottom row, right | **V13-V20** | the same eight kinds on every voice, aimed at the voice's own controls: **OCTAVE** (-2..+2), **FINE** (±1 semitone), **VIBRATO** (it comes in after the attack), **ENV ATTACK / ENV DECAY** (a modulation envelope), **ENV > a**, **ENV > b** (the envelope to two of the voice's controls, up or down from the centre), **VEL > c** (velocity to one control, up or down) |

**Top row, right: the envelopes, the same on every voice.**

| Faders | |
|---|---|
| **AMP ENV**: ATTACK, DECAY, SUSTAIN, RELEASE | the amp ADSR (the same as the PANEL's four knobs) |
| **FILTER ENV**: ATTACK, DECAY, SUSTAIN, RELEASE | the filter ADSR (its amount: the PANEL's VCF ENV) |

**The centre column.** ACCENT **AMOUNT**, **SWEEP** (accents in a row push the filter further), **SLIDE TIME**,
**FM RATIO** and **FM LVL** (FM on any voice), **SOUND ◄ ►** with the starter sound's name, **PITCH AMT** and
**PITCH DEC** (the pitch envelope: up to +4 octaves, falling into the note).

A stepped fader (ALGO, SHAPE, WAVE, MODEL, TYPE...) picks its option along its travel; the readout shows the option.

### 4.3 FX MOD

![FX MOD](img/fx_mod.png)

**The DELAY** (shared): TIME, IN LVL, FEEDBACK, DRY/WET, **ADD** (feed new sound into a held loop), **HOLD** (freeze
the loop), **REVERSE**, **TAP SYNC** (tap the time; off: TIME follows MPC's beat in divisions or free in ms),
**MODE** TAPE (the time bends the pitch, warm repeats) or DIGITAL (clean, crossfaded).

**The presets**: SLOT, SOUND, PERF, SAVE, LOAD ([§11](#11-presets-sounds-and-performances)).

**CHAOS** (shared): **RATE**, **WILD**, and **DEST** (PITCH, CUTOFF, TIMBRE, PAN, ALL) ([§10](#10-chaos-and-shift)).

**SHIFT** (shared): **FREQ** (the centre is 0; left: down, right: up, up to ±2 kHz), **FEEDBACK** (the barber pole),
**SHIFT / RING** ([§10](#10-chaos-and-shift)).

**For the selected track:**

| Section | Controls |
|---|---|
| **DRIVE** | POSITION (PRE / POST the filter), CURVE (SOFT / HARD / FOLD) |
| **FILTER** | MODEL, four of them: **POLIV** (the Polivoks, 12 dB state-variable), **DIODE** (a diode ladder), **WASP** (the Wasp's gritty CMOS filter: low-pass, or band-pass with the PANEL's BP / LP switch on BP) and **W.HP** (the same Wasp filter as a high-pass, or a notch with the switch on BP). KEY TRACK (the cutoff follows the note), **NOISE** (white noise into the filter) |
| **SWARM** | MODE (BBD: a bucket-brigade chorus of detuned copies / UNISON: a second, detuned copy of the voice), RATE, SPREAD (the detune), MIX |
| **MODULATOR** | WAVE (TRI SAW SQR S&H NOISE), DEST (PITCH CUTOFF DRIVE WAVE: WAVE moves the voice's main control), FREE / TEMPO (Hz, or note divisions of MPC's tempo); its RATE and DEPTH are on the PANEL |

### 4.4 MIXER

![MIXER](img/mixer.png)

Eight strips and MASTER. Each strip: the track's number, **PAN**, **DLY SEND**, **CHAOS** (how much CHAOS moves this
track), **SHIFT** (how much of this track goes to the SHIFT bus), the **LEVEL** fader, **MUTE** and **SOLO**. Any
track, not only the selected one.

---

### 4.5 LAB

New in 0.2.0: three things the chips' own music players did that a plain synth voice does not, for the selected
track. **TABLE** (top): a note steps through up to sixteen frames that change its pitch, level and sound.
**WAVE SEQ** (bottom left): eight stored settings of the voice; each new note plays the next. **BEND** (bottom
right): circuit-bending faults. All of it is off until you switch it on. The whole page is explained in
[section 17](#17-the-lab-page-tables-wave-sequence-bend).

---

## 5. The 23 chip voices

**Every fader of every voice is explained in [VOICES.md](VOICES.md).** What each chip is and where it came from is
in [CHIPS.md](CHIPS.md). This section is the overview.

Every voice is a retro sound chip. Twelve run on open-source chip cores (the chip's own registers are programmed from
the voice's controls, as a tracker or a sound driver would); eleven are models written for ZYNTH2 that follow the
chip's own arithmetic where that is what gives it its sound: the register widths that quantise the pitch, the
polynomial counters, the bit depths, the volume steps. The tracks are monophonic; a chip with several channels uses
them all on the one note (STACK, SPREAD, ARP).

**TIMBRE / MORPH** are the PANEL's two knobs for that voice. **V13-V20** are the same on every voice (OCTAVE, FINE,
VIBRATO, ENV ATTACK, ENV DECAY, ENV > a, ENV > b, VEL > c); the last column says what a, b and c are.

| Voice | The chip | Core | V1-V6 (main) | V7-V12 (deeper) | TIMBRE / MORPH | ENV > a, b; VEL > c |
|---|---|---|---|---|---|---|
| **AY** | AY-3-8910 / YM2149: ZX Spectrum 128, Amstrad CPC, MSX, Atari ST | emu2149 (MIT) | MIXER, NOISE, STACK, SPREAD, ARP, ARP SPEED | CLOCK, DAC, CH 2 LEVEL, CH 3 LEVEL, TREMOLO, TREM RATE | NOISE / SPREAD | NOISE, SPREAD; NOISE |
| **AY BUZZ** | the same chip's hardware envelope used as the oscillator: the Atari ST and Spectrum "buzzer" bass | emu2149 (MIT) | SHAPE, TONE LEVEL, TONE RATIO, NOISE LEVEL, NOISE RATE, DETUNE | CLOCK, DAC, TONE FOLLOW, BUZZ DEPTH, BUZZ RATE, SYNC SHIFT | SHAPE / DETUNE | DETUNE, BUZZ DEPTH; TONE LEVEL |
| **TURBO AY** | TurboSound and the ZX Spectrum Next: up to three AY chips, nine voices on one note | emu2149 (MIT) | CHIPS, SPREAD, STACK, MIXER, NOISE, CHIP DETUNE | ARP, ARP SPEED, CLOCK, DAC, TREMOLO, TREM RATE | SPREAD / CHIP DETUNE | SPREAD, CHIP DETUNE; SPREAD |
| **SN76489** | TI-99/4A, BBC Micro, Sega Master System | emu76489 (MIT) | NOISE MODE, NOISE RATE, NOISE LEVEL, SPREAD, STACK, ARP | ARP SPEED, CLOCK, BASS BUZZ, TREMOLO, TREM RATE, CH 3 LEVEL | NOISE LEVEL / SPREAD | NOISE LEVEL, SPREAD; NOISE LEVEL |
| **SAA1099** | Sam Coupe | written here | MIXER, NOISE, STACK, SPREAD, ENVELOPE, ENV RATE | NOISE RATE, OCTAVE SPREAD, ARP, ARP SPEED, CH 2 LEVEL, TREMOLO | NOISE / ENVELOPE | NOISE, ENVELOPE; NOISE |
| **POKEY** | Atari 800 / XL | written here | MODE, HI PASS, STACK, SPREAD, RESOLUTION, CLOCK | POLY RATE, HP DETUNE, ARP, ARP SPEED, TREMOLO, CH 2 LEVEL | MODE / HI PASS | HI PASS, CLOCK; MODE |
| **VIC-20** | the VIC-20's VIC chip | written here | VOICE, STACK, SPREAD, NOISE, PERIOD STEP, CLOCK | VOLUME STEPS, ARP, ARP SPEED, TREMOLO, TREM RATE, BASS MIX | NOISE / PERIOD STEP | NOISE, PERIOD STEP; NOISE |
| **SID 6581** | Commodore 64 (the first SID) | written here | WAVE, PULSE WIDTH, PWM, PWM RATE, RING, SYNC | OSC 2 INTERVAL, OSC 3 INTERVAL, DETUNE, FILTER, FILTER CUTOFF, FILTER RESO | PULSE WIDTH / FILTER CUTOFF | PULSE WIDTH, FILTER CUTOFF; PULSE WIDTH |
| **SID 8580** | Commodore 64C and 128 (the later SID) | written here | WAVE, PULSE WIDTH, PWM, PWM RATE, RING, SYNC | OSC 2 INTERVAL, OSC 3 INTERVAL, DETUNE, FILTER, FILTER CUTOFF, FILTER RESO | PULSE WIDTH / FILTER CUTOFF | PULSE WIDTH, FILTER CUTOFF; PULSE WIDTH |
| **SCC** | Konami SCC+ (MSX): five channels of 32-byte waves | emu2212 (MIT) | WAVE A, WAVE B, MORPH, STACK, SPREAD, BITS | SMOOTH, FOLD, WAVE SKEW, ARP, ARP SPEED, CH LEVELS | MORPH / SMOOTH | MORPH, SMOOTH; MORPH |
| **OPLL** | YM2413: MSX-MUSIC / FM-PAC | emu2413 (MIT) | PRESET, MOD MULT, CAR MULT, MOD LEVEL, FEEDBACK, ATTACK | DECAY, SUSTAIN, MOD WAVE, CAR WAVE, LFO, KEY SCALE | MOD LEVEL / FEEDBACK | MOD LEVEL, FEEDBACK; MOD LEVEL |
| **VRC7** | Konami VRC7: the OPLL's sibling with its own fifteen patches | emu2413 (MIT) | PRESET, MOD MULT, CAR MULT, MOD LEVEL, FEEDBACK, ATTACK | DECAY, SUSTAIN, MOD WAVE, CAR WAVE, LFO, KEY SCALE | MOD LEVEL / FEEDBACK | MOD LEVEL, FEEDBACK; MOD LEVEL |
| **Y8950** | MSX-AUDIO | ymfm (BSD-3-Clause) | CONNECT, MOD MULT, CAR MULT, MOD LEVEL, FEEDBACK, MOD ATTACK | MOD DECAY, CAR ATTACK, CAR DECAY, SUSTAIN, LFO, KEY SCALE | MOD LEVEL / FEEDBACK | MOD LEVEL, FEEDBACK; MOD LEVEL |
| **OPL2** | YM3812: AdLib and Sound Blaster | ymfm (BSD-3-Clause) | CONNECT, MOD MULT, CAR MULT, MOD LEVEL, FEEDBACK, MOD WAVE | CAR WAVE, ATTACK, DECAY, SUSTAIN, LFO, KEY SCALE | MOD LEVEL / FEEDBACK | MOD LEVEL, FEEDBACK; MOD LEVEL |
| **OPL3** | YMF262: Sound Blaster 16; also the FM half of the Moonsound's OPL4 | ymfm (BSD-3-Clause) | ALGORITHM, MULT 1, MULT 3, MULT 4, LEVEL 1, LEVEL 3 | WAVE, FEEDBACK, ATTACK, DECAY, SUSTAIN, LFO | LEVEL 1 / LEVEL 3 | LEVEL 1, LEVEL 3; LEVEL 1 |
| **OPN2** | YM2612: Sega Mega Drive | ymfm (BSD-3-Clause) | ALGORITHM, MULT 1, MULT 2, MOD LEVEL, FEEDBACK, ATTACK | DECAY, SUSTAIN, DETUNE, MULT 3, LFO AM, LFO PM | MOD LEVEL / FEEDBACK | MOD LEVEL, FEEDBACK; MOD LEVEL |
| **OPM** | YM2151: Sharp X68000 and arcade boards | ymfm (BSD-3-Clause) | ALGORITHM, MULT 1, MULT 2, MOD LEVEL, FEEDBACK, ATTACK | DECAY, SUSTAIN, DETUNE, MULT 3, LFO AM, LFO PM | MOD LEVEL / FEEDBACK | MOD LEVEL, FEEDBACK; MOD LEVEL |
| **PAULA** | Amiga | written here | WAVE A, WAVE B, MORPH, LENGTH, BITS, MODULATION | MOD AMOUNT, MOD RATIO, STACK, SPREAD, ARP, ARP SPEED | MORPH / MODULATION | MORPH, MOD AMOUNT; MORPH |
| **ATARI STE** | the Atari STe's 8-bit DMA sound | written here | WAVE A, WAVE B, MORPH, RATE, BITS, INTERPOLATE | STACK, SPREAD, ARP, ARP SPEED, TREMOLO, TREM RATE | MORPH / RATE | MORPH, RATE; MORPH |
| **BEEPER** | the ZX Spectrum's 1-bit speaker | written here | MODE, PULSE WIDTH, WIDTH SWEEP, DETUNE, STACK, ARP | ARP SPEED, NOISE, LOOP RATE, CLICK, PHASE, DRUM | PULSE WIDTH / WIDTH SWEEP | PULSE WIDTH, WIDTH SWEEP; PULSE WIDTH |
| **DAC6** | the 6-bit DAC of the TRS-80 Color Computer and the Dragon | written here | WAVE A, WAVE B, MORPH, RATE, BITS, STACK | SPREAD, ARP, ARP SPEED, NOISE, TREMOLO, TREM RATE | MORPH / RATE | MORPH, RATE; MORPH |
| **NES 2A03** | Nintendo Entertainment System | written here | CHANNEL, DUTY, DUTY SWEEP, DETUNE, SWEEP, ARP | ARP SPEED, VOLUME STEPS, STACK, SPREAD, TREMOLO, TREM RATE | DUTY / DUTY SWEEP | DUTY, DUTY SWEEP; DUTY |
| **GAME BOY** | Game Boy | written here | CHANNEL, DUTY, WAVE, NOISE WIDTH, NOISE CLOCK, DUTY SWEEP | VOLUME STEPS, SWEEP, STACK, SPREAD, ARP, ARP SPEED | DUTY / WAVE | DUTY, WAVE; DUTY |

Shared controls:

- **STACK:** the chip's channels as UNISON, OCTAVES, FIFTHS, MAJOR, MINOR, SUS 4, MAJ 7 or CLUSTER. **SPREAD** detunes them.
- **ARP:** the chip-tune arpeggio, 4 to 50 notes a second (ARP SPEED): UP, DOWN, UP DOWN, RANDOM over the STACK's
  chord (a major chord when the STACK is UNISON), or OCT UP, MAJOR, MINOR.
- **TREMOLO / VOLUME STEPS:** the volume moved in the 16 steps of a 4-bit volume register.
- **WAVE A / WAVE B / MORPH** (SCC, PAULA, ATARI STE, DAC6, GAME BOY's WAVE): sixteen single-cycle waves (SINE, TRIANGLE,
  SAW, SQUARE, PULSE 25, PULSE 12, ORGAN, STRINGS, BRASS, PIANO, BASS, VOICE, BELL, BUZZ, NOISE, METAL) at the chip's
  own length and bit depth.

Notes on some voices:

- **AY, TURBO AY:** CLOCK is the machine's crystal (CPC 1.00, 1.50, Spectrum and MSX 1.77, Atari ST 2.00, Next 3.55 MHz):
  it sets how finely the 12-bit period register can tune, so high notes drift as they do on the machine. DAC picks the
  AY's or the YM's volume curve.
- **AY BUZZ:** the envelope generator runs at the note's pitch (SHAPE: SAW DOWN, SAW UP, TRIANGLE, TRI INVERT, or the
  one-shot DECAY and ATTACK). The envelope period is a whole number, so the buzz is exact in the bass and up to about
  2 % off around A3, as on the machine; DETUNE moves it against the tone channel. TONE RATIO and TONE FOLLOW place the
  tone channel under or over it.
- **POKEY:** MODE is the chip's distortion (which polynomial counters gate the divider). RESOLUTION 16 BIT joins two
  dividers, as the chip can, for exact tuning; 8 BIT with the 64 kHz or 15 kHz CLOCK gives the Atari's coarse notes.
  HI PASS mixes in channel 1 through the chip's high-pass flip-flop, clocked by a partner at HP DETUNE.
- **VIC-20:** 7-bit dividers: notes are up to 1 % off, as on the machine. PERIOD STEP at the middle is the chip's
  resolution; lower is coarser, higher finer.
- **SID 6581 / 8580:** three oscillators on 24-bit accumulators, the SID's waveforms and combined waveforms from the
  accumulator's bits, hard SYNC, RING modulation, and the chip's own filter (FILTER: OFF, LOW PASS, BAND PASS, HIGH
  PASS, NOTCH) before the plugin's. The 6581 has the weaker combined waveforms, the bent cutoff and the distortion.
  These are models, not reSID: close in character, not bit-exact.
- **OPLL, VRC7:** PRESET USER is the patch made by the faders; the other fifteen are the chip's own ROM patches.
- **Y8950, OPL2, OPL3, OPN2, OPM:** ATTACK and DECAY are times (up is longer); SUSTAIN is the level the chip's own
  envelope holds. The chip's envelope runs under the plugin's amp ADSR. OPL3's ALGORITHM: two operators (FM or
  additive) or four (in series or in parallel). OPN2 and OPM have the eight four-operator algorithms.
- **PAULA:** the pitch is an integer period of the Amiga's 3.55 MHz clock; the shorter the sample (LENGTH), the
  coarser the steps. MODULATION is Paula's attach mode: a second channel modulating the volume (AM) or the period (FM).
- **BEEPER:** one output bit. TRITONE shares the bit between three pulse channels, PHASER XORs two, SQUEEKER counts
  four, OCTODE runs eight very narrow pulses. LOOP RATE is how often the bit can change.

The Moonsound's OPL4 has a sample half that needs its ROM; ZYNTH2 has its FM half, which is the OPL3.

**FM LVL** works on every voice: the voice's sound goes through a short delay line swung by a sine at FM RATIO times
the note: a phase modulation of the tone's own phase.

---

## 6. Starter sounds, home sounds and each voice's memory

- **A voice's home sound has the chain open:** the filter is the WASP model with CUTOFF fully up and no filter envelope,
  so you hear the chip itself. Turn CUTOFF down to filter it. **MOD DEPTH** starts aimed at PITCH (a vibrato); its
  other destinations are on FX MOD.
- **Each voice has 8 starter sounds** (184 in all), picked with **SOUND ◄ ►** on the VOICE page (its name shows between
  the keys). The first one is the voice's **home sound**: the chain set so the chip sounds as itself.
- **Each track remembers every voice's whole sound:** its 20 controls and the chain (filter, envelopes, drive, FM,
  swarm, modulator...). LEVEL and PAN stay the track's whatever the voice.
- **VOICE RESET** (the big green key) brings the voice in use back to its home sound. The other voices' sounds are kept.

| Voice | The eight starter sounds |
|---|---|
| AY | AY, ZX ARP, CPC LEAD, ST CHIP, NOISE HAT, POWER FIFTH, MINOR ARP, WIDE PAD |
| AY BUZZ | AY BUZZ, BUZZ BASS, TRI BUZZ, ST BASS, SQUEAL LEAD, NOISE BUZZ, FIFTH BUZZ, DRONE BUZZ |
| TURBO AY | TURBO AY, TURBO PAD, SUPER CHORD, DOUBLE LEAD, OCTAVE WALL, ARP CHOIR, NOISE WASH, SINGLE CHIP |
| SN76489 | SN76489, PERIODIC BASS, TI LEAD, SMS ARP, WHITE HIT, BBC BUZZ, FIFTH CHORD, BELL PAD |
| SAA1099 | SAA1099, SAM LEAD, ENV SAW, ENV TRI BASS, WIDE CHORD, NOISE SNARE, ZIGZAG, STEREO PAD |
| POKEY | POKEY, BUZZ BASS, POLY5 LEAD, DISTORTED, POLY17 HIT, SIREN, HI PASS PAIR, ATARI ARP |
| VIC-20 | VIC-20, BASS VOICE, SOPRANO LEAD, PERIOD STEP, NOISE CRASH, ARP CHORD, VOLUME STAIRS, BASS PAD |
| SID 6581 | SID 6581, SAW LEAD, PULSE BASS, SYNC LEAD, RING BELL, COMBINED, NOISE DRUM, PWM PAD |
| SID 8580 | SID 8580, CLEAN SAW, PULSE LEAD, TRI PAD, HIGH PASS, NOTCH SWEEP, SYNC BASS, COMBI PAD |
| SCC | SCC, KONAMI LEAD, ORGAN, MORPH PAD, BASS WAVE, CRUSHED, FOLD SAW, BELL ARP |
| OPLL | OPLL, PIANO, VIOLIN, TRUMPET, SYN BASS, VIBRAPHONE, USER FM, ORGAN |
| VRC7 | VRC7, BELL, CASTLEVANIA ORGAN, SLAP BASS, BRASS, SQUARE LEAD, USER FM, HARPSICHORD |
| Y8950 | Y8950, FM PIANO, ADD ORGAN, FM BASS, MSX AUDIO LEAD, BELL, PAD, TREMOLO EP |
| OPL2 | OPL2, ADLIB LEAD, SQUARE BASS, FM BELL, ORGAN, PWM BUZZ, VIBE, FEEDBACK GROWL |
| OPL3 | OPL3, 4-OP PIANO, DOOM BASS, PARALLEL ORGAN, SINGLE OP, SYNTH PAD, METAL BELL, OPL4 STYLE |
| OPN2 | OPN2, GENESIS BASS, SLAP, ELEC PIANO, BRASS, CLEAN GUITAR, SYNTH LEAD, BELL PAD |
| OPM | OPM, X68000 LEAD, ARCADE BASS, ELEC PIANO, STRINGS, TUBULAR BELL, DETUNE KEYS, LFO WOBBLE |
| PAULA | PAULA, PROTRACKER STRINGS, SAW BASS, AM TREMOLO, FM METAL, CHORD STACK, LOW RES, MORPH PAD |
| ATARI STE | ATARI STE, DMA STRINGS, 25K BRASS, 6K GRIT, 12K ORGAN, INTERPOLATED, STACKED, TREMOLO PAD |
| BEEPER | BEEPER, TRITONE, 1 BIT LEAD, PHASER, SQUEEKER, OCTODE, 1 BIT DRUM, BEEP ARP |
| DAC6 | DAC6, COCO SQUARE, DRAGON TRI, 6 BIT ORGAN, LOW RATE, NOISE SNARE, BIT BASS, STACK LEAD |
| NES 2A03 | NES 2A03, PULSE LEAD, TRIANGLE BASS, NOISE HAT, NOISE SNARE, ARP PULSE, DETUNED DUO, CHORD |
| GAME BOY | GAME BOY, PULSE LEAD, WAVE BASS, NOISE HIT, 7 BIT NOISE, WAVE LEAD, SWEEP ZAP, ARP |

Picking a starter sound replaces that voice's sound on the track (save it first as a SOUND preset if you want to
keep it).

---

## 7. The sequencer

As on LXRXXL BAZZLINE (the DB-01's step functions):

- **64 patterns** (4 banks of 16), each with eight tracks of up to **64 steps**. A step has a note, a **velocity**,
  and flags: ACCENT, SLIDE, MOD (the modulator on this step), PITCH ENV.
- **Step keys** toggle steps; **◄ BAR ►** shows the other bars of a long pattern. **SELECT/GATE** picks a step,
  **BACK/NOTE** sets its note (it plays).
- **SHIFT, then a step key:**

| Key | Function |
|---|---|
| 1 ACC, 2 SLIDE, 3 MOD, 4 PITCH ENV | the step keys toggle that flag on the steps |
| 5 LAST STEP | the next step key you press is the track's last step (its length) |
| 6 PLAY MODE | step keys 1-4 pick FORWARD, REVERSE, PING-PONG, RANDOM |
| 7 TRANSP | the step keys transpose the track (0..+12), BACK/NOTE -24..+24 |
| 8 SCALE | the step keys pick the track's scale (CHR MAJ MIN DOR PHR LYD MIX LOC HMN PMJ PMN BLU) |
| 9 ARPEGG | step keys 1-5 pick the arpeggiator: OFF, UP, DOWN, UP-DOWN, RANDOM (root, 3rd, 5th, octave of the scale) |
| 10 LFO | the step keys pick the modulator's wave (1-5), destination (9-12) and FREE / TEMPO (16) |
| 11 RND PATT | STEP RANDOM on the selected track |
| 12 CLEAR | clears the track's steps (and their velocities) |
| 13 COPY, 14 PASTE | copy the track's steps (with velocities) and paste them onto another track or pattern |
| 15 BANK, 16 PATTERN | pick a bank, then a pattern (queued to the end of the playing one) |

- **SHIFT** again (or any function's key) leaves a function.
- **REC** on: notes played into the track are written at the nearest step, with their velocity (112 or more: an
  accent). With MPC stopped they are entered step by step from the selected step.
- **Velocity:** a step's velocity sets how loud and how bright it plays (and drives VEL > on the voice). Steps you
  toggle by hand have the default velocity (100, accented 127).

---

## 8. STEP RANDOM: the melodic generator

The yellow key writes a new line on the **selected track** of the playing pattern. Its knob is the **density**
(10-100 %: from a few notes to every step). Each press draws new numbers, so pressing again gives a new line.

### The harmony

Each pattern keeps a **harmony** that every track generated in it plays over, so tracks generated one at a time fit
together:

- a **key**: a root (C..B) and a mode (MAJOR, MINOR, DORIAN, PHRYGIAN, LYDIAN, MIXOLYDIAN, HARMONIC MINOR);
- a **progression** of four chords over the pattern, one of 24 (I-V-VI-IV, VI-IV-I-V, II-V-I-I, I-VI-III-VII...);
- a **chord colour**: triads, sevenths, sus 2, sus 4 or add 9.

That is 12 × 7 × 24 × 5 = **10 080 harmonies**. The first STEP RANDOM in a pattern picks one. A track whose SCALE is
set keeps its own scale (from C).

### What a track plays: its style

By default (**AUTO**) a track's style follows its voice; you can set it in the setup.

| Style | Voices (AUTO) | The maths |
|---|---|---|
| **BASS** | AY BUZZ | the chords' roots on a Euclidean rhythm (k notes spread evenly over n steps, rotated), with fifths, octaves, approach notes into the next chord, slides and off-beat accents |
| **CHORD** | TURBO AY, SCC, PAULA, ATARI STE, OPL3, Y8950, OPM | one tone of each chord per track (the first CHORD track the root, the next the third, then the fifth...: CHORD tracks build the chords together), moved to the octave nearest the last note (voice leading). Low density: held through the chord; middle: Euclidean stabs; high: pulses |
| **ARP** | AY, SN76489, SAA1099, VIC-20, BEEPER, NES 2A03, GAME BOY | the chord's tones over one to three octaves in the order idx(i) = (a·i + b) mod m, with a coprime to m: up, down and every leap-frog order in between, a new order per chord |
| **LEAD** | SID 6581, SID 8580, OPLL, VRC7, OPL2, OPN2 | a melody from two sine waves, y(i) = A1·sin(2πi/P1 + φ1) + A2·sin(2πi/P2 + φ2), read as scale degrees, landing on a chord tone on every beat, with breaths between phrases and slides between near notes |
| **HITS** | POKEY, DAC6 | sparse Euclidean hits on the high chord tones |

### Velocities

Every step it writes has a velocity, by the track's velocity mode: **FLAT** (all 100), **GROOVE** (the beats strong,
the off-beats soft: the default), **HUMAN** (around 100, loose), **SWELL** (rising through each chord). 112 or more
is an accent.

### The setup: SHIFT + STEP RANDOM

The yellow key blinks, the display says `SET`, and the readout shows the track's settings and the harmony
(`T1   16 STEPS   GROOVE   AUTO LEAD   C MINOR   I-VI-III-VII   SEVENTHS`). In the setup:

| Key | Sets |
|---|---|
| Steps **1-8** (ACC .. SCALE) | the length it writes: **4, 8, 12, 16, 24, 32, 48, 64** steps (lit: the one set) |
| Steps **9-12** (ARPEGG .. CLEAR) | the velocities: **FLAT, GROOVE, HUMAN, SWELL** (lit: the one set) |
| Step **13** (COPY) | the style, round: AUTO, CHORD, ARP, LEAD, BASS, HITS (lit when not AUTO) |
| Step **14** (PASTE) | the key's root a semitone up |
| Step **15** (BANK) | the next mode |
| Step **16** (PATTERN) | a new progression and chord colour (the key kept) |
| **BACK/NOTE** / **SELECT/GATE** | the root / the mode |
| **STEP RANDOM** | a new line on **every track** of the pattern, then back to the steps |
| **SHIFT** | back to the steps |

The length, velocities and style are each track's own; the harmony is the pattern's.

---

## 9. SOUND RANDOM

The green key makes a new sound for the **selected track** (**SHIFT + it**: every track, each with its own draw),
true to its voice. Its knob is how far it goes (0-100 %).

- **A character for the voice's family**, moved towards by the knob's amount, with a little random on top:
  sustained voices go for PAD, LEAD, PLUCK or KEYS; struck voices (BEEPER, OPN2) for RING, BLIP or
  BELL; AY BUZZ for ACID, SUB or PUNCH; any voice now and then for HOME (more often at a low amount). The readout names
  it (`T1   SOUND RANDOM   50 %   PAD`).
- **The voice's own controls** (all 20 but OCTAVE and FINE, so the tracks stay in tune) move by up to the amount;
  a stepped control (an algorithm, a wave, a model) changes option with a chance of 0.7 × the amount.
- **The harsh ones stay tame at low amounts:** DRIVE, RESONANCE, the pitch envelope, FM, NOISE and SUB have a
  ceiling that opens with the square of the amount; the cutoff stays open enough to be heard.
- The voice, LEVEL, PAN, the swarm's mode and the modulator's sync never change. A value never lands where it was,
  nor back where it was before the last press.
- **The LAB page takes part (0.2.0), lightly at low amounts.** Each press may pick a table (below 35 % only the gentle
  ones: trills, CLICK, TREMOLO, DECAY, SWELL, the sweeps; above that any of the 32; often none at all) and sets BEND's
  five faults, each one in or out. A fault's level is at most 0.85 × the amount squared: under 1 % at 10 %, up to 21 %
  at 50 %, up to 85 % at 100 %. With WAVE SEQ on, the selected slot becomes the new sound and the other slots become
  variations of it. To clear it all again: **VOICE RESET**.

---

## 10. CHAOS and SHIFT

Two shared effects that make the synth sound like it comes from somewhere else.

### CHAOS: a modulator that never repeats

A **Lorenz attractor**, the "butterfly" of chaos theory:

```
dx/dt = 10 (y - x)      dy/dt = x (28 - z) - y      dz/dt = x·y - (8/3)·z
```

It never settles and never repeats. Each track reads it **from its own angle** (a different mix of x, y and z), so the
eight tracks drift apart like living things rather than wobbling together like an LFO.

| Control | Where | |
|---|---|---|
| **CHAOS** | PANEL | how much, overall (0: off) |
| **RATE** | FX MOD | how fast the attractor runs |
| **WILD** | FX MOD | from a calm, almost regular orbit (left) to full chaos (right) |
| **DEST** | FX MOD | **PITCH** (±7 semitones at full), **CUTOFF** (±3 octaves), **TIMBRE** (the voice's main control), **PAN**, **ALL** (a little of each) |
| **CHAOS** per track | MIXER | how much this track takes (all at full by default) |

### SHIFT: a frequency shifter and ring modulator

A send bus: each track sends to it with its **SHIFT** knob on the MIXER, and the PANEL's **SHIFT** knob brings it
back into the mix.

- **SHIFT** mode is a true **frequency shifter**: a Hilbert transformer makes the signal's 90-degree twin, and the
  pair is multiplied with a quadrature oscillator. **Every partial moves by the same number of Hz.** A harmonic sound
  turns inharmonic: bells turn into alien metal, voices into radio transmissions, chords into something unearthly.
- **RING** mode multiplies the sound with a sine: the metallic, robotic sum-and-difference tones.
- **FREQ:** the centre is 0 Hz, left shifts down, right shifts up, from fractions of a Hz near the centre up to about
  2 kHz at the ends. The readout shows the Hz.
- **FEEDBACK** sends the shifted sound back in. With a small FREQ it becomes the **barber pole**: an endless rise (or
  fall) that never arrives.

---

## 11. Presets: sounds and performances

On **FX MOD**, top middle: **SLOT**, **SOUND**, **PERF**, **SAVE**, **LOAD**. The readout tells you what happens.

- **A SOUND** is one track's sound: its voice and every voice's whole sound as the track left it, with LEVEL and
  PAN (not its steps or sends). It is saved from, and loaded onto, the **selected track**.
- **A PERF** (performance) is everything: the eight sounds, the 64 patterns with their velocities and harmonies, the
  delay, CHAOS and SHIFT, the mixer, the links and the tempo.
- **64 slots** of each. Turn SLOT with the data wheel or a Q-Link, or drag it.

**Save:** SOUND (or PERF), pick a SLOT, **SAVE** (it asks; SAVE blinks), **SAVE** again within 6 seconds.
**Load a sound:** SOUND, SLOT, **LOAD** (at once: step through the slots and LOAD each to audition).
**Load a performance:** PERF, SLOT, **LOAD**, then **LOAD** again (it replaces everything).

The files live in `/sdcard/ZYNTH2/` (`Sounds/SOUND nn.zysound`, `Performances/PERF nn.zyperf`), outside the
plugin's folder, so reinstalling keeps them. Copy and share them freely. LXRXXL ZYNTH's
sounds and performances are another plugin's and do not load here.

MPC's own project also saves and restores the whole instance.

---

## 12. Playing it from MPC

- **MPC's play** runs the patterns on MPC's grid; **▷** on the PANEL plays with MPC stopped.
- **Notes** on MIDI channel 1 play the **selected track**; channels 2-8 play tracks 2-8. A note held over another
  slides to it. Velocity is used.
- **Automation:** the knobs and faders of PANEL, VOICE and FX MOD's sections are the **selected track's**: MPC records
  the parameter (CUTOFF, VOICE CTRL 3...) and plays it back on the selected track. VOICE CTRL 1-20 mean what the voice
  says (V3 is STACK on AY, PWM on the SIDs): pick the voice first. TIMBRE and MORPH follow the voice.
- **Q-Links** (`qlinks.json`), each page one bank of the Force's eight knobs:

| Page | Q-Link page | Knobs |
|---|---|---|
| PANEL | PANEL 1 | STEP RND AMT, DRY/WET, DELAY TIME, SELECT/GATE, BACK/NOTE, CHAOS, SHIFT MIX, SOUND RND AMT |
| PANEL | PANEL 2 | DRIVE, TIMBRE, MORPH, VCF ENV, RESONANCE, CUTOFF, FILTER, WAVE |
| PANEL | PANEL 3 | ATTACK, DECAY, SUSTAIN, RELEASE, MOD RATE, MOD DEPTH, SUB LVL |
| VOICE | VOICE 1 | V1-V6, VOICE, TRACK |
| VOICE | VOICE 2 | V7-V12, PITCH AMT, PITCH DEC |
| VOICE | VOICE 3 | V13-V20 |
| VOICE | VOICE 4 | the amp ADSR, the filter ADSR |
| VOICE | VOICE 5 | ACCENT, SWEEP, SLIDE TIME, FM RATIO, FM LVL |
| FX MOD | FX MOD 1 | DELAY TIME, IN LVL, FEEDBACK, DRY/WET, DELAY MODE |
| FX MOD | FX MOD 2 | CHAOS RATE, CHAOS WILD, CHAOS DEST, SHIFT FREQ, SHIFT FEEDBACK, SHIFT MODE, PRESET SLOT |
| FX MOD | FX MOD 3 | DRIVE POS, CURVE, FILTER MODEL, KEY TRACK, NOISE LVL |
| FX MOD | FX MOD 4 | SWARM MODE, SWARM RATE, DETUNE, SWARM MIX, MOD WAVE, MOD DEST, MOD SYNC |
| MIXER | MIXER 1-5 | LEVEL 1-8; PAN 1-8; DLY SEND 1-8; CHAOS 1-8; SHIFT SEND 1-8 |
| MIXER | MIXER 6 | MASTER |
| LAB | LAB 1-2 | the sixteen frame faders (1-8, 9-16) |
| LAB | LAB 3 | TABLE, SPEED, LEN, DEPTH, LOOP, the lane, the WAVE SEQ slot, GLIDE |
| LAB | LAB 4 | GLITCH, BIT ERR, STUCK, CLOCK, SAG, SEED, WAVE SEQ LEN, ORDER |

---

## 13. Recipes

**Buzzer acid.** AY BUZZ, starter **BUZZ BASS**, STEP RANDOM with the style BASS and GROOVE velocities. Filter model
DIODE, CUTOFF low, VCF ENV up. CHAOS DEST **CUTOFF**, CHAOS a third up.

**Nine-voice wall.** TURBO AY, **TURBO PAD**: CHIPS at 3, SPREAD and CHIP DETUNE half up. On the MIXER, SHIFT for this
track up; SHIFT mode **SHIFT**, FREQ +0.5..+2 Hz, FEEDBACK three quarters: it rises forever.

**SID lead.** SID 6581, **SAW LEAD**: the chip's own LOW PASS with SID CUTOFF on MORPH, PWM up, a little DRIVE.

**Tracker chords.** NES 2A03 or AY with ARP on MAJOR or MINOR and ARP SPEED above the middle: one track plays a chord.

**Mega Drive bass.** OPN2, **GENESIS BASS**; FEEDBACK up for growl, MOD LEVEL on TIMBRE.

**Living pad.** SCC **MORPH PAD**. CHAOS DEST **TIMBRE**, WILD full, RATE low: the wave morph wanders and never repeats.

**A generated track in four presses.** SHIFT + STEP RANDOM (the setup); step 4 (16 steps), step 10 (GROOVE); STEP
RANDOM: every track gets a part over the pattern's harmony. Then on each track SOUND RANDOM at 30 %.

---

## 14. Every key combination

| Keys | Does |
|---|---|
| TRACK 1-8 | select a track |
| SHIFT + MUTE | RESET: the factory project |
| The big green key | VOICE RESET (the voice's home sound) |
| SHIFT + green key | MUTE ALL / all back |
| STEP RANDOM | a new line on the selected track |
| SHIFT + STEP RANDOM | its setup (then STEP RANDOM: every track) |
| SOUND RANDOM | a new sound on the selected track |
| SHIFT + SOUND RANDOM | a new sound on every track |
| SHIFT + step 1-16 | the step functions ([§7](#7-the-sequencer)) |
| In the STEP RANDOM setup: steps 1-8 / 9-12 / 13 / 14 / 15 / 16 | length / velocities / style / root up / mode / new progression |
| VOICE ◄ ► | the selected track's voice |
| SOUND ◄ ► | the voice's starter sounds |
| SOUND / PERF, SAVE twice | save a sound / a performance |
| SOUND, LOAD | load a sound (at once) |
| PERF, LOAD twice | load a performance |

---

## 15. Questions and troubleshooting

**Everything sounds the same when I change voice.** Each voice starts from its home sound; if you edited the chain on
another voice that edit stays with that voice. Press the green key (VOICE RESET) to bring the voice in use home, or
step its starter sounds.

**A voice is silent.** Check SUSTAIN and DECAY (SUSTAIN 0 with a short DECAY is a very short blip), the cutoff, the
track's LEVEL, MUTE and SOLO on the MIXER.

**CHAOS does nothing.** The PANEL's CHAOS is at 0 by default, and the track's CHAOS on the MIXER must be up (it is,
by default). DEST TIMBRE moves the voice's main control: on some voices that is subtle; try PITCH.

**SHIFT does nothing.** The PANEL's SHIFT (the bus's level) is at 0 by default; the track's SHIFT send on the MIXER
must be up; FREQ at the exact centre shifts nothing in SHIFT mode.

**Why is a note slightly out of tune?** Some chips can only play the pitches their period registers allow (the
VIC-20, the AY's envelope in AY BUZZ, an AY or POKEY high up, Paula with a short sample). That is the chip, kept on
purpose. Use another CLOCK, POKEY's 16 BIT, a longer Paula LENGTH, or FINE.

**Is it heavy on the CPU?** Eight tracks of the heaviest voices with UNISON, FM, SUB, NOISE, the delay and SHIFT is
the worst case: see the README's Testing section. The FM chips with four operators (OPL3, OPN2, OPM) cost the most; the PSGs, POKEY, the Game Boy and the DAC the least.

---

## 16. Lessons: step by step

Five short lessons. Each one starts from a known place and tells you exactly what to press.

### Lesson 1: a track from an empty pattern

The factory project uses patterns A1 to A6. Pattern A7 is empty.

1. On the PANEL press **SHIFT**, then step key **16** (PATTERN), then step key **7**. Press play.
2. **The bass.** Tap **TRACK 1**. Go to the **VOICE** tab and tap **VOICE ◄ ►** until it reads **AY BUZZ**. Tap
   **SOUND ►** until it reads **BUZZ BASS**.
3. Back on the **PANEL**, tap step keys **1, 4, 7, 11, 14**. You hear the bass on those steps.
4. Give the steps notes: turn **SELECT/GATE** to pick a step (it lights), then turn **BACK/NOTE** to change its note.
5. Add accents: **SHIFT**, step key **1** (ACC), then tap the steps you want louder and brighter. **SHIFT** to leave.
6. Add a slide: **SHIFT**, step key **2** (SLIDE), tap a step, **SHIFT**. That step glides into the next one.
7. **The lead.** Tap **TRACK 2**. On VOICE pick **NES 2A03** and the starter **ARP PULSE**. Tap steps **1, 5, 9, 13**.
   Each step plays a fast major arpeggio, so four steps sound like four chords.
8. **The pad.** Tap **TRACK 3**. Pick **SCC**, starter **MORPH PAD**. Tap steps **1** and **9**.
9. **Drums.** Tap **TRACK 4**, pick **BEEPER**, starter **1 BIT DRUM**, steps **1, 5, 9, 13**. Tap **TRACK 5**, pick
   **NES 2A03**, starter **NOISE HAT**, steps **3, 7, 11, 15**.
10. Go to the **MIXER**. Balance the five **LEVEL** faders and turn **DLY SEND** up a little on tracks 2 and 3.
11. Save: **FX MOD** tab, **PERF**, choose a **SLOT**, **SAVE**, **SAVE** again.

If you get lost, **SHIFT**, step key **12** (CLEAR) empties the selected track's steps.

### Lesson 2: shape a SID lead by hand

1. Pick a track, VOICE **SID 6581**, then press the big green **VOICE RESET** key so you start from its home sound.
2. Put some steps in, or hold a pad, so you can hear it.
3. **WAVE (V1):** move it through its eight positions and listen. Leave it on **PULSE**.
4. **PULSE WIDTH (V2):** the centre is a full square. Move it off-centre until it sounds thinner and more nasal.
5. **PWM (V3)** up about halfway, **PWM RATE (V4)** low. The tone now swirls by itself.
6. **DETUNE (V9)** up a little. The three oscillators spread and the sound gets wide.
7. **FILTER (V10)** to **LOW PASS**. Pull **FILTER CUTOFF (V11)** down until it is dull, and add some **FILTER RESO (V12)**.
8. Now make the filter move on every note: **ENV DECAY (V17)** about halfway, then push **ENV > b (V19)** above the
   centre. Each note now opens bright and closes. That is the classic SID "wow".
9. Push **VEL > c (V20)** above the centre: accented steps change the pulse width, so they sound different.
10. Finish on the PANEL with a little **DRIVE**, and on FX MOD set **SWARM** MODE to **UNISON** with a little MIX.
11. Keep it: **FX MOD**, **SOUND**, a **SLOT**, **SAVE**, **SAVE**.

Try the same steps on **SID 8580** and compare: cleaner, brighter, a more even filter.

### Lesson 3: FM from nothing (OPL2)

FM sounds confusing until you hear each control alone. This lesson does that.

1. Pick **OPL2** and press **VOICE RESET**. Put in a few steps.
2. Pull **MOD LEVEL (V4)** and **FEEDBACK (V5)** all the way down. You hear a plain sine: that is the carrier alone.
3. Raise **MOD LEVEL** slowly. The sine gets brighter and buzzier. **MOD LEVEL is the brightness of FM.** Leave it
   about a third up.
4. Step **MOD MULT (V2)** upwards. Each step changes the colour: x1 is warm, x2 hollow, x3 and above more bell-like
   and metallic. Then try **CAR MULT (V3)**: it changes which octave or harmonic you hear.
5. Raise **FEEDBACK** a little: more bite. A lot: harsh, then noisy.
6. Change **MOD WAVE (V6)** and **CAR WAVE (V7)** from SINE to the other three. These are what make the OPL2 sound
   like a 1990s PC game.
7. Make a pluck: on the VOICE page set the amp **SUSTAIN** to 0 and **DECAY** about halfway. Then push **ENV > a
   (V18)** above the centre with a short **ENV DECAY (V17)**: the brightness now snaps down at the start of each note.
8. Switch **CONNECT (V1)** to **ADDITIVE**: both operators are heard side by side, like an organ.

The same ideas work on **Y8950**, **OPLL** (PRESET on USER), **OPL3**, **OPN2** and **OPM**. On the four-operator
chips, start by stepping through **ALGORITHM** with MOD LEVEL a third up.

### Lesson 4: chip tricks

- **A chord from one track.** Any voice with **ARP**: set ARP to MAJOR or MINOR and ARP SPEED above the middle. Or
  set **STACK** to MAJOR, MINOR or MAJ 7 for a held chord. Use SCALE (SHIFT + step 8) to keep the roots in key.
- **The buzzer bass.** AY BUZZ with SHAPE on SAW DOWN, TONE LEVEL halfway, TONE RATIO on 1 : 2. Nudge **DETUNE** just
  off the centre so the buzz and the square beat slowly.
- **Drums from noise.** AY with MIXER on NOISE, or NES 2A03 with CHANNEL on a NOISE setting, amp SUSTAIN at 0 and a
  short DECAY: a hat. Longer DECAY and lower noise pitch: a snare. BEEPER with **DRUM** up: a kick.
- **A falling "zap".** NES 2A03 or GAME BOY: pull **SWEEP** below the centre, amp SUSTAIN at 0.
- **A moving lead.** NES 2A03 or GAME BOY: **DUTY SWEEP** up. BEEPER: **WIDTH SWEEP** up.
- **A note is out of tune.** That is the chip (VIC-20, AY BUZZ, POKEY in 8 BIT, PAULA with a short LENGTH). Keep it
  for character, or fix it: another **CLOCK**, POKEY's **16 BIT JOINED**, a longer PAULA **LENGTH**, VIC-20's **PERIOD
  STEP** higher, or **FINE (V14)**.
- **Too thin.** FX MOD, **SWARM**: BBD for chorus, UNISON for a doubled voice. Or raise **SUB LVL** on the PANEL.
- **Too harsh.** Pull the PANEL's **CUTOFF** down a little; the chips are bright and the filter is there for that.

### Lesson 5: playing it live

1. **Mutes.** MUTE with a track selected, or the MIXER's MUTE and SOLO keys for any track. **SHIFT + the big green
   key** mutes everything; again brings it all back.
2. **Pattern changes.** SHIFT, step 16, then a pattern: it switches at the end of the one playing, so it is always
   in time.
3. **CHAOS as a build.** Leave CHAOS at zero, then turn it up over a few bars: every track starts to drift. On FX MOD
   set DEST to CUTOFF for movement that stays in tune, or PITCH for a detuned mess.
4. **SHIFT as a riser.** Turn each track's SHIFT send up on the MIXER first. Then on FX MOD set FEEDBACK high and FREQ
   just right of the centre, and bring the PANEL's SHIFT knob up: an endless rising swirl.
5. **Freeze the delay.** FX MOD, **HOLD**: the delay loops what it has. Mute the tracks and play over the frozen loop;
   **ADD** lets new sound into it.
6. **Small surprises.** Keep SOUND RANDOM's knob low (about a quarter) and tap SOUND RANDOM on one track: the sound
   changes a little, not completely. STEP RANDOM on one track gives a new line that still fits the others.
7. **Hands on.** Map the Q-Links you use most ([§12](#12-playing-it-from-mpc)); TIMBRE and MORPH are the two that do
   the most on every voice.


---

## 17. The LAB page: tables, wave sequence, bend

The LAB page (0.2.0) adds a different way of making a sound. A synth voice is an oscillator shaped by envelopes. The
music of the chip years was made another way: a small **table** told the chip what to do fifty times a second (jump
an octave, drop the volume a step, switch the wave), and that is where its arpeggio chords, its drums made from one
square wave and its "wah" basses came from. LAB brings that, plus two relatives: a sequence of whole sounds, and the
faults of a broken or modified machine.

The page shows the **selected track**. Each track has its own table, slots and bend. Everything on it starts
switched off, and a project or preset from 0.1.x loads with it off: it sounds exactly as it did.

### 17.1 TABLE

A table is up to **sixteen frames**. When a note starts, the table starts at frame 1 and steps along at its SPEED.
Every frame can change five things, one **lane** each:

| Lane | What a frame sets | The fader |
|---|---|---|
| **PITCH** | the note moved by whole semitones | centre: no change; up to +24, down to -24 |
| **LEVEL** | the volume, in the chips' sixteen steps | top: full (15); bottom: silent (0) |
| **TIMBRE** | the voice's TIMBRE control (the PANEL's TIMBRE knob), pushed up or down | centre: no change |
| **MORPH** | the voice's MORPH control (the PANEL's MORPH knob), pushed up or down | centre: no change |
| **WAVE** | the voice's first control (V1: its wave, mixer or algorithm), moved a number of options up or down from the sound's own, round the list | centre: as the sound has it |

The controls, left to right:

- **TABLE < >** and the name window: OFF, the 32 factory tables, USER 1-8. Drag the window, turn the data wheel on
  it, or tap the arrows (they go round).
- **SPEED**: 25, 50, 60, 100 or 200 frames a second (50 is the European machines' frame rate, 60 the American and
  Japanese ones'), or one frame per **1/16**, **1/32** or **1/64** note of MPC's tempo.
- **LEN**: how many frames play, 1-16. The green bar under the faders shows it.
- **DEPTH**: how much of the table is applied. At full it is exact. Lower, the level, timbre, morph and wave lanes
  do less, and the pitch lane's intervals shrink (to whole semitones).
- **The lane tiles** (PITCH, LEVEL, TIMBRE, MORPH, WAVE): which lane the sixteen faders show and edit. All five lanes
  always play.
- **ONCE / LOOP / PING**: at the last frame, hold it (ONCE), start again (LOOP), or go back and forth (PING).
- **The sixteen faders**: the selected lane, frame by frame. The readout says what a frame does
  (`T1   MAJ ARP   PITCH 3   +7 SEMI`).

Picking a factory table copies it to the track: you can then redraw it, and the track keeps your version in the
project and in its sound presets. Picking a **USER** table works on the USER table itself: what you draw there is
kept in the project (and in performance presets) and is found by any other track that picks the same USER table.
A held slide (a legato note) does not restart the table.

**The factory tables:**

| Tables | What they do |
|---|---|
| OCT ARP, OCT 3, MAJ ARP, MIN ARP, MAJ7 ARP, MIN7 ARP, SUS4 ARP, DIM ARP, FIFTHS, OCT DOWN | the chip-tune chord: one voice running through a chord's notes 50 times a second |
| TRILL, TRILL 2 | a semitone or whole-tone trill |
| ARP 16TH, ARP 32ND | arpeggios in time with MPC's tempo |
| SLIDE UP, SLIDE DN | a slide into the note, from an octave below or above |
| KICK DROP, LASER, COIN, POWER UP, JUMP, CLICK | drums and game sounds from any voice: a fast fall, a zap, two tones, a rising fanfare, a jump, a click at the start |
| TREMOLO, GATE, STUTTER, ECHO, DECAY, SWELL | the level lane: tremolo, tempo gates, echoes made of volume steps, a 16-step decay, a swell |
| T SWEEP, T BLIP, M SWEEP | the TIMBRE and MORPH controls swept or blipped (a pulse-width sweep on the SIDs, an FM "wah") |
| WAVE CYC | the voice's wave stepping through four options |

### 17.2 WAVE SEQ

Eight **slots**. A slot holds the voice's twelve own controls (V1-V12, the VOICE page's left faders, both rows).
With WAVE SEQ **ON**, every new note plays the next slot's settings in place of the faders, so a pattern of plain
notes becomes a sequence of different sounds.

- **Slot tiles 1-8**: tap one to select it. Its settings jump onto the VOICE page's faders, so you can see and
  edit them.
- **STORE**: writes the VOICE page's faders into the selected slot.
- **ON / OFF**. While it is ON, moving a V1-V12 fader edits the selected slot directly.
- **LEN** 1-8: how many slots take part.
- **FWD / PING / RND**: in order, back and forth, or any slot but the one just played.
- **GLIDE**: at zero each note jumps to its slot. Turned up, the controls slide there (controls that pick options
  always jump).

When a track gets a new voice, a starter sound or a VOICE RESET, all eight slots are set to that sound, since the
twelve controls mean something else on another chip. The slots are saved with the project and with sound presets.

### 17.3 BEND

Circuit bending: what reaches the chip is not what was sent. Five amounts, all at zero until you turn them:

| Knob | The fault |
|---|---|
| **GLITCH** | now and then a register takes a wrong value for a moment: a control jumps, or the pitch leaps a fifth or an octave. More often as you turn it up. |
| **BIT ERR** | a bit flips in some registers: a control lands on the wrong value, the pitch's notes come out scrambled. Higher bits (bigger errors) as you turn it up. |
| **STUCK** | some registers don't take a new note's values: a control stays where the last note left it, a note keeps the last note's pitch, a table does not advance. |
| **CLOCK** | the chip's clock starved: the pitch drifts and the output comes in coarse steps (aliasing, a lower sample rate). |
| **SAG** | the power supply gives way: each note dips in pitch and level and recovers, with a 50 Hz hum on the level. |

**SEED: FREE / LOCK.** FREE: the faults fall differently on every note. LOCK: the same faults on every note, so a
pattern repeats with its damage in the same places.

### 17.4 Saving, Q-Links, the randomizer

- The LAB page is saved in MPC's project, in **performance** presets (all of it, the USER tables too) and in **sound**
  presets (the track's table as drawn, its slots and its bend).
- **VOICE RESET** switches the track's LAB page off (table OFF, WAVE SEQ off, BEND at zero).
- **Q-Links:** LAB 1 and 2 are the sixteen frame faders; LAB 3 the table's controls, the slot and GLIDE; LAB 4 the
  bend, SEED, the sequence's LEN and ORDER. The data wheel works on whatever you touched last.
- **SOUND RANDOM** takes the LAB page along: see [section 9](#9-sound-random).

### Lesson 6: one voice, three chip tricks

1. **A chord from one note.** Pick a track with a held sound (SID 6581, home sound). LAB, **TABLE >** until
   `MAJ ARP`. Play a note: a major chord, the way a C64 tune plays it. Try **SPEED** `1/16` for a slow arpeggio in
   time, then back to `50 FPS`.
2. **Draw your own.** **TABLE** to `USER 1`. With the **PITCH** lane lit, set LEN to 4 and put faders 1-4 at
   0, +12, +7, +12 (watch the readout). Tap **LEVEL** and pull faders 2-4 down a little each: the chord fades as it
   runs. Tap **ONCE**: it runs once and holds.
3. **A drum from the same voice.** **TABLE** to `KICK DROP`, play low notes: a kick. `CLICK` on a bass gives it a
   harder front.
4. **A sequence of sounds.** TABLE to OFF. On VOICE set a sound you like, LAB, slot **1**, **STORE**. Change the
   sound on VOICE (another wave, the pulse width), LAB, slot **2**, **STORE**. Do two more. **ON**, LEN 4: your
   pattern now plays four sounds in turn. **RND** shuffles them, **GLIDE** melts one into the next.
5. **Break it.** **SAG** to half: every note dips like a toy with flat batteries. **GLITCH** to a third with SEED
   on **LOCK**: the same hiccups every bar. **CLOCK** up: grit and drift. Zero them all to go back.

## MIDI control

MIDI CC 20-35 move the first panel's Q-Links, and NRPN reaches every parameter by its fixed number, on any channel, with no MIDI Learn. The full table of numbers is in the README.
