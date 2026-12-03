/* ZYNTH2 -- the voice engines: one per voice type, chosen per track with the VOICE selector. Every voice is a retro
 * sound chip.
 *
 * Every engine makes the raw tone of a track (one monophonic voice): the track's voice then runs it through the same
 * chain as LXRXXL ZYNTH (FM LVL, SUB, NOISE, SWARM, DRIVE, FILTER, VCA). Each voice has twenty controls (the VOICE
 * page's faders V1..V20, 0..1, whose labels change with the voice): an engine reads V1..V12 itself; V13..V20 (OCTAVE,
 * FINE, VIBRATO and a modulation envelope and the velocity aimed at the voice's own controls) are applied around it by
 * voice.c. Names, labels and defaults: tools/voices.py (src/voice_defs.h).
 *
 * Chip cores used (third_party/chips, each under its own license): emu2149 (AY-3-8910 / YM2149), emu76489 (SN76489),
 * emu2212 (Konami SCC), emu2413 (YM2413 OPLL / VRC7), all MIT, Mitsutaka Okazaki; ymfm (Y8950, YM3812 OPL2, YMF262
 * OPL3, YM2612 OPN2, YM2151 OPM), BSD-3-Clause, Aaron Giles. The other chips (SID, POKEY, SAA1099, VIC, Paula, STe DMA,
 * the 1-bit beeper, the 6-bit DAC, the NES 2A03 and the Game Boy) are models written here (src/eng_chips.c). */
#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    ENG_AY, ENG_AYBUZZ, ENG_TURBO, ENG_SN, ENG_SAA, ENG_POKEY, ENG_VIC, ENG_SID6581, ENG_SID8580, ENG_SCC,
    ENG_OPLL, ENG_VRC7, ENG_Y8950, ENG_OPL2, ENG_OPL3, ENG_OPN2, ENG_OPM,
    ENG_PAULA, ENG_STE, ENG_BEEPER, ENG_DAC6, ENG_NES, ENG_GB,
    NUM_ENGINES
};
#define ENG_SLIDERS 20           /* the controls of a voice (V1..V20) */
#define ENG_DEEP 12              /* the ones an engine reads itself (V1..V12) */
/* V13..V20: the play row (voice.c) */
enum { PR_OCT = 12, PR_FINE, PR_VIB, PR_ENV_ATK, PR_ENV_DEC, PR_ENV_A, PR_ENV_B, PR_VEL };
#define ENG_MAX_BLOCK 8          /* the voice renders its engine in blocks of at most this many frames */

/* what an engine gets for one block (the voice's control rate) */
typedef struct {
    float note;                  /* the pitch in semitones (MIDI), with glide, pitch envelope and pitch modulation */
    float freq;                  /* the same in Hz */
    float p[ENG_SLIDERS];        /* the controls, 0..1 (the modulator's WAVE destination, the modulation envelope and
                                    the velocity already added) */
    float vel, accent;           /* this note's velocity 0..1, accent 0/1 */
    float env;                   /* the amp envelope now, 0..1 (engines with their own envelopes follow it) */
    float fmIdx, fmRatio;        /* FM LVL as a phase-modulation index and FM RATIO */
    float bpm;
    uint8_t gate;                /* the note is held */
    uint8_t trig;                /* a new note started (not a slide) since the last block */
    uint8_t wave;                /* the panel's SQR / SAW / TRI switch (0, 1, 2): the SUB's wave */
} EngIn;

/* the arpeggio every chip voice can run (ARP, ARP SPEED) */
typedef struct { float ph; int8_t i, dir; uint8_t on; uint32_t rnd; } ArpSt;

/* the state of the chip models written here (eng_chips.c) */
typedef struct {
    uint32_t ph[9];              /* the oscillators' phases */
    float cnt[4];                /* POKEY: the dividers' clocks to the next tick */
    double clock;                /* POKEY: the chip's time in clocks */
    uint32_t lfsr[4], rnd;
    uint8_t bit[9];              /* the oscillators' outputs / latches */
    float aux[8];                /* filters, envelopes, sweeps */
    float lfoPh, tremPh, envPh, pwmPh;
    float hold, holdPh, hold2;
    ArpSt arp;
} FamSt;

/* the chips that run on a core (chipx.cc): the note and register bookkeeping; the cores live in the slot's bank */
typedef struct {
    ArpSt arp;
    float lfoPh, tremPh;
    uint8_t keyed, init;
    uint8_t last[40];            /* the registers' last values (written only when they change) */
    int32_t lastPer[9];
    float dc, dcIn;
} CoreSt;

typedef struct {
    uint8_t type;                /* ENG_* */
    uint8_t fresh;               /* reset: the next block starts the engine from rest */
    union { FamSt fam; CoreSt core; } u;
    void *mi;                    /* the slot's chip cores (chipx.cc), allocated once per engine slot */
} Eng;

/* ---------------------------------------------------------------- the voices' names and sliders (engines.c) */
typedef struct {
    const char *name;            /* the VOICE selector: the name as given ("SID 6581") */
    const char *shortName;       /* three characters for the panel's display */
    const char *slider[ENG_SLIDERS];   /* the readout's names of V1..V20 */
    const char *label[ENG_SLIDERS];    /* the VOICE page's label windows ("MOD|LEVEL": two lines) */
    float def[ENG_SLIDERS];      /* each control's default */
    int8_t timbre;               /* the control the modulator's WAVE destination moves */
    uint8_t steps[ENG_SLIDERS];  /* > 0: the control picks one of this many options */
    int8_t macro[2];             /* the front panel's TIMBRE and MORPH: the controls that change the voice the most */
    int8_t target[3];            /* the modulation envelope's A and B, the velocity's (V1..V12, 0-based) */
    float up[ENG_SLIDERS];       /* unused in ZYNTH2 (the defaults) */
    int8_t upCopy[ENG_SLIDERS];
} EngDef;
extern const EngDef ENG_DEFS[NUM_ENGINES];

void eng_tables_init(void);                     /* the shared tables (sine, the wave bank, POKEY's polynomials): once */
void eng_reset(Eng *e, int type);               /* a new voice type, or the voice from rest */
void eng_render(Eng *e, const EngIn *in, float *out, int n);   /* writes n <= ENG_MAX_BLOCK frames */
int eng_step(int type, int slider, float v);    /* a stepped slider's option index */
void eng_value_text(int type, int slider, float v, char *buf, int n, int full);   /* the display (3 chars) / readout */
float eng_sub_octave(int type, const float *p);   /* the SUB oscillator's octave below the note (1 or 2) */
float eng_tone(int type, const float *p);       /* the post-filter TONE, 0..1 (1 = open) */
int eng_on_core(int type);                      /* the voice runs on a chip core (chipx.cc) */

/* shared by the models and the cores (eng_chips.c) */
#define WB_WAVES 16
#define WB_LEN 128
extern float ENG_WB[WB_WAVES][WB_LEN];          /* the wave bank: 16 single cycles, -1..1 */
float chip_stack(int stack, int ch);            /* STACK: channel ch's interval in semitones */
float chip_arp(ArpSt *a, int mode, float speed, int stack, int n, int trig);   /* ARP: the offset now, for n frames */

/* chipx.cc: the chip cores */
void *mi_new(void);
void mi_free(void *m);
void mi_reset(void *m, int type);
void mi_render(void *m, int type, CoreSt *st, const EngIn *in, float *out, int n);

#ifdef __cplusplus
}
#endif
