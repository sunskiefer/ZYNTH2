# Credits and licenses

ZYNTH2 is free and is **not for sale**. It is by **L'Cronx**, with **artwork by Suns Kiefer**.

## ZYNTH2's own license

ZYNTH2 is under the **LXR02 Open-Source license** ([LICENSE](LICENSE)), because it descends from LXRXXL ZYNTH,
LXRXXL BAZZLINE and LXRXXL, which are built on the LXR02 Open-Source code. In short:

- no selling and no commercial use;
- every binary must come with its complete source (each release has a `-source.zip`);
- the license text and credits must stay with it.

## Code by other people

Every part below keeps its own license. Each license file is in the repo at the path shown, and all of them are also
packed into `LICENSES.txt` inside the plugin folder of every release.

| Part | Used for | Author | License | License file |
|---|---|---|---|---|
| [emu2149](https://github.com/digital-sound-antiques/emu2149) | AY, AY BUZZ, TURBO AY | Mitsutaka Okazaki | MIT | `third_party/chips/emu2149/LICENSE` |
| [emu76489](https://github.com/digital-sound-antiques/emu76489) | SN76489 | Mitsutaka Okazaki | MIT | `third_party/chips/emu76489/LICENSE` |
| [emu2212](https://github.com/digital-sound-antiques/emu2212) | SCC | Mitsutaka Okazaki | MIT | `third_party/chips/emu2212/LICENSE` |
| [emu2413](https://github.com/digital-sound-antiques/emu2413) | OPLL, VRC7 | Mitsutaka Okazaki | MIT | `third_party/chips/emu2413/LICENSE` |
| [ymfm](https://github.com/aaronsgiles/ymfm) | Y8950, OPL2, OPL3, OPN2, OPM | Aaron Giles | BSD-3-Clause | `third_party/chips/ymfm/LICENSE` |
| LXR02Open | the SUB oscillator's tables | Julian Schmidt (Sonic Potions LXR), Brendan Clarke (LXR02Open) | LXR02 Open-Source | `third_party/lxr02open/LICENSE` |
| [mpc-vst-plugins](https://github.com/open-mpc/mpc-vst-plugins) | the VST2 wrapper, skin builder and installer | its contributors | MIT | `third_party/mpc-vst-plugins/LICENSE` |
| DSEG14 Classic | the display font | keshikan | SIL OFL 1.1 | `art/fonts/DSEG-LICENSE.txt` |
| Michroma | the panel font | Vernon Adams | SIL OFL 1.1 | `art/fonts/Michroma-OFL.txt` |

The exact commit of each chip core is recorded in `third_party/chips/VENDORED_COMMITS`.

MIT and BSD-3-Clause allow their code to be used inside a work under another license as long as their notices are
kept, which they are. **No GPL code is used**, because the LXR02 license cannot be combined with it. That is why the
two SID voices are models written for ZYNTH2 and not reSID.

## Written for ZYNTH2

The SID 6581, SID 8580, POKEY, SAA1099, VIC-20, PAULA, ATARI STE, BEEPER, DAC6, NES 2A03 and GAME BOY voices
(`src/eng_chips.c`) and the code that drives the chip cores (`src/chipx.cc`). They use no other emulator's code.

## Carried over from the earlier plugins

The sequencer, the voice chain, the delay, CHAOS, SHIFT, the mixer and the presets come from LXRXXL ZYNTH, LXRXXL
BAZZLINE and LXRXXL, all by L'Cronx.

## Thanks

- SHIFT's Hilbert transformer uses Olli Niemitalo's published all-pass coefficients.
- [emulOS](https://github.com/ESP-WORKS/emulOS) by ESP-WORKS gave the idea of turning those machines' chips into
  voices. No emulOS code is used.
- The people who designed the original chips; their stories are in [docs/CHIPS.md](docs/CHIPS.md).

## Trademarks

ZYNTH2 is not affiliated with or endorsed by General Instrument, Microchip, Yamaha, Texas Instruments, Philips,
Atari, Commodore, MOS Technology, Konami, Nintendo, Ricoh, Sega, Sinclair, Amstrad, Tandy, Dragon Data, Creative,
Erica Synths, Sonic Potions or Akai Professional. Their names only say which chip or machine a voice follows.

*This is a plain-language summary, not legal advice. The license files are what count.*
