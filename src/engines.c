/* ZYNTH2 -- the voice list (src/voice_defs.h, from tools/voices.py), the controls' texts, and the dispatch to the
 * engines: the chip models written here (eng_chips.c) and the chip cores (chipx.cc). */
#include <stdio.h>
#include <string.h>
#include "eng_dsp.h"

float ENG_SIN[SIN_SIZE + 1];
float ENG_HANN[257];

void fam_render(int type, FamSt *s, const EngIn *in, float *out, int n);
void chips_tables_init(void);

const EngDef ENG_DEFS[NUM_ENGINES] = {
#include "voice_defs.h"
};
#include "voice_opts.h"

int eng_on_core(int type)
{
    switch (type) {
    case ENG_AY: case ENG_AYBUZZ: case ENG_TURBO: case ENG_SN: case ENG_SCC: case ENG_OPLL: case ENG_VRC7:
    case ENG_Y8950: case ENG_OPL2: case ENG_OPL3: case ENG_OPN2: case ENG_OPM: return 1;
    default: return 0;
    }
}

static void signed_text(float x, const char *unit, char *buf, int n, int full)
{
    const int v = (int)(x + (x >= 0 ? .5f : -.5f));
    if (full && unit) snprintf(buf, (size_t)n, v > 0 ? "+%d %s" : "%d %s", v, unit);
    else snprintf(buf, (size_t)n, v > 0 ? "+%d" : "%d", v);
}

int eng_step(int type, int slider, float v)
{
    const int n = ENG_DEFS[type].steps[slider];
    return n ? zone(v, n) : 0;
}

void eng_value_text(int type, int sl, float v, char *buf, int n, int full)
{
    static const char *const OPL_MULT[16] = {"0.5", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "10", "12", "12", "15", "15"};
    const int k = eng_step(type, sl, v);
    /* the play row (V13..V20), the same on every voice */
    if (sl == PR_OCT) { signed_text((float)(k - 2), "OCT", buf, n, full); return; }
    if (sl == PR_FINE) { signed_text((v - .5f) * 200.f, "CENTS", buf, n, full); return; }
    if (sl == PR_ENV_A || sl == PR_ENV_B || sl == PR_VEL) { signed_text((v - .5f) * 200.f, "%", buf, n, full); return; }
    if (type < 0 || type >= NUM_ENGINES || sl < 0 || sl >= ENG_SLIDERS) { buf[0] = 0; return; }
    if (ENG_OPTS[type][sl].n) {
        snprintf(buf, (size_t)n, "%s", full ? ENG_OPTS[type][sl].full[k] : ENG_OPTS[type][sl].abbr[k]);
        return;
    }
    if (ENG_DEFS[type].steps[sl] == 25) { signed_text((float)(k - 12), "SEMI", buf, n, full); return; }   /* the SID's intervals */
    if (ENG_DEFS[type].steps[sl] == 16) {                                                               /* an operator's multiple */
        const int opn = type == ENG_OPN2 || type == ENG_OPM;
        if (opn && k) snprintf(buf, (size_t)n, full ? "x %d" : "X%d", k);
        else snprintf(buf, (size_t)n, full ? "x %s" : "%s", opn ? "0.5" : OPL_MULT[k]);
        return;
    }
    if (ENG_DEFS[type].steps[sl] == 8) { snprintf(buf, (size_t)n, full ? "ALGORITHM %d" : "A%d", k + 1); return; }
    snprintf(buf, (size_t)n, "%d", (int)(clampe(v, 0, 1) * 100.f + .5f));
}

float eng_sub_octave(int type, const float *p) { (void)type; (void)p; return 1.f; }
float eng_tone(int type, const float *p) { (void)type; (void)p; return 1.f; }

/* ---------------------------------------------------------------- dispatch */
void eng_tables_init(void)
{
    static int done;
    int i;
    if (done) return;
    for (i = 0; i <= SIN_SIZE; i++) ENG_SIN[i] = sinf(TWO_PI_F * (float)i / SIN_SIZE);
    for (i = 0; i <= 256; i++) ENG_HANN[i] = 0.5f - 0.5f * cosf(TWO_PI_F * (float)i / 256.f);
    chips_tables_init();
    done = 1;
}

void eng_reset(Eng *e, int type)
{
    void *mi = e->mi;
    memset(e, 0, sizeof *e);
    e->mi = mi;
    e->type = (uint8_t)(type < 0 || type >= NUM_ENGINES ? ENG_AY : type);
    e->fresh = 1;
    if (mi && eng_on_core(e->type)) mi_reset(mi, e->type);
}

/* each voice's output trim: the home sounds at about the same loudness */
static const float TRIM[NUM_ENGINES] = {
    [ENG_AY] = 1.2f, [ENG_AYBUZZ] = 1.8f, [ENG_TURBO] = 2.3f, [ENG_SN] = 1.15f, [ENG_SAA] = .9f, [ENG_POKEY] = .8f,
    [ENG_VIC] = .62f, [ENG_SID6581] = .8f, [ENG_SID8580] = .9f, [ENG_SCC] = 1.45f, [ENG_OPLL] = 1.8f, [ENG_VRC7] = 1.1f,
    [ENG_Y8950] = 3.6f, [ENG_OPL2] = 1.3f, [ENG_OPL3] = .95f, [ENG_OPN2] = 1.1f, [ENG_OPM] = 1.9f, [ENG_PAULA] = 1.f,
    [ENG_STE] = 2.f, [ENG_BEEPER] = .7f, [ENG_DAC6] = 1.15f, [ENG_NES] = .7f, [ENG_GB] = 2.6f,
};

void eng_render(Eng *e, const EngIn *in, float *out, int n)
{
    if (eng_on_core(e->type)) {
        if (e->mi) mi_render(e->mi, e->type, &e->u.core, in, out, n);
        else memset(out, 0, sizeof(float) * (size_t)n);
    } else fam_render(e->type, &e->u.fam, in, out, n);
    { const float g = TRIM[e->type]; int k; for (k = 0; k < n; k++) out[k] *= g; }
    e->fresh = 0;
}
