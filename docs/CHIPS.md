# The chips in ZYNTH2

ZYNTH2 has 23 voices, and every one is a sound chip (or a sound circuit) from a home computer, console or arcade
board. This page says what each one is, what it sounds like, where it came from, and how ZYNTH2 makes it.

"Core" means the voice runs on an existing open-source emulation of the chip, credited in [CREDITS.md](../CREDITS.md).
"Model" means the voice was written for ZYNTH2: it follows the chip's own arithmetic, but it is not a cycle-exact
emulation and uses no other emulator's code.

| Voice | Chip | Year | Machines | How ZYNTH2 makes it |
|---|---|---|---|---|
| AY | General Instrument AY-3-8910 / Yamaha YM2149 | 1978 | ZX Spectrum 128, Amstrad CPC, MSX, Atari ST | Core: emu2149 |
| AY BUZZ | the same chip, envelope as oscillator | 1978 | Atari ST, ZX Spectrum | Core: emu2149 |
| TURBO AY | two or three AY chips | 1990s on | TurboSound, ZX Spectrum Next | Core: emu2149 |
| SN76489 | Texas Instruments SN76489 | 1979 | TI-99/4A, BBC Micro, ColecoVision, Sega Master System | Core: emu76489 |
| SAA1099 | Philips SAA1099 | 1980s | Sam Coupe, Creative Game Blaster | Model |
| POKEY | Atari POKEY | 1979 | Atari 400/800/XL/XE, Atari arcade boards | Model |
| VIC-20 | MOS 6560 / 6561 "VIC" | 1980 | Commodore VIC-20 | Model |
| SID 6581 | MOS 6581 | 1982 | Commodore 64 | Model |
| SID 8580 | MOS 8580 | 1986 | Commodore 64C, Commodore 128 | Model |
| SCC | Konami SCC / SCC+ | 1987 | MSX (Konami cartridges) | Core: emu2212 |
| OPLL | Yamaha YM2413 | 1986 | MSX-MUSIC / FM-PAC, Sega Master System FM unit | Core: emu2413 |
| VRC7 | Konami VRC7 | 1991 | Famicom (Lagrange Point) | Core: emu2413 |
| Y8950 | Yamaha Y8950 | 1980s | MSX-AUDIO | Core: ymfm |
| OPL2 | Yamaha YM3812 | 1985 | AdLib, Sound Blaster | Core: ymfm |
| OPL3 | Yamaha YMF262 | 1990s | Sound Blaster Pro 2 and 16 | Core: ymfm |
| OPN2 | Yamaha YM2612 | 1988 | Sega Mega Drive / Genesis | Core: ymfm |
| OPM | Yamaha YM2151 | 1983 | Arcade boards, Sharp X68000, Yamaha CX5M | Core: ymfm |
| PAULA | Commodore 8364 "Paula" | 1985 | Amiga | Model |
| ATARI STE | the STe's DMA sound | 1989 | Atari STe | Model |
| BEEPER | a 1-bit speaker | 1982 | ZX Spectrum | Model |
| DAC6 | a 6-bit DAC | 1980 | TRS-80 Color Computer, Dragon 32/64 | Model |
| NES 2A03 | Ricoh 2A03 | 1983 | Nintendo Famicom / NES | Model |
| GAME BOY | the Game Boy's sound unit | 1989 | Nintendo Game Boy | Model |

The years are when the chip or machine first appeared.

---

## The square-wave chips (PSGs)

### AY (AY-3-8910 / YM2149)
- **What it is:** three square-wave channels, one noise generator and one shared volume envelope.
- **The sound:** bright, hollow and very clean. Chords are usually faked with fast arpeggios, because three notes is
  all it has.
- **The story:** General Instrument made it in 1978 and it went into a huge number of machines: the Spectrum 128,
  the Amstrad CPC, the MSX computers, the Vectrex and the Intellivision. Yamaha's licensed copy, the YM2149, is the
  chip in the Atari ST. The two differ mainly in their volume curve, which is ZYNTH2's DAC control.
- **In ZYNTH2:** all three channels play one note. CLOCK is the machine's crystal, so the high notes go slightly out
  of tune exactly as they did on that machine.

### AY BUZZ
- **What it is:** the same chip, played with a trick. Its volume envelope can repeat, and if you make it repeat fast
  enough it becomes a sawtooth or triangle oscillator.
- **The sound:** a thick, growling bass that a plain AY cannot make. It is the signature bass of Atari ST and later
  Spectrum music.
- **The story:** the chip's designers meant the envelope for slow fades. Musicians found the trick themselves and
  called it the "buzzer".
- **In ZYNTH2:** the envelope runs at the note's pitch, with a tone channel and noise beside it. The envelope's
  period is a whole number, so some notes are a little off, as on the machine.

### TURBO AY
- **What it is:** two or three AY chips at once, six or nine channels.
- **The sound:** the AY, but wide and detuned, closer to a supersaw made of squares.
- **The story:** TurboSound was a Spectrum add-on with a second AY, popular in Eastern Europe. The ZX Spectrum Next
  has three AYs built in.
- **In ZYNTH2:** CHIPS picks one, two or three, and CHIP DETUNE spreads them.

### SN76489
- **What it is:** three square channels and a noise channel, with 16 volume steps and no envelope.
- **The sound:** simpler and a little rougher than the AY. Its "periodic noise" mode makes a buzzy bass.
- **The story:** Texas Instruments built it for the TI-99/4A. It then appeared in the BBC Micro, the ColecoVision,
  the IBM PCjr and, as a copy inside a larger chip, the Sega Master System.
- **In ZYNTH2:** BASS BUZZ plays the periodic noise at the note, which is how Master System and BBC music got its
  low bass.

### SAA1099
- **What it is:** six square channels in stereo, two noise generators and two envelope generators.
- **The sound:** like a bigger AY, slightly softer, with envelope shapes that give sawtooth-like tones.
- **The story:** Philips made it. It is best known from the Sam Coupe (1989), a British computer that arrived too
  late to sell well, and from Creative's first PC sound card, the Game Blaster, which carried two.
- **In ZYNTH2:** three channels, the noise and the envelope generator, with the chip's own coarse tuning steps.

### POKEY
- **What it is:** four channels, each a divider whose output is chopped by "polynomial counters" (shift registers
  that make repeating noise patterns).
- **The sound:** unmistakable. Pure squares, metallic buzzes, engine rumbles and gritty basses, all from the same
  channel by changing its distortion mode.
- **The story:** Atari designed it in 1979 for the Atari 400 and 800. Its name comes from POtentiometer and KEYboard,
  because it also read the paddles and the keys. It went into many Atari arcade machines too.
- **In ZYNTH2:** MODE is the distortion. 8-bit tuning is coarse like the real machine; RESOLUTION 16 BIT joins two
  dividers for exact tuning, which the real chip can also do.

### VIC-20
- **What it is:** three square voices fixed an octave apart (bass, alto, soprano), a noise voice and one volume for
  all of them.
- **The sound:** thin and slightly out of tune, because each voice has only 128 possible pitches.
- **The story:** the VIC chip made the picture and the sound of the Commodore VIC-20, the first computer to sell a
  million units. Its limits pushed Commodore to build the SID next.
- **In ZYNTH2:** the 7-bit pitch steps are kept, so notes can be up to 1 % off. PERIOD STEP makes that coarser or finer.

---

## The SIDs

### SID 6581
- **What it is:** three oscillators (triangle, sawtooth, pulse, noise), ring modulation, oscillator sync and a real
  analogue filter, all on one chip.
- **The sound:** a small analogue synth. Fat pulse-width leads, filter sweeps and hard basses.
- **The story:** Bob Yannes designed it in 1981 for the Commodore 64 because he wanted a real synthesizer chip, and
  later co-founded Ensoniq. The filter varied from chip to chip, so no two C64s sound exactly alike.
- **In ZYNTH2:** a model with the 6581's weak combined waveforms, bent filter range and soft distortion. It is not
  reSID and is not bit-exact.

### SID 8580
- **What it is:** the revised SID used in later Commodore 64s.
- **The sound:** cleaner and brighter, with a more even filter and combined waveforms that work properly.
- **The story:** Commodore redesigned the chip in the mid-1980s on a newer process. Fans still argue about which
  one sounds better.
- **In ZYNTH2:** the same model with the 8580's waveforms and filter range.

---

## The wavetable chip

### SCC
- **What it is:** five channels, each playing a tiny 32-byte waveform that the program can redraw.
- **The sound:** smooth, organ-like and bell-like tones that square-wave chips cannot make.
- **The story:** Konami put it inside its own MSX game cartridges from 1987, so games like Nemesis 2 and Salamander
  sounded far better than the MSX's built-in AY. The later SCC+ came in the Snatcher sound cartridge.
- **In ZYNTH2:** the 32-byte wave is written from a bank of 16 shapes, morphed between WAVE A and WAVE B.

---

## The FM chips (Yamaha and relatives)

These make sound by frequency modulation: one sine wave (the modulator) bends the pitch of another (the carrier). An
"operator" is one of those sine generators with its own envelope.

### OPLL (YM2413)
- **What it is:** a low-cost FM chip with two operators per voice, 15 built-in instruments and one you can design.
- **The sound:** soft, slightly toy-like FM. Pianos, flutes and basses that sit well together.
- **The story:** Yamaha cut down the OPL2 to make it cheap. It is the MSX-MUSIC standard (the FM-PAC cartridge) and
  the FM option of the Japanese Sega Master System.
- **In ZYNTH2:** PRESET picks one of the 15 ROM instruments, or USER for the patch made by the faders.

### VRC7
- **What it is:** Konami's version of the OPLL with six channels and a different set of 15 instruments.
- **The sound:** like the OPLL with brighter, more metallic presets.
- **The story:** it was used for sound in exactly one game, Lagrange Point for the Famicom (1991), which makes it one
  of the rarest sound chips.
- **In ZYNTH2:** the same core as the OPLL, switched to the VRC7's instrument set.

### Y8950
- **What it is:** an OPL-family chip with two sine operators per voice.
- **The sound:** warm, plain FM: electric pianos, organs and basses.
- **The story:** it is the MSX-AUDIO chip, sold in cartridges from Philips, Panasonic and Toshiba. The real chip
  also plays ADPCM samples; ZYNTH2 uses its FM side.
- **In ZYNTH2:** modulator and carrier have separate ATTACK and DECAY.

### OPL2 (YM3812)
- **What it is:** nine voices of two-operator FM, with four waveforms instead of only a sine.
- **The sound:** the sound of early-1990s PC games. Buzzy, nasal and instantly recognisable.
- **The story:** the AdLib card (1987) and the first Sound Blaster (1989) both used it, which made it the PC standard
  for years.
- **In ZYNTH2:** one voice with both operators' waveforms on the faders.

### OPL3 (YMF262)
- **What it is:** the OPL2 doubled: eighteen voices, eight waveforms, stereo and four-operator voices.
- **The sound:** richer and deeper than the OPL2. The Doom soundtrack is OPL3.
- **The story:** it arrived with the Sound Blaster Pro 2 and Sound Blaster 16. The Moonsound cartridge for MSX uses
  the OPL4, which is an OPL3 plus a sample player.
- **In ZYNTH2:** two operators, or four in series or in parallel. The OPL4's sample half needs a ROM and is not
  included.

### OPN2 (YM2612)
- **What it is:** six voices of four-operator FM with eight ways (algorithms) to connect the operators.
- **The sound:** punchy, gritty and aggressive. Slap basses and metallic leads.
- **The story:** it is the Sega Mega Drive / Genesis sound chip. Its slightly dirty output is part of that console's
  character.
- **In ZYNTH2:** one voice with all eight algorithms and the chip's own LFO.

### OPM (YM2151)
- **What it is:** eight voices of four-operator FM, close to a DX-style synth on a chip.
- **The sound:** cleaner and more polished than the OPN2. Glassy electric pianos, bells and brass.
- **The story:** Yamaha's first single-chip FM synthesizer. It drove the sound of a great many 1980s arcade games
  and the Sharp X68000 computer.
- **In ZYNTH2:** one voice, eight algorithms, pitch set the way the chip does it (key code and fraction).

---

## The sample and 1-bit machines

### PAULA
- **What it is:** four channels that play 8-bit samples at any speed, two on the left and two on the right.
- **The sound:** real recorded sounds, slightly crunchy and unfiltered at the top.
- **The story:** Paula is the Amiga's sound chip (1985). Karsten Obarski's Ultimate Soundtracker (1987) was written
  for it, and that program started the whole tracker and MOD music scene.
- **In ZYNTH2:** short looped waves at the Amiga's integer pitch steps. MODULATION is Paula's real "attach" feature,
  where one channel modulates another's volume or pitch.

### ATARI STE
- **What it is:** 8-bit stereo sample playback at four fixed rates (about 6, 12.5, 25 and 50 kHz).
- **The sound:** lo-fi at the low rates, clean at the top one.
- **The story:** Atari added it to the STe in 1989 to answer the Amiga. It sits beside the ST's YM2149.
- **In ZYNTH2:** four software-mixed voices pushed through one 8-bit stream at the chosen RATE.

### BEEPER
- **What it is:** one speaker that can only be on or off.
- **The sound:** harsh, fizzy and thin, yet it can play several notes at once by switching very fast.
- **The story:** the original ZX Spectrum (1982) had nothing else. Programmers such as Tim Follin wrote engines that
  squeezed chords and drums out of that single bit, and the Spectrum scene is still writing new ones.
- **In ZYNTH2:** the modes (TRITONE, PHASER, SQUEEKER, OCTODE) are named after well-known beeper engines and follow
  the same ideas: channels sharing, XOR-ing or counting on the one bit.

### DAC6
- **What it is:** a 6-bit digital-to-analogue converter, with the CPU writing every single sample.
- **The sound:** stepped and grainy. The slower the program loop, the rougher it gets.
- **The story:** the TRS-80 Color Computer (1980) and the Dragon 32 (1982) had no sound chip at all, only this, so
  the computer could do nothing else while it played.
- **In ZYNTH2:** three software voices; RATE is the speed of the imaginary program loop and BITS its resolution.

### NES 2A03
- **What it is:** two pulse channels (four widths), a triangle channel and a noise channel.
- **The sound:** the classic console sound: pulse leads, a soft triangle bass and noise drums.
- **The story:** Ricoh built it for the Famicom (1983). Its triangle is stepped in 16 levels, which gives the bass
  its slight buzz.
- **In ZYNTH2:** CHANNEL picks pulse, triangle or noise. The sample (DPCM) channel is not included.

### GAME BOY
- **What it is:** two pulse channels, a wave channel that plays 32 four-bit samples, and a noise channel.
- **The sound:** like the NES but softer, with a rounder bass from the wave channel.
- **The story:** the Game Boy (1989) sound unit is still used by musicians today through programs like LSDJ.
- **In ZYNTH2:** CHANNEL picks pulse, wave or noise; the wave comes from the same bank of 16 shapes.

---

## Where the idea came from

ZYNTH2 started from looking at [emulOS](https://github.com/ESP-WORKS/emulOS), a launcher for retro-computer emulators,
and asking which of those machines' sound chips could become synth voices on the Force. No code from emulOS or from
the emulators it launches is used.

The chip and machine names belong to their owners and are used only to say which chip a voice follows.
