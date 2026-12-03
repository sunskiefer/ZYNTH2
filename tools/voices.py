#!/usr/bin/env python3
"""The single source of ZYNTH2's voices: their names and their twenty controls. Writes src/voice_defs.h (the engine's
ENG_DEFS), src/voice_opts.h (the option names of the stepped controls) and src/starter_defs.h, and is read by
tools/gen_params.py (the VOICE selector's options) and tools/panel_art.py (the VOICE page's label windows).

Every voice is a retro sound chip (or a family of chips). Each has twenty controls, the twenty faders of the VOICE page
that are not the envelopes:
  V1 .. V6    the top row's left half: the chip's main controls
  V7 .. V12   the bottom row's left half: the chip's deeper controls
  V13 .. V20  the bottom row's right half: OCTAVE, FINE, VIBRATO, then a modulation envelope (ENV ATTACK, ENV DECAY)
              to two of the chip's controls (ENV > A, ENV > B) and the velocity to one (VEL > A).

A control: C(readout name, label window text ("A|B": two lines), default, steps) or O(name, label, [options], default
option): a stepped control whose options are named (the readout shows the option's name).

    python3 tools/voices.py          (writes src/voice_defs.h, src/voice_opts.h and src/starter_defs.h)"""
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def C(name, label=None, d=0.0, steps=0, up=None, opts=None):
    return {"name": name, "label": label or name, "def": d, "steps": steps, "up": up, "opts": opts}


def O(name, label, opts, di=0):
    """a stepped control with named options (an option is "FULL NAME" or ("FULL NAME", "ABC") for the 3-letter display)"""
    return C(name, label, (di + .5) / len(opts), len(opts), opts=opts)


STACK = ["UNISON", "OCTAVES", "FIFTHS", "MAJOR", "MINOR", "SUS 4", "MAJ 7", "CLUSTER"]
ARP = ["OFF", "UP", "DOWN", "UP DOWN", "RANDOM", "OCT UP", "MAJOR", "MINOR"]
ARP3 = [("OFF", "OFF"), ("UP", "UP"), ("DOWN", "DWN"), ("UP DOWN", "U-D"), ("RANDOM", "RND"), ("OCT UP", "OCT"),
        ("MAJOR", "MAJ"), ("MINOR", "MIN")]
STACK3 = [("UNISON", "UNI"), ("OCTAVES", "OCT"), ("FIFTHS", "5TH"), ("MAJOR", "MAJ"), ("MINOR", "MIN"),
          ("SUS 4", "SU4"), ("MAJ 7", "MA7"), ("CLUSTER", "CLS")]
WAVEBANK = ["SINE", "TRIANGLE", "SAW", "SQUARE", "PULSE 25", "PULSE 12", "ORGAN", "STRINGS", "BRASS", "PIANO", "BASS",
            "VOICE", "BELL", "BUZZ", "NOISE", "METAL"]
WAVEBANK3 = [("SINE", "SIN"), ("TRIANGLE", "TRI"), ("SAW", "SAW"), ("SQUARE", "SQR"), ("PULSE 25", "P25"),
             ("PULSE 12", "P12"), ("ORGAN", "ORG"), ("STRINGS", "STR"), ("BRASS", "BRS"), ("PIANO", "PNO"),
             ("BASS", "BAS"), ("VOICE", "VOX"), ("BELL", "BEL"), ("BUZZ", "BUZ"), ("NOISE", "NOI"), ("METAL", "MTL")]


def ST(a):
    return ARP3 if a == "ARP" else STACK3 if a == "STACK" else a


def STK(name="STACK", di=0):
    return O(name, name, STACK3, di)


def ARPC(name="ARP", di=0):
    return O(name, name, ARP3, di)


def ARPS(name="ARP SPEED", d=.5):
    return C(name, "ARP|SPEED", d)


# each voice: name, three-character name, the control the modulator's WAVE destination moves, the front's TIMBRE and
# MORPH (control indices), the modulation envelope's targets A and B and the velocity's (indices, short names), and
# its twelve own controls
VOICES = [
    # ---------------------------------------------------------------- the PSGs
    dict(name="AY", short="AY", timbre=1, macros=(1, 3), env=((1, "NOISE"), (3, "SPREAD")), vel=(1, "NOISE"), ctrls=[
        O("MIXER", "MIXER", [("TONE", "TON"), ("TONE+NOISE", "T+N"), ("NOISE", "NOI")], 0),
        C("NOISE", "NOISE", .45), STK("STACK", 0), C("SPREAD", "SPREAD", .15), ARPC("ARP", 0), ARPS(),
        O("CLOCK", "CLOCK", [("1.00 MHZ CPC", "1.0"), ("1.50 MHZ", "1.5"), ("1.77 MHZ ZX MSX", "1.8"),
                              ("2.00 MHZ ST", "2.0"), ("3.55 MHZ NEXT", "3.6")], 2),
        O("DAC", "DAC", [("AY-3-8910", "AY"), ("YM2149", "YM")], 1),
        C("CH 2 LEVEL", "CH 2|LEVEL", .8), C("CH 3 LEVEL", "CH 3|LEVEL", .8), C("TREMOLO", "TREM|OLO"),
        C("TREM RATE", "TREM|RATE", .4)]),
    dict(name="AY BUZZ", short="BZZ", timbre=5, macros=(0, 5), env=((5, "DETUNE"), (9, "DEPTH")), vel=(1, "TONE"), ctrls=[
        O("SHAPE", "SHAPE", [("SAW DOWN", "SWD"), ("SAW UP", "SWU"), ("TRIANGLE", "TRI"), ("TRI INVERT", "TRV"),
                              ("DECAY", "DEC"), ("ATTACK", "ATK")], 0),
        C("TONE LEVEL", "TONE|LEVEL", .4),
        O("TONE RATIO", "TONE|RATIO", [("1 : 1", "1:1"), ("1 : 2", "1:2"), ("1 : 4", "1:4"), ("2 : 1", "2:1"),
                                       ("3 : 2", "3:2"), ("5 : 4", "5:4")], 1),
        C("NOISE LEVEL", "NOISE|LEVEL"), C("NOISE RATE", "NOISE|RATE", .5), C("DETUNE", "DETUNE", .5),
        O("CLOCK", "CLOCK", [("1.00 MHZ CPC", "1.0"), ("1.50 MHZ", "1.5"), ("1.77 MHZ ZX MSX", "1.8"),
                              ("2.00 MHZ ST", "2.0"), ("3.55 MHZ NEXT", "3.6")], 2),
        O("DAC", "DAC", [("AY-3-8910", "AY"), ("YM2149", "YM")], 1),
        C("TONE FOLLOW", "TONE|FOLLOW", .5), C("BUZZ DEPTH", "BUZZ|DEPTH"), C("BUZZ RATE", "BUZZ|RATE", .3),
        C("SYNC SHIFT", "SYNC|SHIFT")]),
    dict(name="TURBO AY", short="TBO", timbre=1, macros=(1, 5), env=((1, "SPREAD"), (5, "NOISE")), vel=(1, "SPREAD"), ctrls=[
        O("CHIPS", "CHIPS", [("1 CHIP  3 VOICES", "1"), ("2 CHIPS  6 VOICES", "2"), ("3 CHIPS  9 VOICES", "3")], 2),
        C("SPREAD", "SPREAD", .3), STK("STACK", 0),
        O("MIXER", "MIXER", [("TONE", "TON"), ("TONE+NOISE", "T+N"), ("NOISE", "NOI")], 0), C("NOISE", "NOISE", .4),
        C("CHIP DETUNE", "CHIP|DETUNE", .3), ARPC("ARP", 0), ARPS(),
        O("CLOCK", "CLOCK", [("1.00 MHZ CPC", "1.0"), ("1.50 MHZ", "1.5"), ("1.77 MHZ ZX MSX", "1.8"),
                              ("2.00 MHZ ST", "2.0"), ("3.55 MHZ NEXT", "3.6")], 2),
        O("DAC", "DAC", [("AY-3-8910", "AY"), ("YM2149", "YM")], 1), C("TREMOLO", "TREM|OLO"),
        C("TREM RATE", "TREM|RATE", .4)]),
    dict(name="SN76489", short="SN", timbre=2, macros=(2, 3), env=((2, "NOISE"), (3, "SPREAD")), vel=(2, "NOISE"), ctrls=[
        O("NOISE MODE", "NOISE|MODE", [("PERIODIC", "PER"), ("WHITE", "WHT")], 1),
        O("NOISE RATE", "NOISE|RATE", [("HIGH", "HI"), ("MID", "MID"), ("LOW", "LOW"), ("TONE 3 TIED", "T3")], 1),
        C("NOISE LEVEL", "NOISE|LEVEL", .2), C("SPREAD", "SPREAD", .15), STK("STACK", 0), ARPC("ARP", 0),
        ARPS(), O("CLOCK", "CLOCK", [("3.58 MHZ TI SMS", "3.6"), ("4.00 MHZ BBC", "4.0"), ("2.00 MHZ", "2.0")], 0),
        C("BASS BUZZ", "BASS|BUZZ"), C("TREMOLO", "TREM|OLO"), C("TREM RATE", "TREM|RATE", .4),
        C("CH 3 LEVEL", "CH 3|LEVEL", .8)]),
    dict(name="SAA1099", short="SAA", timbre=1, macros=(1, 4), env=((1, "NOISE"), (4, "ENV")), vel=(1, "NOISE"), ctrls=[
        O("MIXER", "MIXER", [("TONE", "TON"), ("TONE+NOISE", "T+N"), ("NOISE", "NOI")], 0), C("NOISE", "NOISE", .4),
        STK("STACK", 0), C("SPREAD", "SPREAD", .2),
        O("ENVELOPE", "ENVELOPE", [("OFF", "OFF"), ("SAW DOWN", "SWD"), ("SAW UP", "SWU"), ("TRIANGLE", "TRI"),
                                   ("DECAY", "DEC"), ("ATTACK", "ATK"), ("REPEAT DECAY", "RPD"), ("ZIGZAG", "ZIG")], 0),
        C("ENV RATE", "ENV|RATE", .5),
        O("NOISE RATE", "NOISE|RATE", [("31 KHZ", "31"), ("15 KHZ", "15"), ("7.6 KHZ", "7"), ("TONE TIED", "TIE")], 1),
        C("OCTAVE SPREAD", "OCT|SPREAD"), ARPC("ARP", 0), ARPS(), C("CH 2 LEVEL", "CH 2|LEVEL", .8), C("TREMOLO", "TREM|OLO")]),
    dict(name="POKEY", short="POK", timbre=1, macros=(0, 1), env=((1, "HI PASS"), (5, "CLOCK")), vel=(0, "MODE"), ctrls=[
        O("MODE", "MODE", [("PURE TONE", "PUR"), ("POLY4", "P4"), ("POLY5", "P5"), ("POLY5 + 4", "5+4"),
                           ("POLY9", "P9"), ("POLY17", "P17"), ("POLY5 + 17", "5+17"), ("POLY5 + 5", "5+5")], 0),
        C("HI PASS", "HI|PASS"), STK("STACK", 0), C("SPREAD", "SPREAD", .15),
        O("RESOLUTION", "RESO|LUTION", [("8 BIT", "8"), ("16 BIT JOINED", "16")], 1),
        O("CLOCK", "CLOCK", [("64 KHZ", "64"), ("15 KHZ", "15"), ("1.79 MHZ", "1.8")], 2), C("POLY RATE", "POLY|RATE", .5),
        C("HP DETUNE", "HP|DETUNE", .3), ARPC("ARP", 0), ARPS(), C("TREMOLO", "TREM|OLO"), C("CH 2 LEVEL", "CH 2|LEVEL", .8)]),
    dict(name="VIC-20", short="VIC", timbre=3, macros=(3, 4), env=((3, "NOISE"), (4, "SPREAD")), vel=(3, "NOISE"), ctrls=[
        O("VOICE", "VOICE", [("BASS", "BAS"), ("ALTO", "ALT"), ("SOPRANO", "SOP"), ("NOISE", "NOI")], 1),
        STK("STACK", 0), C("SPREAD", "SPREAD", .2), C("NOISE", "NOISE", .1), C("PERIOD STEP", "PERIOD|STEP", .5),
        O("CLOCK", "CLOCK", [("PAL", "PAL"), ("NTSC", "NTS")], 0), C("VOLUME STEPS", "VOL|STEPS"), ARPC("ARP", 0),
        ARPS(), C("TREMOLO", "TREM|OLO"), C("TREM RATE", "TREM|RATE", .4), C("BASS MIX", "BASS|MIX", .3)]),
    # ---------------------------------------------------------------- the SIDs
    dict(name="SID 6581", short="SID", timbre=1, macros=(1, 10), env=((1, "PW"), (10, "CUTOFF")), vel=(1, "PW"), ctrls=[
        O("WAVE", "WAVE", [("TRIANGLE", "TRI"), ("SAW", "SAW"), ("PULSE", "PLS"), ("SAW+TRI", "S+T"), ("PULSE+TRI", "P+T"),
                           ("PULSE+SAW", "P+S"), ("PULSE+SAW+TRI", "ALL"), ("NOISE", "NOI")], 2),
        C("PULSE WIDTH", "PULSE|WIDTH", .5), C("PWM", "PWM", .3), C("PWM RATE", "PWM|RATE", .3), C("RING", "RING"),
        C("SYNC", "SYNC"), C("OSC 2 INTERVAL", "OSC 2|INT", .5, 25), C("OSC 3 INTERVAL", "OSC 3|INT", .5, 25),
        C("DETUNE", "DETUNE", .2),
        O("FILTER", "FILTER", [("OFF", "OFF"), ("LOW PASS", "LP"), ("BAND PASS", "BP"), ("HIGH PASS", "HP"),
                               ("NOTCH", "NCH")], 0), C("FILTER CUTOFF", "SID|CUTOFF", .5), C("FILTER RESO", "SID|RESO", .3)]),
    dict(name="SID 8580", short="S85", timbre=1, macros=(1, 10), env=((1, "PW"), (10, "CUTOFF")), vel=(1, "PW"), ctrls=[
        O("WAVE", "WAVE", [("TRIANGLE", "TRI"), ("SAW", "SAW"), ("PULSE", "PLS"), ("SAW+TRI", "S+T"), ("PULSE+TRI", "P+T"),
                           ("PULSE+SAW", "P+S"), ("PULSE+SAW+TRI", "ALL"), ("NOISE", "NOI")], 2),
        C("PULSE WIDTH", "PULSE|WIDTH", .5), C("PWM", "PWM", .3), C("PWM RATE", "PWM|RATE", .3), C("RING", "RING"),
        C("SYNC", "SYNC"), C("OSC 2 INTERVAL", "OSC 2|INT", .5, 25), C("OSC 3 INTERVAL", "OSC 3|INT", .5, 25),
        C("DETUNE", "DETUNE", .2),
        O("FILTER", "FILTER", [("OFF", "OFF"), ("LOW PASS", "LP"), ("BAND PASS", "BP"), ("HIGH PASS", "HP"),
                               ("NOTCH", "NCH")], 0), C("FILTER CUTOFF", "SID|CUTOFF", .5), C("FILTER RESO", "SID|RESO", .3)]),
    # ---------------------------------------------------------------- the wavetable chips
    dict(name="SCC", short="SCC", timbre=2, macros=(2, 6), env=((2, "MORPH"), (6, "SMOOTH")), vel=(2, "MORPH"), ctrls=[
        O("WAVE A", "WAVE|A", WAVEBANK3, 3), O("WAVE B", "WAVE|B", WAVEBANK3, 2), C("MORPH", "MORPH", .3), STK("STACK", 0),
        C("SPREAD", "SPREAD", .15), C("BITS", "BITS", 1.), C("SMOOTH", "SMOOTH", .2), C("FOLD", "FOLD"),
        C("WAVE SKEW", "WAVE|SKEW"), ARPC("ARP", 0), ARPS(), C("CH LEVELS", "CH|LEVELS", .6)]),
    # ---------------------------------------------------------------- the FM chips
    dict(name="OPLL", short="OPL", timbre=3, macros=(3, 4), env=((3, "MOD LVL"), (4, "FDBACK")), vel=(3, "MOD LVL"), ctrls=[
        O("PRESET", "PRESET", [("USER", "USR"), ("VIOLIN", "VLN"), ("GUITAR", "GTR"), ("PIANO", "PNO"), ("FLUTE", "FLT"),
                               ("CLARINET", "CLR"), ("OBOE", "OBO"), ("TRUMPET", "TPT"), ("ORGAN", "ORG"), ("HORN", "HRN"),
                               ("SYNTH", "SYN"), ("HARPSI", "HPS"), ("VIBRAPHONE", "VIB"), ("SYN BASS", "SBS"),
                               ("AC BASS", "ABS"), ("EL GUITAR", "EGT")], 0),
        C("MOD MULT", "MOD|MULT", .1, 16), C("CAR MULT", "CAR|MULT", .1, 16), C("MOD LEVEL", "MOD|LEVEL", .4),
        C("FEEDBACK", "FEED|BACK", .3), C("ATTACK", "ATTACK", .1), C("DECAY", "DECAY", .6), C("SUSTAIN", "SUSTAIN", .85),
        O("MOD WAVE", "MOD|WAVE", [("SINE", "SIN"), ("HALF SINE", "HLF")], 0),
        O("CAR WAVE", "CAR|WAVE", [("SINE", "SIN"), ("HALF SINE", "HLF")], 0),
        O("LFO", "LFO", [("OFF", "OFF"), ("TREMOLO", "TRM"), ("VIBRATO", "VIB"), ("BOTH", "BTH")], 0),
        C("KEY SCALE", "KEY|SCALE")]),
    dict(name="VRC7", short="VRC", timbre=3, macros=(3, 4), env=((3, "MOD LVL"), (4, "FDBACK")), vel=(3, "MOD LVL"), ctrls=[
        O("PRESET", "PRESET", [("USER", "USR"), ("BELL", "BEL"), ("GUITAR", "GTR"), ("WOODWIND", "WWD"), ("HARPSICHORD", "HPS"),
                               ("BRASS", "BRS"), ("FLUTE", "FLT"), ("CLARINET", "CLR"), ("SYNTH", "SYN"), ("ORGAN", "ORG"),
                               ("PIANO", "PNO"), ("SLAP BASS", "SLP"), ("ELEC GUITAR", "EGT"), ("SQUARE", "SQR"),
                               ("TRUMPET", "TPT"), ("BASS", "BAS")], 0),
        C("MOD MULT", "MOD|MULT", .1, 16), C("CAR MULT", "CAR|MULT", .1, 16), C("MOD LEVEL", "MOD|LEVEL", .4),
        C("FEEDBACK", "FEED|BACK", .3), C("ATTACK", "ATTACK", .1), C("DECAY", "DECAY", .6), C("SUSTAIN", "SUSTAIN", .85),
        O("MOD WAVE", "MOD|WAVE", [("SINE", "SIN"), ("HALF SINE", "HLF")], 0),
        O("CAR WAVE", "CAR|WAVE", [("SINE", "SIN"), ("HALF SINE", "HLF")], 0),
        O("LFO", "LFO", [("OFF", "OFF"), ("TREMOLO", "TRM"), ("VIBRATO", "VIB"), ("BOTH", "BTH")], 0),
        C("KEY SCALE", "KEY|SCALE")]),
    dict(name="Y8950", short="Y89", timbre=3, macros=(3, 4), env=((3, "MOD LVL"), (4, "FDBACK")), vel=(3, "MOD LVL"), ctrls=[
        O("CONNECT", "CONNECT", [("FM", "FM"), ("ADDITIVE", "ADD")], 0), C("MOD MULT", "MOD|MULT", .1, 16),
        C("CAR MULT", "CAR|MULT", .1, 16), C("MOD LEVEL", "MOD|LEVEL", .4), C("FEEDBACK", "FEED|BACK", .3),
        C("MOD ATTACK", "MOD|ATTACK", .1), C("MOD DECAY", "MOD|DECAY", .5), C("CAR ATTACK", "CAR|ATTACK", .1),
        C("CAR DECAY", "CAR|DECAY", .5), C("SUSTAIN", "SUSTAIN", .85),
        O("LFO", "LFO", [("OFF", "OFF"), ("TREMOLO", "TRM"), ("VIBRATO", "VIB"), ("BOTH", "BTH")], 0),
        C("KEY SCALE", "KEY|SCALE")]),
    dict(name="OPL2", short="OP2", timbre=3, macros=(3, 4), env=((3, "MOD LVL"), (4, "FDBACK")), vel=(3, "MOD LVL"), ctrls=[
        O("CONNECT", "CONNECT", [("FM", "FM"), ("ADDITIVE", "ADD")], 0), C("MOD MULT", "MOD|MULT", .1, 16),
        C("CAR MULT", "CAR|MULT", .1, 16), C("MOD LEVEL", "MOD|LEVEL", .4), C("FEEDBACK", "FEED|BACK", .3),
        O("MOD WAVE", "MOD|WAVE", [("SINE", "SIN"), ("HALF SINE", "HLF"), ("ABS SINE", "ABS"), ("PULSE SINE", "PLS")], 0),
        O("CAR WAVE", "CAR|WAVE", [("SINE", "SIN"), ("HALF SINE", "HLF"), ("ABS SINE", "ABS"), ("PULSE SINE", "PLS")], 0),
        C("ATTACK", "ATTACK", .1), C("DECAY", "DECAY", .5), C("SUSTAIN", "SUSTAIN", .85),
        O("LFO", "LFO", [("OFF", "OFF"), ("TREMOLO", "TRM"), ("VIBRATO", "VIB"), ("BOTH", "BTH")], 0),
        C("KEY SCALE", "KEY|SCALE")]),
    dict(name="OPL3", short="OP3", timbre=4, macros=(4, 5), env=((4, "LEVEL 1"), (5, "LEVEL 3")), vel=(4, "LEVEL 1"), ctrls=[
        O("ALGORITHM", "ALGO", [("2-OP FM", "FM"), ("2-OP ADD", "ADD"), ("4-OP SERIES", "SER"), ("4-OP PARALLEL", "PAR")], 2),
        C("MULT 1", "MULT|1", .1, 16), C("MULT 3", "MULT|3", .15, 16), C("MULT 4", "MULT|4", .1, 16),
        C("LEVEL 1", "LEVEL|1", .4), C("LEVEL 3", "LEVEL|3", .3),
        O("WAVE", "WAVE", [("SINE", "SIN"), ("HALF SINE", "HLF"), ("ABS SINE", "ABS"), ("PULSE SINE", "PLS"),
                           ("SINE EVEN", "EVN"), ("ABS EVEN", "AEV"), ("SQUARE", "SQR"), ("DERIVED SQR", "DSQ")], 0),
        C("FEEDBACK", "FEED|BACK", .3), C("ATTACK", "ATTACK", .1), C("DECAY", "DECAY", .5), C("SUSTAIN", "SUSTAIN", .85),
        O("LFO", "LFO", [("OFF", "OFF"), ("TREMOLO", "TRM"), ("VIBRATO", "VIB"), ("BOTH", "BTH")], 0)]),
    dict(name="OPN2", short="OPN", timbre=3, macros=(3, 4), env=((3, "MOD LVL"), (4, "FDBACK")), vel=(3, "MOD LVL"), ctrls=[
        C("ALGORITHM", "ALGO", .5 / 8, 8), C("MULT 1", "MULT|1", .1, 16), C("MULT 2", "MULT|2", .15, 16),
        C("MOD LEVEL", "MOD|LEVEL", .4), C("FEEDBACK", "FEED|BACK", .3), C("ATTACK", "ATTACK", .1),
        C("DECAY", "DECAY", .6), C("SUSTAIN", "SUSTAIN", .85), C("DETUNE", "DETUNE"), C("MULT 3", "MULT|3", .05, 16),
        C("LFO AM", "LFO|AM"), C("LFO PM", "LFO|PM")]),
    dict(name="OPM", short="OPM", timbre=3, macros=(3, 4), env=((3, "MOD LVL"), (4, "FDBACK")), vel=(3, "MOD LVL"), ctrls=[
        C("ALGORITHM", "ALGO", 3.5 / 8, 8), C("MULT 1", "MULT|1", .1, 16), C("MULT 2", "MULT|2", .15, 16),
        C("MOD LEVEL", "MOD|LEVEL", .4), C("FEEDBACK", "FEED|BACK", .3), C("ATTACK", "ATTACK", .1),
        C("DECAY", "DECAY", .6), C("SUSTAIN", "SUSTAIN", .85), C("DETUNE", "DETUNE"), C("MULT 3", "MULT|3", .05, 16),
        C("LFO AM", "LFO|AM"), C("LFO PM", "LFO|PM")]),
    # ---------------------------------------------------------------- the sample and 1-bit machines
    dict(name="PAULA", short="PAU", timbre=2, macros=(2, 5), env=((2, "MORPH"), (6, "MOD AMT")), vel=(2, "MORPH"), ctrls=[
        O("WAVE A", "WAVE|A", WAVEBANK3, 7), O("WAVE B", "WAVE|B", WAVEBANK3, 2), C("MORPH", "MORPH", .3),
        O("LENGTH", "LENGTH", [("8 BYTES", "8"), ("16 BYTES", "16"), ("32 BYTES", "32"), ("64 BYTES", "64"),
                               ("128 BYTES", "128")], 2),
        C("BITS", "BITS", 1.),
        O("MODULATION", "MOD|ULATION", [("OFF", "OFF"), ("AM", "AM"), ("FM", "FM"), ("AM + FM", "A+F")], 0),
        C("MOD AMOUNT", "MOD|AMOUNT", .4), C("MOD RATIO", "MOD|RATIO", .5), STK("STACK", 0), C("SPREAD", "SPREAD", .2),
        ARPC("ARP", 0), ARPS()]),
    dict(name="ATARI STE", short="STE", timbre=2, macros=(2, 3), env=((2, "MORPH"), (3, "RATE")), vel=(2, "MORPH"), ctrls=[
        O("WAVE A", "WAVE|A", WAVEBANK3, 7), O("WAVE B", "WAVE|B", WAVEBANK3, 2), C("MORPH", "MORPH", .3),
        O("RATE", "RATE", [("6.25 KHZ", "6K"), ("12.5 KHZ", "12K"), ("25 KHZ", "25K"), ("50 KHZ", "50K")], 2),
        C("BITS", "BITS", 1.), O("INTERPOLATE", "INTER|POLATE", [("OFF", "OFF"), ("LINEAR", "LIN")], 0), STK("STACK", 0),
        C("SPREAD", "SPREAD", .2), ARPC("ARP", 0), ARPS(), C("TREMOLO", "TREM|OLO"), C("TREM RATE", "TREM|RATE", .4)]),
    dict(name="BEEPER", short="BPR", timbre=1, macros=(1, 2), env=((1, "WIDTH"), (2, "SWEEP")), vel=(1, "WIDTH"), ctrls=[
        O("MODE", "MODE", [("1 CHANNEL", "1CH"), ("TRITONE", "TRI"), ("PHASER", "PHS"), ("SQUEEKER", "SQK"),
                           ("OCTODE", "OCT")], 1),
        C("PULSE WIDTH", "PULSE|WIDTH", .5), C("WIDTH SWEEP", "WIDTH|SWEEP", .3), C("DETUNE", "DETUNE", .15),
        STK("STACK", 0), ARPC("ARP", 0), ARPS(), C("NOISE", "NOISE"), C("LOOP RATE", "LOOP|RATE", .8), C("CLICK", "CLICK"),
        C("PHASE", "PHASE", .3), C("DRUM", "DRUM")]),
    dict(name="DAC6", short="DAC", timbre=2, macros=(2, 3), env=((2, "MORPH"), (3, "RATE")), vel=(2, "MORPH"), ctrls=[
        O("WAVE A", "WAVE|A", WAVEBANK3, 3), O("WAVE B", "WAVE|B", WAVEBANK3, 1), C("MORPH", "MORPH", .3),
        C("RATE", "RATE", .7), C("BITS", "BITS", 1.), STK("STACK", 0), C("SPREAD", "SPREAD", .15), ARPC("ARP", 0),
        ARPS(), C("NOISE", "NOISE"), C("TREMOLO", "TREM|OLO"), C("TREM RATE", "TREM|RATE", .4)]),
    dict(name="NES 2A03", short="NES", timbre=1, macros=(1, 2), env=((1, "DUTY"), (2, "SWEEP")), vel=(1, "DUTY"), ctrls=[
        O("CHANNEL", "CHANNEL", [("PULSE", "PLS"), ("TRIANGLE", "TRI"), ("NOISE LONG", "NLG"), ("NOISE SHORT", "NSH")], 0),
        O("DUTY", "DUTY", [("12.5 %", "12"), ("25 %", "25"), ("50 %", "50"), ("75 %", "75")], 1),
        C("DUTY SWEEP", "DUTY|SWEEP", .3), C("DETUNE", "DETUNE", .15), C("SWEEP", "SWEEP", .5), ARPC("ARP", 0), ARPS(),
        C("VOLUME STEPS", "VOL|STEPS"), STK("STACK", 0), C("SPREAD", "SPREAD", .2), C("TREMOLO", "TREM|OLO"),
        C("TREM RATE", "TREM|RATE", .4)]),
    dict(name="GAME BOY", short="GB", timbre=1, macros=(1, 2), env=((1, "DUTY"), (2, "WAVE")), vel=(1, "DUTY"), ctrls=[
        O("CHANNEL", "CHANNEL", [("PULSE", "PLS"), ("WAVE", "WAV"), ("NOISE", "NOI")], 0),
        O("DUTY", "DUTY", [("12.5 %", "12"), ("25 %", "25"), ("50 %", "50"), ("75 %", "75")], 1),
        O("WAVE", "WAVE", WAVEBANK3, 3), O("NOISE WIDTH", "NOISE|WIDTH", [("15 BIT", "15"), ("7 BIT", "7")], 0),
        C("NOISE CLOCK", "NOISE|CLOCK", .5), C("DUTY SWEEP", "DUTY|SWEEP", .3), C("VOLUME STEPS", "VOL|STEPS"),
        C("SWEEP", "SWEEP", .5), STK("STACK", 0), C("SPREAD", "SPREAD", .2), ARPC("ARP", 0), ARPS()]),
]


# ---------------------------------------------------------------- 0.1.1: each voice's home sound and its WAVE target
# The home settings: what makes each chip sound like itself and unlike the others (0.1.0's homes were too alike: most
# of the square-wave chips were a plain unison square, the two-operator FM chips one identical patch). A value is a
# 0..1 level, or an option / step index for a stepped control.
HOME = {
    "AY": {"STACK": 0, "SPREAD": .1, "CH 2 LEVEL": .8, "CH 3 LEVEL": .6},
    "AY BUZZ": {},
    "TURBO AY": {"CHIPS": 2, "SPREAD": .35, "CHIP DETUNE": .5},
    "SN76489": {"BASS BUZZ": .75, "SPREAD": .12, "NOISE LEVEL": 0.},
    "SAA1099": {"MIXER": 1, "NOISE": .3, "NOISE RATE": 3, "SPREAD": .1, "OCTAVE SPREAD": .5},
    "POKEY": {"HI PASS": .7, "HP DETUNE": .35, "RESOLUTION": 1, "SPREAD": .05},
    "VIC-20": {"VOICE": 1, "SPREAD": 0., "BASS MIX": .8, "NOISE": 0.},
    "SID 6581": {"WAVE": 2, "PULSE WIDTH": .5, "PWM": .55, "PWM RATE": .35, "DETUNE": .25, "FILTER": 1,
                 "FILTER CUTOFF": .5, "FILTER RESO": .5},
    "SID 8580": {"WAVE": 5, "PULSE WIDTH": .35, "PWM": 0., "DETUNE": .3, "OSC 2 INTERVAL": 24, "OSC 3 INTERVAL": 12, "FILTER": 3,
                 "FILTER CUTOFF": .35, "FILTER RESO": .3},
    "SCC": {"WAVE A": 6, "WAVE B": 12, "MORPH": .35, "SPREAD": .12, "SMOOTH": .1},
    "OPLL": {"PRESET": 0, "MOD MULT": 2, "CAR MULT": 1, "MOD LEVEL": .5, "FEEDBACK": .35, "CAR WAVE": 1},
    "VRC7": {"PRESET": 0, "MOD MULT": 1, "CAR MULT": 1, "MOD LEVEL": .68, "FEEDBACK": .7, "MOD WAVE": 1},
    "Y8950": {"CONNECT": 0, "MOD MULT": 4, "CAR MULT": 1, "MOD LEVEL": .52, "FEEDBACK": .1, "MOD DECAY": .3,
              "CAR DECAY": .6, "SUSTAIN": .6},
    "OPL2": {"CONNECT": 0, "MOD MULT": 1, "CAR MULT": 1, "MOD LEVEL": .5, "FEEDBACK": .45, "MOD WAVE": 2, "CAR WAVE": 3},
    "OPL3": {},
    "OPN2": {"ALGORITHM": 4, "MULT 1": 1, "MULT 2": 1, "MULT 3": 2, "MOD LEVEL": .62, "FEEDBACK": .6},
    "OPM": {"ALGORITHM": 6, "MULT 1": 1, "MULT 2": 2, "MULT 3": 4, "MOD LEVEL": .4, "FEEDBACK": .25, "DETUNE": .35},
    "PAULA": {"WAVE A": 7, "WAVE B": 11, "MORPH": .2, "LENGTH": 2, "SPREAD": .25},
    "ATARI STE": {"WAVE A": 8, "WAVE B": 2, "MORPH": .15, "RATE": 1, "INTERPOLATE": 0, "SPREAD": .1},
    "BEEPER": {"LOOP RATE": .5, "PULSE WIDTH": .35},
    "DAC6": {"WAVE A": 2, "WAVE B": 1, "MORPH": .25, "RATE": .2, "BITS": .45, "SPREAD": .0},
    "NES 2A03": {"CHANNEL": 0, "DUTY": 1, "DUTY SWEEP": 0., "DETUNE": .35},
    "GAME BOY": {"CHANNEL": 1, "WAVE": 11, "SPREAD": 0.},
}
# the control the modulator's WAVE destination (and CHAOS > TIMBRE) moves: one that is heard at every setting
WAVE_TARGET = {
    "AY": "CH 2 LEVEL", "AY BUZZ": "TONE LEVEL", "TURBO AY": "TREMOLO", "SN76489": "SPREAD", "SAA1099": "SPREAD",
    "POKEY": "HP DETUNE", "VIC-20": "NOISE", "SID 6581": "PULSE WIDTH", "SID 8580": "PULSE WIDTH", "SCC": "MORPH",
    "OPLL": "MOD LEVEL", "VRC7": "MOD LEVEL", "Y8950": "MOD LEVEL", "OPL2": "MOD LEVEL", "OPL3": "LEVEL 1",
    "OPN2": "MOD LEVEL", "OPM": "MOD LEVEL", "PAULA": "MORPH", "ATARI STE": "MORPH", "BEEPER": "PULSE WIDTH",
    "DAC6": "MORPH", "NES 2A03": "DETUNE", "GAME BOY": "WAVE",
}
for _v in VOICES:
    _idx = {c["name"]: i for i, c in enumerate(_v["ctrls"])}
    for _k, _val in HOME[_v["name"]].items():
        _c = _v["ctrls"][_idx[_k]]
        _c["def"] = (_val + .5) / _c["steps"] if _c["steps"] else float(_val)
    _v["timbre"] = _idx[WAVE_TARGET[_v["name"]]]


def S(i, n):
    """a stepped control's option i of n, as its value"""
    return (i + 0.5) / n



def play_row(v):
    """V13 .. V20: the same kinds of control on every voice, aimed at the voice's own"""
    (a, an), (b, bn) = v["env"]
    vi, vn = v["vel"]
    return [C("OCTAVE", d=2.5 / 5, steps=5), C("FINE", d=.5), C("VIBRATO"),
            C("ENV ATTACK", "ENV|ATTACK"), C("ENV DECAY", "ENV|DECAY", .4),
            C("ENV > " + v["ctrls"][a]["name"], "ENV>|" + an, .5), C("ENV > " + v["ctrls"][b]["name"], "ENV>|" + bn, .5),
            C("VEL > " + v["ctrls"][vi]["name"], "VEL>|" + vn, .5)]


def all_ctrls(v):
    return v["ctrls"] + play_row(v)


NUM_STARTERS = 8
NAMES = [v["name"] for v in VOICES]
DEEP = 12          # the controls an engine reads itself
CTRLS = 20


def labels():
    """every voice's twenty label-window texts (tools/panel_art.py)"""
    return [[c["label"] for c in all_ctrls(v)] for v in VOICES]


def cstr(s):
    return '"%s"' % s.replace("\\", "\\\\").replace('"', '\\"')


def opt(o):
    return o if isinstance(o, tuple) else (o, o[:3])


def main():
    L = ["/* GENERATED by tools/voices.py: do not edit. The voices' names and their twenty controls (src/engines.c",
         " * includes it inside ENG_DEFS). */"]
    O = ["/* GENERATED by tools/voices.py: do not edit. The option names of the stepped controls (src/engines.c). */",
         "typedef struct { int n; const char *const *full, *const *abbr; } OptSet;"]
    table = []
    for i, v in enumerate(VOICES):
        cs = all_ctrls(v)
        assert len(v["ctrls"]) == DEEP, v["name"]
        (a, _), (b, _) = v["env"]
        L.append("    [%d] = {%s, %s," % (i, cstr(v["name"]), cstr(v["short"])))
        L.append("        {" + ", ".join(cstr(c["name"]) for c in cs) + "},")
        L.append("        {" + ", ".join(cstr(c["label"]) for c in cs) + "},")
        L.append("        {" + ", ".join("%.6ff" % c["def"] for c in cs) + "},")
        L.append("        %d, {" % v["timbre"] + ", ".join(str(c["steps"]) for c in cs) + "},")
        L.append("        {%d, %d}, {%d, %d, %d}," % (v["macros"][0], v["macros"][1], a, b, v["vel"][0]))
        L.append("        {" + ", ".join("%.6ff" % c["def"] for c in cs) + "},")      # "up": unused in ZYNTH2
        L.append("        {" + ", ".join("-1" for c in cs) + "}},")
        row = []
        for k, c in enumerate(cs):
            if c["opts"]:
                os_ = [opt(o) for o in c["opts"]]
                O.append("static const char *const OF_%d_%d[] = {%s};" % (i, k, ", ".join(cstr(o[0]) for o in os_)))
                O.append("static const char *const OA_%d_%d[] = {%s};" % (i, k, ", ".join(cstr(o[1]) for o in os_)))
                row.append("{%d, OF_%d_%d, OA_%d_%d}" % (len(os_), i, k, i, k))
            else:
                row.append("{0, 0, 0}")
        table.append("    {" + ", ".join(row) + "},")
    O.append("static const OptSet ENG_OPTS[NUM_ENGINES][ENG_SLIDERS] = {")
    O += table
    O.append("};")
    open(os.path.join(ROOT, "src", "voice_defs.h"), "w").write("\n".join(L) + "\n")
    open(os.path.join(ROOT, "src", "voice_opts.h"), "w").write("\n".join(O) + "\n")
    # the starter sounds
    import gen_params
    from starters import STARTERS
    keys = {key: sp for sp, key, *_ in gen_params.SOUND + gen_params.SOUND2}
    names, most = [], 0
    for v in VOICES:
        st = STARTERS[v["name"]]
        assert len(st) == NUM_STARTERS, v["name"]
        names.append(st)
        for _, d in st:
            most = max(most, len(d))
    T = ["/* GENERATED by tools/voices.py: do not edit. Each voice's eight starter sounds (src/sound.c): the name and",
         " * what changes from the voice's home sound. */",
         "#define NUM_STARTERS %d" % NUM_STARTERS, "#define STARTER_SETS %d" % (most + 1),
         "static const char *const STARTER_NAMES[NUM_ENGINES][NUM_STARTERS] = {"]
    for st in names:
        T.append("    {" + ", ".join(cstr(n) for n, _ in st) + "},")
    T += ["};", "static const StarterSet STARTERS[NUM_ENGINES][NUM_STARTERS][STARTER_SETS] = {"]
    for st in names:
        T.append("    {")
        for n, d in st:
            items = []
            for k, val in d.items():
                sp = "SP_" + k if k.startswith("V") else "SP_" + keys[k]
                items.append("{%s, %.6ff}" % (sp, float(val)))
            T.append("        {" + ", ".join(items + ["{255, 0.f}"]) + "},")
        T.append("    },")
    T.append("};")
    open(os.path.join(ROOT, "src", "starter_defs.h"), "w").write("\n".join(T) + "\n")
    print("voices: %d, %d controls each" % (len(VOICES), CTRLS))


if __name__ == "__main__":
    main()
