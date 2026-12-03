# ZYNTH2: every voice, fader by fader

This is the deep reference for the VOICE page. For each of the 23 chips it says what every fader does, which two
faders the PANEL's TIMBRE and MORPH knobs move, and what the eight starter sounds are. The rest of the synth is in the
[user guide](USER_GUIDE.md); the chips' history is in [CHIPS.md](CHIPS.md).

## How to read it

- **V1 to V6** are the top row's left six faders. **V7 to V12** are the bottom row's left six.
- **V13 to V20** (the bottom row's right eight) are the same on every voice and are explained once, just below.
- A fader marked *(steps)* clicks between named options; the readout at the bottom of the screen shows the option.
- Every voice is one note at a time per track. A chip with several channels uses them all on that note.

## V13 to V20: the same on every voice

| Fader | Name | What it does |
|---|---|---|
| V13 | OCTAVE | moves the voice down or up, 2 octaves either way |
| V14 | FINE | fine tuning, one semitone either way; the centre is in tune |
| V15 | VIBRATO | pitch wobble that comes in after the start of the note |
| V16 | ENV ATTACK | the modulation envelope's rise time |
| V17 | ENV DECAY | the modulation envelope's fall time |
| V18 | ENV > a | sends that envelope to one of the voice's faders. Centre is off; above pushes it up, below pulls it down |
| V19 | ENV > b | the same, to a second fader |
| V20 | VEL > c | sends each step's velocity to one fader, so harder notes sound different. Centre is off |

Which faders a, b and c are is listed under each voice.

---

## AY

Three square channels and noise. Start here for classic chip leads, arps and hats.

| Fader | Name | What it does |
|---|---|---|
| V1 | MIXER *(steps)* | what the channels play: TONE only, TONE+NOISE together, or NOISE only. |
| V2 | NOISE | the noise's pitch. Up is brighter, hissier noise. |
| V3 | STACK *(steps)* | how the chip's channels are spread on the one note: UNISON, OCTAVES, FIFTHS, MAJOR, MINOR, SUS 4, MAJ 7 or CLUSTER. A chord setting turns one step into a chord. |
| V4 | SPREAD | detunes the channels against each other. A little thickens the sound; a lot makes it beat and wobble. |
| V5 | ARP *(steps)* | the chip-tune arpeggio: the channels jump through a chord very fast so it sounds like one. UP, DOWN, UP DOWN and RANDOM use the STACK's chord (a major chord if STACK is UNISON); OCT UP, MAJOR and MINOR are fixed. |
| V6 | ARP SPEED | how fast the ARP steps, from 4 to 50 notes a second. Near the top it blurs into a single buzzing chord. |
| V7 | CLOCK *(steps)* | the crystal of the machine the chip sat in. It decides which exact pitches the chip can reach, so the tuning of high notes changes with it. |
| V8 | DAC *(steps)* | the volume curve: AY-3-8910 (16 coarse steps) or YM2149 (the Atari ST's smoother one). |
| V9 | CH 2 LEVEL | the second channel's volume. |
| V10 | CH 3 LEVEL | the third channel's volume. |
| V11 | TREMOLO | wobbles the volume in the chip's 16 volume steps. Up is deeper. |
| V12 | TREM RATE | the TREMOLO's speed, about 1 to 16 times a second. |

- **TIMBRE knob:** NOISE. **MORPH knob:** SPREAD.
- **ENV > a:** NOISE. **ENV > b:** SPREAD. **VEL > c:** NOISE.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** CH 2 LEVEL.
- **Home sound:** STACK UNISON, SPREAD 10, CH 2 LEVEL 80, CH 3 LEVEL 60.
- **Starter sounds:** AY, ZX ARP, CPC LEAD, ST CHIP, NOISE HAT, POWER FIFTH, MINOR ARP, WIDE PAD.

## AY BUZZ

The AY's envelope run fast as an oscillator. The buzzer bass.

| Fader | Name | What it does |
|---|---|---|
| V1 | SHAPE *(steps)* | the envelope's shape, which is the buzz's waveform: SAW DOWN, SAW UP, TRIANGLE, TRI INVERT (these repeat, so they make a tone) or DECAY and ATTACK (one-shot fades, for plucks and swells). |
| V2 | TONE LEVEL | the volume of the ordinary square tone that plays beside the buzz. |
| V3 | TONE RATIO *(steps)* | where that square sits against the buzz: the same pitch (1 : 1), one or two octaves down (1 : 2, 1 : 4), an octave up (2 : 1), a fifth up (3 : 2) or a major third up (5 : 4). |
| V4 | NOISE LEVEL | the volume of the noise channel. |
| V5 | NOISE RATE | the noise's pitch. |
| V6 | DETUNE | tunes the buzz against the note, up to one semitone either way. The centre is in tune. Slightly off makes the buzz and the square beat. |
| V7 | CLOCK *(steps)* | the crystal of the machine the chip sat in. It decides which exact pitches the chip can reach, so the tuning of high notes changes with it. |
| V8 | DAC *(steps)* | the volume curve: AY-3-8910 (16 coarse steps) or YM2149 (the Atari ST's smoother one). |
| V9 | TONE FOLLOW | moves the square tone up or down in semitones, up to an octave. The centre is no shift. |
| V10 | BUZZ DEPTH | a slow wobble on the buzz's pitch. Up is deeper. |
| V11 | BUZZ RATE | the speed of that wobble. With SHAPE on DECAY or ATTACK it is the speed of the fade instead. |
| V12 | SYNC SHIFT | drops the buzz 0, 1, 2 or 3 octaves below the note, for sub-bass under the square. |

- **TIMBRE knob:** SHAPE. **MORPH knob:** DETUNE.
- **ENV > a:** DETUNE. **ENV > b:** BUZZ DEPTH. **VEL > c:** TONE LEVEL.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** TONE LEVEL.
- **Home sound:** the defaults.
- **Starter sounds:** AY BUZZ, BUZZ BASS, TRI BUZZ, ST BASS, SQUEAL LEAD, NOISE BUZZ, FIFTH BUZZ, DRONE BUZZ.

## TURBO AY

Up to three AYs, nine voices on one note. Pads and walls of squares.

| Fader | Name | What it does |
|---|---|---|
| V1 | CHIPS *(steps)* | how many AY chips play: 1 (3 voices), 2 (6) or 3 (9). |
| V2 | SPREAD | detunes the channels against each other. A little thickens the sound; a lot makes it beat and wobble. |
| V3 | STACK *(steps)* | how the chip's channels are spread on the one note: UNISON, OCTAVES, FIFTHS, MAJOR, MINOR, SUS 4, MAJ 7 or CLUSTER. A chord setting turns one step into a chord. |
| V4 | MIXER *(steps)* | what the channels play: TONE only, TONE+NOISE together, or NOISE only. |
| V5 | NOISE | the noise's pitch. |
| V6 | CHIP DETUNE | detunes the chips against each other. This is what makes the wide, chorused wall. |
| V7 | ARP *(steps)* | the chip-tune arpeggio: the channels jump through a chord very fast so it sounds like one. UP, DOWN, UP DOWN and RANDOM use the STACK's chord (a major chord if STACK is UNISON); OCT UP, MAJOR and MINOR are fixed. |
| V8 | ARP SPEED | how fast the ARP steps, from 4 to 50 notes a second. Near the top it blurs into a single buzzing chord. |
| V9 | CLOCK *(steps)* | the crystal of the machine the chip sat in. It decides which exact pitches the chip can reach, so the tuning of high notes changes with it. |
| V10 | DAC *(steps)* | the volume curve: AY-3-8910 (16 coarse steps) or YM2149 (the Atari ST's smoother one). |
| V11 | TREMOLO | wobbles the volume in the chip's 16 volume steps. Up is deeper. |
| V12 | TREM RATE | the TREMOLO's speed, about 1 to 16 times a second. |

- **TIMBRE knob:** SPREAD. **MORPH knob:** CHIP DETUNE.
- **ENV > a:** SPREAD. **ENV > b:** CHIP DETUNE. **VEL > c:** SPREAD.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** TREMOLO.
- **Home sound:** CHIPS 3 CHIPS  9 VOICES, SPREAD 35, CHIP DETUNE 50.
- **Starter sounds:** TURBO AY, TURBO PAD, SUPER CHORD, DOUBLE LEAD, OCTAVE WALL, ARP CHOIR, NOISE WASH, SINGLE CHIP.

## SN76489

Three squares and noise, a touch rougher than the AY, with the periodic-noise bass.

| Fader | Name | What it does |
|---|---|---|
| V1 | NOISE MODE *(steps)* | PERIODIC (a buzzy, pitched rasp) or WHITE (hiss). |
| V2 | NOISE RATE *(steps)* | the noise's speed: HIGH, MID, LOW, or TONE 3 TIED (it follows channel 3's pitch). |
| V3 | NOISE LEVEL | the noise's volume. |
| V4 | SPREAD | detunes the channels against each other. A little thickens the sound; a lot makes it beat and wobble. |
| V5 | STACK *(steps)* | how the chip's channels are spread on the one note: UNISON, OCTAVES, FIFTHS, MAJOR, MINOR, SUS 4, MAJ 7 or CLUSTER. A chord setting turns one step into a chord. |
| V6 | ARP *(steps)* | the chip-tune arpeggio: the channels jump through a chord very fast so it sounds like one. UP, DOWN, UP DOWN and RANDOM use the STACK's chord (a major chord if STACK is UNISON); OCT UP, MAJOR and MINOR are fixed. |
| V7 | ARP SPEED | how fast the ARP steps, from 4 to 50 notes a second. Near the top it blurs into a single buzzing chord. |
| V8 | CLOCK *(steps)* | the crystal of the machine the chip sat in. It decides which exact pitches the chip can reach, so the tuning of high notes changes with it. |
| V9 | BASS BUZZ | turn it up and channel 3 goes silent and drives the periodic noise at the note's pitch: the deep buzzing bass of Master System and BBC music. The fader is its volume. |
| V10 | TREMOLO | wobbles the volume in the chip's 16 volume steps. Up is deeper. |
| V11 | TREM RATE | the TREMOLO's speed, about 1 to 16 times a second. |
| V12 | CH 3 LEVEL | the third channel's volume (not used while BASS BUZZ is up). |

- **TIMBRE knob:** NOISE LEVEL. **MORPH knob:** SPREAD.
- **ENV > a:** NOISE LEVEL. **ENV > b:** SPREAD. **VEL > c:** NOISE LEVEL.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** SPREAD.
- **Home sound:** BASS BUZZ 75, SPREAD 12, NOISE LEVEL 0.
- **Starter sounds:** SN76489, PERIODIC BASS, TI LEAD, SMS ARP, WHITE HIT, BBC BUZZ, FIFTH CHORD, BELL PAD.

## SAA1099

Squares with a built-in envelope generator that can buzz.

| Fader | Name | What it does |
|---|---|---|
| V1 | MIXER *(steps)* | what the channels play: TONE only, TONE+NOISE together, or NOISE only. |
| V2 | NOISE | how much noise is in the mix. |
| V3 | STACK *(steps)* | how the chip's channels are spread on the one note: UNISON, OCTAVES, FIFTHS, MAJOR, MINOR, SUS 4, MAJ 7 or CLUSTER. A chord setting turns one step into a chord. |
| V4 | SPREAD | detunes the channels against each other. A little thickens the sound; a lot makes it beat and wobble. |
| V5 | ENVELOPE *(steps)* | the chip's envelope generator, applied to all channels: OFF, SAW DOWN, SAW UP, TRIANGLE, DECAY, ATTACK, REPEAT DECAY, ZIGZAG. The repeating shapes add a second, buzzing tone. |
| V6 | ENV RATE | the envelope's speed, from a slow pulse to audio rate (where it becomes a tone of its own). |
| V7 | NOISE RATE *(steps)* | the noise's speed: 31 kHz, 15 kHz, 7.6 kHz, or TONE TIED (it follows channel 1). |
| V8 | OCTAVE SPREAD | in three steps: nothing, channel 2 up an octave, then channel 3 down an octave as well. |
| V9 | ARP *(steps)* | the chip-tune arpeggio: the channels jump through a chord very fast so it sounds like one. UP, DOWN, UP DOWN and RANDOM use the STACK's chord (a major chord if STACK is UNISON); OCT UP, MAJOR and MINOR are fixed. |
| V10 | ARP SPEED | how fast the ARP steps, from 4 to 50 notes a second. Near the top it blurs into a single buzzing chord. |
| V11 | CH 2 LEVEL | the second channel's volume. |
| V12 | TREMOLO | wobbles the volume in 16 steps at a fixed speed. Up is deeper. |

- **TIMBRE knob:** NOISE. **MORPH knob:** ENVELOPE.
- **ENV > a:** NOISE. **ENV > b:** ENVELOPE. **VEL > c:** NOISE.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** SPREAD.
- **Home sound:** MIXER TONE+NOISE, NOISE 30, NOISE RATE TONE TIED, SPREAD 10, OCTAVE SPREAD 50.
- **Starter sounds:** SAA1099, SAM LEAD, ENV SAW, ENV TRI BASS, WIDE CHORD, NOISE SNARE, ZIGZAG, STEREO PAD.

## POKEY

The Atari chip. One fader (MODE) goes from a clean square to grit to noise.

| Fader | Name | What it does |
|---|---|---|
| V1 | MODE *(steps)* | the chip's distortion: PURE TONE (a square), POLY4 (a rough buzz), POLY5 (a thinner, reedy tone), POLY5 + 4 (the famous gritty bass), POLY9 (metallic noise), POLY17 (white noise), POLY5 + 17 (crackle), POLY5 + 5 (a hollow tone). |
| V2 | HI PASS | any amount above zero switches on the chip's high-pass trick: channel 1 is chopped by a second divider, giving thin, ringing, sync-like tones. |
| V3 | STACK *(steps)* | how the chip's channels are spread on the one note: UNISON, OCTAVES, FIFTHS, MAJOR, MINOR, SUS 4, MAJ 7 or CLUSTER. A chord setting turns one step into a chord. |
| V4 | SPREAD | detunes the channels against each other. A little thickens the sound; a lot makes it beat and wobble. |
| V5 | RESOLUTION *(steps)* | 8 BIT (coarse, wrong-in-a-good-way tuning, four channels) or 16 BIT JOINED (two dividers joined: exact tuning, two channels). |
| V6 | CLOCK *(steps)* | the divider's clock: 64 KHZ (the normal one), 15 KHZ (lower range, coarser) or 1.79 MHZ (fine tuning high up). |
| V7 | POLY RATE | speeds up or slows down the noise patterns behind the distortions, which changes their colour. |
| V8 | HP DETUNE | how far the HI PASS partner is tuned from the note. Small gives slow phasing, large gives a ring. |
| V9 | ARP *(steps)* | the chip-tune arpeggio: the channels jump through a chord very fast so it sounds like one. UP, DOWN, UP DOWN and RANDOM use the STACK's chord (a major chord if STACK is UNISON); OCT UP, MAJOR and MINOR are fixed. |
| V10 | ARP SPEED | how fast the ARP steps, from 4 to 50 notes a second. Near the top it blurs into a single buzzing chord. |
| V11 | TREMOLO | wobbles the volume in the chip's 16 volume steps. Up is deeper. |
| V12 | CH 2 LEVEL | the volume of the channels after the first. |

- **TIMBRE knob:** MODE. **MORPH knob:** HI PASS.
- **ENV > a:** HI PASS. **ENV > b:** CLOCK. **VEL > c:** MODE.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** HP DETUNE.
- **Home sound:** HI PASS 70, HP DETUNE 35, RESOLUTION 16 BIT JOINED, SPREAD 5.
- **Starter sounds:** POKEY, BUZZ BASS, POLY5 LEAD, DISTORTED, POLY17 HIT, SIREN, HI PASS PAIR, ATARI ARP.

## VIC-20

Three thin squares that are never quite in tune.

| Fader | Name | What it does |
|---|---|---|
| V1 | VOICE *(steps)* | which of the VIC's voices leads: BASS, ALTO, SOPRANO (each an octave higher) or NOISE. |
| V2 | STACK *(steps)* | how the chip's channels are spread on the one note: UNISON, OCTAVES, FIFTHS, MAJOR, MINOR, SUS 4, MAJ 7 or CLUSTER. A chord setting turns one step into a chord. |
| V3 | SPREAD | detunes the channels against each other. A little thickens the sound; a lot makes it beat and wobble. |
| V4 | NOISE | mixes the noise voice into the tone. |
| V5 | PERIOD STEP | the pitch resolution. The centre is the real chip's 128 steps (slightly out of tune); down is coarser and more wrong, up is finer and more in tune. |
| V6 | CLOCK *(steps)* | PAL or NTSC machine: the two tune slightly differently. |
| V7 | VOLUME STEPS | forces the amp envelope into the chip's 16 volume steps, so fades become audible little stairs. |
| V8 | ARP *(steps)* | the chip-tune arpeggio: the channels jump through a chord very fast so it sounds like one. UP, DOWN, UP DOWN and RANDOM use the STACK's chord (a major chord if STACK is UNISON); OCT UP, MAJOR and MINOR are fixed. |
| V9 | ARP SPEED | how fast the ARP steps, from 4 to 50 notes a second. Near the top it blurs into a single buzzing chord. |
| V10 | TREMOLO | wobbles the volume in the chip's 16 volume steps. Up is deeper. |
| V11 | TREM RATE | the TREMOLO's speed, about 1 to 16 times a second. |
| V12 | BASS MIX | adds the bass voice an octave below. |

- **TIMBRE knob:** NOISE. **MORPH knob:** PERIOD STEP.
- **ENV > a:** NOISE. **ENV > b:** PERIOD STEP. **VEL > c:** NOISE.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** NOISE.
- **Home sound:** VOICE ALTO, SPREAD 0, BASS MIX 80, NOISE 0.
- **Starter sounds:** VIC-20, BASS VOICE, SOPRANO LEAD, PERIOD STEP, NOISE CRASH, ARP CHORD, VOLUME STAIRS, BASS PAD.

## SID 6581

The first Commodore 64 chip: three oscillators, ring, sync and its own dirty filter.

| Fader | Name | What it does |
|---|---|---|
| V1 | WAVE *(steps)* | the oscillators' waveform: TRIANGLE, SAW, PULSE, the SID's combined waveforms (SAW+TRI, PULSE+TRI, PULSE+SAW, PULSE+SAW+TRI: thin, odd and very SID) or NOISE. |
| V2 | PULSE WIDTH | the pulse's width. The centre is a square; towards either end it gets thinner and more nasal. |
| V3 | PWM | moves the pulse width back and forth by itself. This is the thick, swirling SID lead. |
| V4 | PWM RATE | how fast the PWM moves. |
| V5 | RING | ring modulation of oscillator 1 by oscillator 3. Up to halfway blends in a ring-modulated triangle (bells, metal); above halfway it is full ring modulation on any waveform. |
| V6 | SYNC | hard sync. Turn it up and oscillator 1 is forced to restart with the note while its own pitch rises, giving the tearing sync sweep. |
| V7 | OSC 2 INTERVAL *(steps)* | oscillator 2's pitch against the note, from 12 semitones down to 12 up. The centre is unison. |
| V8 | OSC 3 INTERVAL *(steps)* | oscillator 3's pitch against the note, the same range. |
| V9 | DETUNE | detunes the oscillators against each other for a thicker sound. |
| V10 | FILTER *(steps)* | the SID's own filter, before the plugin's: OFF, LOW PASS, BAND PASS, HIGH PASS or NOTCH. |
| V11 | FILTER CUTOFF | the SID filter's cutoff. |
| V12 | FILTER RESO | the SID filter's resonance. |

- **TIMBRE knob:** PULSE WIDTH. **MORPH knob:** FILTER CUTOFF.
- **ENV > a:** PULSE WIDTH. **ENV > b:** FILTER CUTOFF. **VEL > c:** PULSE WIDTH.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** PULSE WIDTH.
- **Home sound:** WAVE PULSE, PULSE WIDTH 50, PWM 55, PWM RATE 35, DETUNE 25, FILTER LOW PASS, FILTER CUTOFF 50, FILTER RESO 50.
- **Starter sounds:** SID 6581, SAW LEAD, PULSE BASS, SYNC LEAD, RING BELL, COMBINED, NOISE DRUM, PWM PAD.

## SID 8580

The later, cleaner SID. The same controls as the 6581.

| Fader | Name | What it does |
|---|---|---|
| V1 | WAVE *(steps)* | the oscillators' waveform: TRIANGLE, SAW, PULSE, the SID's combined waveforms (SAW+TRI, PULSE+TRI, PULSE+SAW, PULSE+SAW+TRI: thin, odd and very SID) or NOISE. |
| V2 | PULSE WIDTH | the pulse's width. The centre is a square; towards either end it gets thinner and more nasal. |
| V3 | PWM | moves the pulse width back and forth by itself. This is the thick, swirling SID lead. |
| V4 | PWM RATE | how fast the PWM moves. |
| V5 | RING | ring modulation of oscillator 1 by oscillator 3. Up to halfway blends in a ring-modulated triangle (bells, metal); above halfway it is full ring modulation on any waveform. |
| V6 | SYNC | hard sync. Turn it up and oscillator 1 is forced to restart with the note while its own pitch rises, giving the tearing sync sweep. |
| V7 | OSC 2 INTERVAL *(steps)* | oscillator 2's pitch against the note, from 12 semitones down to 12 up. The centre is unison. |
| V8 | OSC 3 INTERVAL *(steps)* | oscillator 3's pitch against the note, the same range. |
| V9 | DETUNE | detunes the oscillators against each other for a thicker sound. |
| V10 | FILTER *(steps)* | the SID's own filter, before the plugin's: OFF, LOW PASS, BAND PASS, HIGH PASS or NOTCH. |
| V11 | FILTER CUTOFF | the SID filter's cutoff. |
| V12 | FILTER RESO | the SID filter's resonance. |

- **TIMBRE knob:** PULSE WIDTH. **MORPH knob:** FILTER CUTOFF.
- **ENV > a:** PULSE WIDTH. **ENV > b:** FILTER CUTOFF. **VEL > c:** PULSE WIDTH.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** PULSE WIDTH.
- **Home sound:** WAVE PULSE+SAW, PULSE WIDTH 35, PWM 0, DETUNE 30, OSC 2 INTERVAL +12 semitones, OSC 3 INTERVAL +0 semitones, FILTER HIGH PASS, FILTER CUTOFF 35, FILTER RESO 30.
- **Starter sounds:** SID 8580, CLEAN SAW, PULSE LEAD, TRI PAD, HIGH PASS, NOTCH SWEEP, SYNC BASS, COMBI PAD.

## SCC

Five channels of tiny drawn waveforms. Smooth, organ-like, good for pads and bells.

| Fader | Name | What it does |
|---|---|---|
| V1 | WAVE A *(steps)* | the first waveform, one of 16: SINE, TRIANGLE, SAW, SQUARE, PULSE 25, PULSE 12, ORGAN, STRINGS, BRASS, PIANO, BASS, VOICE, BELL, BUZZ, NOISE, METAL. |
| V2 | WAVE B *(steps)* | the second waveform, from the same 16. |
| V3 | MORPH | blends from WAVE A (down) to WAVE B (up). |
| V4 | STACK *(steps)* | how the chip's channels are spread on the one note: UNISON, OCTAVES, FIFTHS, MAJOR, MINOR, SUS 4, MAJ 7 or CLUSTER. A chord setting turns one step into a chord. |
| V5 | SPREAD | detunes the channels against each other. A little thickens the sound; a lot makes it beat and wobble. |
| V6 | BITS | the sample resolution. Fully up is the chip's own; lower gets rougher and noisier. |
| V7 | SMOOTH | rounds the wave's corners, like a gentle low-pass drawn into the wave itself. |
| V8 | FOLD | pushes the wave past its limits and folds it back, adding bright harmonics. |
| V9 | WAVE SKEW | squeezes the wave towards one side, like pulse width but for any waveform. |
| V10 | ARP *(steps)* | the chip-tune arpeggio: the channels jump through a chord very fast so it sounds like one. UP, DOWN, UP DOWN and RANDOM use the STACK's chord (a major chord if STACK is UNISON); OCT UP, MAJOR and MINOR are fixed. |
| V11 | ARP SPEED | how fast the ARP steps, from 4 to 50 notes a second. Near the top it blurs into a single buzzing chord. |
| V12 | CH LEVELS | the volume of channels 2 to 5 against channel 1. |

- **TIMBRE knob:** MORPH. **MORPH knob:** SMOOTH.
- **ENV > a:** MORPH. **ENV > b:** SMOOTH. **VEL > c:** MORPH.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** MORPH.
- **Home sound:** WAVE A ORGAN, WAVE B BELL, MORPH 35, SPREAD 12, SMOOTH 10.
- **Starter sounds:** SCC, KONAMI LEAD, ORGAN, MORPH PAD, BASS WAVE, CRUSHED, FOLD SAW, BELL ARP.

## OPLL

Simple two-operator FM with fifteen ready-made instruments.

| Fader | Name | What it does |
|---|---|---|
| V1 | PRESET *(steps)* | USER uses the patch made by faders V2 to V12. The other fifteen are the chip's own built-in instruments, and with one of those selected the faders V2 to V12 do nothing. |
| V2 | MOD MULT *(steps)* | the modulator's frequency as a multiple of the note. Low multiples give warm tones, high ones bright and bell-like. |
| V3 | CAR MULT *(steps)* | the carrier's frequency as a multiple of the note. It sets which octave or harmonic you hear. |
| V4 | MOD LEVEL | how hard the modulator bends the carrier. This is the brightness of an FM sound: down is a pure sine, up is harsh and buzzy. |
| V5 | FEEDBACK | feeds the first operator back into itself. A little adds bite; a lot turns it towards a saw, then noise. |
| V6 | ATTACK | the chip's own envelope: how long the note takes to reach full level. Up is slower. |
| V7 | DECAY | the chip's own envelope: how long it takes to fall to SUSTAIN. Up is longer. |
| V8 | SUSTAIN | the level the chip's own envelope holds while the note is on. At the bottom the note dies away by itself. |
| V9 | MOD WAVE *(steps)* | the modulator's waveform: SINE or HALF SINE (brighter). |
| V10 | CAR WAVE *(steps)* | the carrier's waveform: SINE or HALF SINE (brighter, more hollow). |
| V11 | LFO *(steps)* | the chip's built-in wobble: OFF, TREMOLO (volume), VIBRATO (pitch) or BOTH. |
| V12 | KEY SCALE | makes the modulator quieter on higher notes, so the top of the keyboard is less harsh. |

- **TIMBRE knob:** MOD LEVEL. **MORPH knob:** FEEDBACK.
- **ENV > a:** MOD LEVEL. **ENV > b:** FEEDBACK. **VEL > c:** MOD LEVEL.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** MOD LEVEL.
- **Home sound:** PRESET USER, MOD MULT x2, CAR MULT x1, MOD LEVEL 50, FEEDBACK 35, CAR WAVE HALF SINE.
- **Starter sounds:** OPLL, PIANO, VIOLIN, TRUMPET, SYN BASS, VIBRAPHONE, USER FM, ORGAN.

## VRC7

The OPLL's rare sibling with brighter instruments. The same controls.

| Fader | Name | What it does |
|---|---|---|
| V1 | PRESET *(steps)* | USER uses the patch made by faders V2 to V12. The other fifteen are the chip's own built-in instruments, and with one of those selected the faders V2 to V12 do nothing. |
| V2 | MOD MULT *(steps)* | the modulator's frequency as a multiple of the note. Low multiples give warm tones, high ones bright and bell-like. |
| V3 | CAR MULT *(steps)* | the carrier's frequency as a multiple of the note. It sets which octave or harmonic you hear. |
| V4 | MOD LEVEL | how hard the modulator bends the carrier. This is the brightness of an FM sound: down is a pure sine, up is harsh and buzzy. |
| V5 | FEEDBACK | feeds the first operator back into itself. A little adds bite; a lot turns it towards a saw, then noise. |
| V6 | ATTACK | the chip's own envelope: how long the note takes to reach full level. Up is slower. |
| V7 | DECAY | the chip's own envelope: how long it takes to fall to SUSTAIN. Up is longer. |
| V8 | SUSTAIN | the level the chip's own envelope holds while the note is on. At the bottom the note dies away by itself. |
| V9 | MOD WAVE *(steps)* | the modulator's waveform: SINE or HALF SINE (brighter). |
| V10 | CAR WAVE *(steps)* | the carrier's waveform: SINE or HALF SINE (brighter, more hollow). |
| V11 | LFO *(steps)* | the chip's built-in wobble: OFF, TREMOLO (volume), VIBRATO (pitch) or BOTH. |
| V12 | KEY SCALE | makes the modulator quieter on higher notes, so the top of the keyboard is less harsh. |

- **TIMBRE knob:** MOD LEVEL. **MORPH knob:** FEEDBACK.
- **ENV > a:** MOD LEVEL. **ENV > b:** FEEDBACK. **VEL > c:** MOD LEVEL.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** MOD LEVEL.
- **Home sound:** PRESET USER, MOD MULT x1, CAR MULT x1, MOD LEVEL 68, FEEDBACK 70, MOD WAVE HALF SINE.
- **Starter sounds:** VRC7, BELL, CASTLEVANIA ORGAN, SLAP BASS, BRASS, SQUARE LEAD, USER FM, HARPSICHORD.

## Y8950

Two sine operators with separate envelopes for brightness and volume.

| Fader | Name | What it does |
|---|---|---|
| V1 | CONNECT *(steps)* | FM (the modulator bends the carrier) or ADDITIVE (both are heard side by side, like two organ stops). |
| V2 | MOD MULT *(steps)* | the modulator's frequency as a multiple of the note. Low multiples give warm tones, high ones bright and bell-like. |
| V3 | CAR MULT *(steps)* | the carrier's frequency as a multiple of the note. It sets which octave or harmonic you hear. |
| V4 | MOD LEVEL | how hard the modulator bends the carrier. This is the brightness of an FM sound: down is a pure sine, up is harsh and buzzy. |
| V5 | FEEDBACK | feeds the first operator back into itself. A little adds bite; a lot turns it towards a saw, then noise. |
| V6 | MOD ATTACK | how slowly the modulator (the brightness) comes in. |
| V7 | MOD DECAY | how long the brightness takes to fade. Short gives a plucked, percussive start. |
| V8 | CAR ATTACK | how slowly the carrier (the volume) comes in. |
| V9 | CAR DECAY | how long the volume takes to fall to SUSTAIN. |
| V10 | SUSTAIN | the level the chip's own envelope holds while the note is on. At the bottom the note dies away by itself. |
| V11 | LFO *(steps)* | the chip's built-in wobble: OFF, TREMOLO (volume), VIBRATO (pitch) or BOTH. |
| V12 | KEY SCALE | makes the modulator quieter on higher notes, so the top of the keyboard is less harsh. |

- **TIMBRE knob:** MOD LEVEL. **MORPH knob:** FEEDBACK.
- **ENV > a:** MOD LEVEL. **ENV > b:** FEEDBACK. **VEL > c:** MOD LEVEL.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** MOD LEVEL.
- **Home sound:** CONNECT FM, MOD MULT x4, CAR MULT x1, MOD LEVEL 52, FEEDBACK 10, MOD DECAY 30, CAR DECAY 60, SUSTAIN 60.
- **Starter sounds:** Y8950, FM PIANO, ADD ORGAN, FM BASS, MSX AUDIO LEAD, BELL, PAD, TREMOLO EP.

## OPL2

The AdLib sound: two operators and four waveforms.

| Fader | Name | What it does |
|---|---|---|
| V1 | CONNECT *(steps)* | FM (the modulator bends the carrier) or ADDITIVE (both are heard side by side, like two organ stops). |
| V2 | MOD MULT *(steps)* | the modulator's frequency as a multiple of the note. Low multiples give warm tones, high ones bright and bell-like. |
| V3 | CAR MULT *(steps)* | the carrier's frequency as a multiple of the note. It sets which octave or harmonic you hear. |
| V4 | MOD LEVEL | how hard the modulator bends the carrier. This is the brightness of an FM sound: down is a pure sine, up is harsh and buzzy. |
| V5 | FEEDBACK | feeds the first operator back into itself. A little adds bite; a lot turns it towards a saw, then noise. |
| V6 | MOD WAVE *(steps)* | the modulator's waveform: SINE, HALF SINE, ABS SINE or PULSE SINE. The non-sine ones add edge. |
| V7 | CAR WAVE *(steps)* | the carrier's waveform, the same four. |
| V8 | ATTACK | the chip's own envelope: how long the note takes to reach full level. Up is slower. |
| V9 | DECAY | the chip's own envelope: how long it takes to fall to SUSTAIN. Up is longer. |
| V10 | SUSTAIN | the level the chip's own envelope holds while the note is on. At the bottom the note dies away by itself. |
| V11 | LFO *(steps)* | the chip's built-in wobble: OFF, TREMOLO (volume), VIBRATO (pitch) or BOTH. |
| V12 | KEY SCALE | makes the modulator quieter on higher notes, so the top of the keyboard is less harsh. |

- **TIMBRE knob:** MOD LEVEL. **MORPH knob:** FEEDBACK.
- **ENV > a:** MOD LEVEL. **ENV > b:** FEEDBACK. **VEL > c:** MOD LEVEL.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** MOD LEVEL.
- **Home sound:** CONNECT FM, MOD MULT x1, CAR MULT x1, MOD LEVEL 50, FEEDBACK 45, MOD WAVE ABS SINE, CAR WAVE PULSE SINE.
- **Starter sounds:** OPL2, ADLIB LEAD, SQUARE BASS, FM BELL, ORGAN, PWM BUZZ, VIBE, FEEDBACK GROWL.

## OPL3

Two or four operators and eight waveforms. The deepest of the OPL voices.

| Fader | Name | What it does |
|---|---|---|
| V1 | ALGORITHM *(steps)* | how the operators are wired: 2-OP FM, 2-OP ADD (two operators only), 4-OP SERIES (a chain of four: the brightest, most complex) or 4-OP PARALLEL (pairs side by side: organs and layered tones). |
| V2 | MULT 1 *(steps)* | operator 1's frequency multiple (operator 2 stays on the note). |
| V3 | MULT 3 *(steps)* | operator 3's frequency multiple. |
| V4 | MULT 4 *(steps)* | operator 4's frequency multiple. |
| V5 | LEVEL 1 | operator 1's level: the first layer of brightness. |
| V6 | LEVEL 3 | operator 3's level: the second layer (four-operator algorithms only). |
| V7 | WAVE *(steps)* | the operators' waveform, one of the OPL3's eight: SINE, HALF SINE, ABS SINE, PULSE SINE, SINE EVEN, ABS EVEN, SQUARE, DERIVED SQR. |
| V8 | FEEDBACK | feeds the first operator back into itself. A little adds bite; a lot turns it towards a saw, then noise. |
| V9 | ATTACK | the chip's own envelope: how long the note takes to reach full level. Up is slower. |
| V10 | DECAY | the chip's own envelope: how long it takes to fall to SUSTAIN. Up is longer. |
| V11 | SUSTAIN | the level the chip's own envelope holds while the note is on. At the bottom the note dies away by itself. |
| V12 | LFO *(steps)* | the chip's built-in wobble: OFF, TREMOLO (volume), VIBRATO (pitch) or BOTH. |

- **TIMBRE knob:** LEVEL 1. **MORPH knob:** LEVEL 3.
- **ENV > a:** LEVEL 1. **ENV > b:** LEVEL 3. **VEL > c:** LEVEL 1.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** LEVEL 1.
- **Home sound:** the defaults.
- **Starter sounds:** OPL3, 4-OP PIANO, DOOM BASS, PARALLEL ORGAN, SINGLE OP, SYNTH PAD, METAL BELL, OPL4 STYLE.

## OPN2

The Mega Drive chip: four operators, eight algorithms, punchy and gritty.

| Fader | Name | What it does |
|---|---|---|
| V1 | ALGORITHM *(steps)* | one of the eight ways to wire the four operators. 1 is a single chain (most complex); 5 is two pairs; 8 is all four side by side (organ-like). |
| V2 | MULT 1 *(steps)* | operator 1's frequency multiple. |
| V3 | MULT 2 *(steps)* | operator 2's frequency multiple. |
| V4 | MOD LEVEL | the level of every operator that is modulating in this algorithm. This is the brightness. |
| V5 | FEEDBACK | feeds the first operator back into itself. A little adds bite; a lot turns it towards a saw, then noise. |
| V6 | ATTACK | the chip's own envelope: how long the note takes to reach full level. Up is slower. |
| V7 | DECAY | the chip's own envelope: how long it takes to fall to SUSTAIN. Up is longer. |
| V8 | SUSTAIN | the level the chip's own envelope holds while the note is on. At the bottom the note dies away by itself. |
| V9 | DETUNE | detunes operators 1 and 3 slightly in opposite directions for a chorused, thicker tone. |
| V10 | MULT 3 *(steps)* | operator 3's frequency multiple (operator 4 stays on the note). |
| V11 | LFO AM | the chip's LFO on the volume (tremolo). |
| V12 | LFO PM | the chip's LFO on the pitch (vibrato). |

- **TIMBRE knob:** MOD LEVEL. **MORPH knob:** FEEDBACK.
- **ENV > a:** MOD LEVEL. **ENV > b:** FEEDBACK. **VEL > c:** MOD LEVEL.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** MOD LEVEL.
- **Home sound:** ALGORITHM 5, MULT 1 x1, MULT 2 x1, MULT 3 x2, MOD LEVEL 62, FEEDBACK 60.
- **Starter sounds:** OPN2, GENESIS BASS, SLAP, ELEC PIANO, BRASS, CLEAN GUITAR, SYNTH LEAD, BELL PAD.

## OPM

The arcade and X68000 chip: four operators, eight algorithms, cleaner than the OPN2. The same controls.

| Fader | Name | What it does |
|---|---|---|
| V1 | ALGORITHM *(steps)* | one of the eight ways to wire the four operators. 1 is a single chain (most complex); 5 is two pairs; 8 is all four side by side (organ-like). |
| V2 | MULT 1 *(steps)* | operator 1's frequency multiple. |
| V3 | MULT 2 *(steps)* | operator 2's frequency multiple. |
| V4 | MOD LEVEL | the level of every operator that is modulating in this algorithm. This is the brightness. |
| V5 | FEEDBACK | feeds the first operator back into itself. A little adds bite; a lot turns it towards a saw, then noise. |
| V6 | ATTACK | the chip's own envelope: how long the note takes to reach full level. Up is slower. |
| V7 | DECAY | the chip's own envelope: how long it takes to fall to SUSTAIN. Up is longer. |
| V8 | SUSTAIN | the level the chip's own envelope holds while the note is on. At the bottom the note dies away by itself. |
| V9 | DETUNE | detunes operators 1 and 3 slightly in opposite directions for a chorused, thicker tone. |
| V10 | MULT 3 *(steps)* | operator 3's frequency multiple (operator 4 stays on the note). |
| V11 | LFO AM | the chip's LFO on the volume (tremolo). |
| V12 | LFO PM | the chip's LFO on the pitch (vibrato). |

- **TIMBRE knob:** MOD LEVEL. **MORPH knob:** FEEDBACK.
- **ENV > a:** MOD LEVEL. **ENV > b:** FEEDBACK. **VEL > c:** MOD LEVEL.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** MOD LEVEL.
- **Home sound:** ALGORITHM 7, MULT 1 x1, MULT 2 x2, MULT 3 x4, MOD LEVEL 40, FEEDBACK 25, DETUNE 35.
- **Starter sounds:** OPM, X68000 LEAD, ARCADE BASS, ELEC PIANO, STRINGS, TUBULAR BELL, DETUNE KEYS, LFO WOBBLE.

## PAULA

The Amiga: short 8-bit samples with the Amiga's own pitch steps.

| Fader | Name | What it does |
|---|---|---|
| V1 | WAVE A *(steps)* | the first waveform, one of 16: SINE, TRIANGLE, SAW, SQUARE, PULSE 25, PULSE 12, ORGAN, STRINGS, BRASS, PIANO, BASS, VOICE, BELL, BUZZ, NOISE, METAL. |
| V2 | WAVE B *(steps)* | the second waveform, from the same 16. |
| V3 | MORPH | blends from WAVE A (down) to WAVE B (up). |
| V4 | LENGTH *(steps)* | the sample's length, 8 to 128 bytes. Short samples are gritty and tune in big steps high up; long ones are smoother and more in tune. |
| V5 | BITS | the sample resolution. Fully up is the chip's own; lower gets rougher and noisier. |
| V6 | MODULATION *(steps)* | Paula's attach mode: OFF, AM (a second channel shakes the volume), FM (it shakes the pitch) or AM + FM. With it on, WAVE B is the modulator's waveform, MORPH is not used, and two channels play instead of four. |
| V7 | MOD AMOUNT | how strong the modulation is. |
| V8 | MOD RATIO | the modulator's pitch against the note, up to two octaves either way. The centre is the same pitch. |
| V9 | STACK *(steps)* | how the chip's channels are spread on the one note: UNISON, OCTAVES, FIFTHS, MAJOR, MINOR, SUS 4, MAJ 7 or CLUSTER. A chord setting turns one step into a chord. |
| V10 | SPREAD | detunes the channels against each other. A little thickens the sound; a lot makes it beat and wobble. |
| V11 | ARP *(steps)* | the chip-tune arpeggio: the channels jump through a chord very fast so it sounds like one. UP, DOWN, UP DOWN and RANDOM use the STACK's chord (a major chord if STACK is UNISON); OCT UP, MAJOR and MINOR are fixed. |
| V12 | ARP SPEED | how fast the ARP steps, from 4 to 50 notes a second. Near the top it blurs into a single buzzing chord. |

- **TIMBRE knob:** MORPH. **MORPH knob:** MODULATION.
- **ENV > a:** MORPH. **ENV > b:** MOD AMOUNT. **VEL > c:** MORPH.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** MORPH.
- **Home sound:** WAVE A STRINGS, WAVE B VOICE, MORPH 20, LENGTH 32 BYTES, SPREAD 25.
- **Starter sounds:** PAULA, PROTRACKER STRINGS, SAW BASS, AM TREMOLO, FM METAL, CHORD STACK, LOW RES, MORPH PAD.

## ATARI STE

8-bit samples at one of four fixed rates.

| Fader | Name | What it does |
|---|---|---|
| V1 | WAVE A *(steps)* | the first waveform, one of 16: SINE, TRIANGLE, SAW, SQUARE, PULSE 25, PULSE 12, ORGAN, STRINGS, BRASS, PIANO, BASS, VOICE, BELL, BUZZ, NOISE, METAL. |
| V2 | WAVE B *(steps)* | the second waveform, from the same 16. |
| V3 | MORPH | blends from WAVE A (down) to WAVE B (up). |
| V4 | RATE *(steps)* | the playback rate of the STe's sound: 6.25, 12.5, 25 or 50 kHz. Lower is duller and grittier. |
| V5 | BITS | the sample resolution. Fully up is the chip's own; lower gets rougher and noisier. |
| V6 | INTERPOLATE *(steps)* | OFF (stepped, as the machine) or LINEAR (smoothed). |
| V7 | STACK *(steps)* | how the chip's channels are spread on the one note: UNISON, OCTAVES, FIFTHS, MAJOR, MINOR, SUS 4, MAJ 7 or CLUSTER. A chord setting turns one step into a chord. |
| V8 | SPREAD | detunes the channels against each other. A little thickens the sound; a lot makes it beat and wobble. |
| V9 | ARP *(steps)* | the chip-tune arpeggio: the channels jump through a chord very fast so it sounds like one. UP, DOWN, UP DOWN and RANDOM use the STACK's chord (a major chord if STACK is UNISON); OCT UP, MAJOR and MINOR are fixed. |
| V10 | ARP SPEED | how fast the ARP steps, from 4 to 50 notes a second. Near the top it blurs into a single buzzing chord. |
| V11 | TREMOLO | wobbles the volume in the chip's 16 volume steps. Up is deeper. |
| V12 | TREM RATE | the TREMOLO's speed, about 1 to 16 times a second. |

- **TIMBRE knob:** MORPH. **MORPH knob:** RATE.
- **ENV > a:** MORPH. **ENV > b:** RATE. **VEL > c:** MORPH.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** MORPH.
- **Home sound:** WAVE A BRASS, WAVE B SAW, MORPH 15, RATE 12.5 KHZ, INTERPOLATE OFF, SPREAD 10.
- **Starter sounds:** ATARI STE, DMA STRINGS, 25K BRASS, 6K GRIT, 12K ORGAN, INTERPOLATED, STACKED, TREMOLO PAD.

## BEEPER

One bit, on or off, faking several notes.

| Fader | Name | What it does |
|---|---|---|
| V1 | MODE *(steps)* | the 1-bit engine: 1 CHANNEL (one pulse), TRITONE (three notes sharing the bit), PHASER (two pulses combined, phasey), SQUEEKER (four notes, thin and squeaky) or OCTODE (eight very thin pulses). |
| V2 | PULSE WIDTH | the pulses' width. In the multi-note modes thin pulses are quieter but cleaner. |
| V3 | WIDTH SWEEP | moves the pulse width by itself, deeper and faster as you turn it up. |
| V4 | DETUNE | detunes the channels against each other. |
| V5 | STACK *(steps)* | how the chip's channels are spread on the one note: UNISON, OCTAVES, FIFTHS, MAJOR, MINOR, SUS 4, MAJ 7 or CLUSTER. A chord setting turns one step into a chord. |
| V6 | ARP *(steps)* | the chip-tune arpeggio: the channels jump through a chord very fast so it sounds like one. UP, DOWN, UP DOWN and RANDOM use the STACK's chord (a major chord if STACK is UNISON); OCT UP, MAJOR and MINOR are fixed. |
| V7 | ARP SPEED | how fast the ARP steps, from 4 to 50 notes a second. Near the top it blurs into a single buzzing chord. |
| V8 | NOISE | random flips of the bit: crackle and hiss. |
| V9 | LOOP RATE | how often the bit is allowed to change, from 3.5 kHz to 88 kHz. Low rates give the grinding, aliased beeper sound. |
| V10 | CLICK | a click at the start of each note. |
| V11 | PHASE | PHASER: the second pulse's phase. SQUEEKER: how many channels must be on before the speaker moves. No effect in the other modes. |
| V12 | DRUM | a fast pitch drop and a burst of noise at the start of the note. Fully up it is a 1-bit drum. |

- **TIMBRE knob:** PULSE WIDTH. **MORPH knob:** WIDTH SWEEP.
- **ENV > a:** PULSE WIDTH. **ENV > b:** WIDTH SWEEP. **VEL > c:** PULSE WIDTH.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** PULSE WIDTH.
- **Home sound:** LOOP RATE 50, PULSE WIDTH 35.
- **Starter sounds:** BEEPER, TRITONE, 1 BIT LEAD, PHASER, SQUEEKER, OCTODE, 1 BIT DRUM, BEEP ARP.

## DAC6

A 6-bit DAC fed by an imaginary program loop. Rough and stepped.

| Fader | Name | What it does |
|---|---|---|
| V1 | WAVE A *(steps)* | the first waveform, one of 16: SINE, TRIANGLE, SAW, SQUARE, PULSE 25, PULSE 12, ORGAN, STRINGS, BRASS, PIANO, BASS, VOICE, BELL, BUZZ, NOISE, METAL. |
| V2 | WAVE B *(steps)* | the second waveform, from the same 16. |
| V3 | MORPH | blends from WAVE A (down) to WAVE B (up). |
| V4 | RATE | how often the imaginary program writes a sample, from 2 kHz (very rough) to 44 kHz. |
| V5 | BITS | the DAC's resolution, 1 to 6 bits. Fully up is the machine's 6. |
| V6 | STACK *(steps)* | how the chip's channels are spread on the one note: UNISON, OCTAVES, FIFTHS, MAJOR, MINOR, SUS 4, MAJ 7 or CLUSTER. A chord setting turns one step into a chord. |
| V7 | SPREAD | detunes the channels against each other. A little thickens the sound; a lot makes it beat and wobble. |
| V8 | ARP *(steps)* | the chip-tune arpeggio: the channels jump through a chord very fast so it sounds like one. UP, DOWN, UP DOWN and RANDOM use the STACK's chord (a major chord if STACK is UNISON); OCT UP, MAJOR and MINOR are fixed. |
| V9 | ARP SPEED | how fast the ARP steps, from 4 to 50 notes a second. Near the top it blurs into a single buzzing chord. |
| V10 | NOISE | mixes noise into the samples. |
| V11 | TREMOLO | wobbles the volume in the chip's 16 volume steps. Up is deeper. |
| V12 | TREM RATE | the TREMOLO's speed, about 1 to 16 times a second. |

- **TIMBRE knob:** MORPH. **MORPH knob:** RATE.
- **ENV > a:** MORPH. **ENV > b:** RATE. **VEL > c:** MORPH.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** MORPH.
- **Home sound:** WAVE A SAW, WAVE B TRIANGLE, MORPH 25, RATE 20, BITS 45, SPREAD 0.
- **Starter sounds:** DAC6, COCO SQUARE, DRAGON TRI, 6 BIT ORGAN, LOW RATE, NOISE SNARE, BIT BASS, STACK LEAD.

## NES 2A03

Pulse, triangle and noise: the NES.

| Fader | Name | What it does |
|---|---|---|
| V1 | CHANNEL *(steps)* | PULSE, TRIANGLE (the soft stepped bass), NOISE LONG (hiss) or NOISE SHORT (a metallic, pitched rattle). |
| V2 | DUTY *(steps)* | the pulse's width: 12.5 % (thin, nasal), 25 %, 50 % (a full square) or 75 %. |
| V3 | DUTY SWEEP | steps through the four pulse widths over and over. Up is faster. It is the classic moving chip lead. |
| V4 | DETUNE | adds the second pulse channel, slightly detuned. At zero only one pulse plays. |
| V5 | SWEEP | bends the pitch while the note plays. The centre is off; below it the note falls, above it the note rises. |
| V6 | ARP *(steps)* | the chip-tune arpeggio: the channels jump through a chord very fast so it sounds like one. UP, DOWN, UP DOWN and RANDOM use the STACK's chord (a major chord if STACK is UNISON); OCT UP, MAJOR and MINOR are fixed. |
| V7 | ARP SPEED | how fast the ARP steps, from 4 to 50 notes a second. Near the top it blurs into a single buzzing chord. |
| V8 | VOLUME STEPS | forces the amp envelope into the chip's 16 volume steps, so fades become audible little stairs. |
| V9 | STACK *(steps)* | with PULSE: adds the second pulse and the triangle on the chord's other notes. UNISON, OCTAVES, FIFTHS, MAJOR, MINOR, SUS 4, MAJ 7, CLUSTER. |
| V10 | SPREAD | detunes the channels against each other. A little thickens the sound; a lot makes it beat and wobble. |
| V11 | TREMOLO | wobbles the volume in the chip's 16 volume steps. Up is deeper. |
| V12 | TREM RATE | the TREMOLO's speed, about 1 to 16 times a second. |

- **TIMBRE knob:** DUTY. **MORPH knob:** DUTY SWEEP.
- **ENV > a:** DUTY. **ENV > b:** DUTY SWEEP. **VEL > c:** DUTY.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** DETUNE.
- **Home sound:** CHANNEL PULSE, DUTY 25 %, DUTY SWEEP 0, DETUNE 35.
- **Starter sounds:** NES 2A03, PULSE LEAD, TRIANGLE BASS, NOISE HAT, NOISE SNARE, ARP PULSE, DETUNED DUO, CHORD.

## GAME BOY

Pulse, wave and noise: the Game Boy.

| Fader | Name | What it does |
|---|---|---|
| V1 | CHANNEL *(steps)* | PULSE, WAVE (the 32-step sample channel) or NOISE. |
| V2 | DUTY *(steps)* | the pulse's width: 12.5 % (thin, nasal), 25 %, 50 % (a full square) or 75 %. |
| V3 | WAVE *(steps)* | the WAVE channel's waveform, one of the 16 (see the list under SCC). |
| V4 | NOISE WIDTH *(steps)* | 15 BIT (hiss) or 7 BIT (a metallic, pitched buzz). |
| V5 | NOISE CLOCK | the noise's speed. It also follows the note. |
| V6 | DUTY SWEEP | steps through the four pulse widths over and over. Up is faster. It is the classic moving chip lead. |
| V7 | VOLUME STEPS | forces the amp envelope into the chip's 16 volume steps, so fades become audible little stairs. |
| V8 | SWEEP | bends the pitch while the note plays. The centre is off; below it the note falls, above it the note rises. |
| V9 | STACK *(steps)* | how the chip's channels are spread on the one note: UNISON, OCTAVES, FIFTHS, MAJOR, MINOR, SUS 4, MAJ 7 or CLUSTER. A chord setting turns one step into a chord. |
| V10 | SPREAD | detunes the channels against each other. A little thickens the sound; a lot makes it beat and wobble. |
| V11 | ARP *(steps)* | the chip-tune arpeggio: the channels jump through a chord very fast so it sounds like one. UP, DOWN, UP DOWN and RANDOM use the STACK's chord (a major chord if STACK is UNISON); OCT UP, MAJOR and MINOR are fixed. |
| V12 | ARP SPEED | how fast the ARP steps, from 4 to 50 notes a second. Near the top it blurs into a single buzzing chord. |

- **TIMBRE knob:** DUTY. **MORPH knob:** WAVE.
- **ENV > a:** DUTY. **ENV > b:** WAVE. **VEL > c:** DUTY.
- **The modulator's WAVE destination (and CHAOS > TIMBRE) moves:** WAVE.
- **Home sound:** CHANNEL WAVE, WAVE VOICE, SPREAD 0.
- **Starter sounds:** GAME BOY, PULSE LEAD, WAVE BASS, NOISE HIT, 7 BIT NOISE, WAVE LEAD, SWEEP ZAP, ARP.
