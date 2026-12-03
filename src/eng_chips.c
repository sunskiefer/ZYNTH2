/* ZYNTH2 -- the chip models written here: SID 6581 / 8580, POKEY, SAA1099, VIC-20, Paula, the Atari STe's DMA sound,
 * the 1-bit beeper, the 6-bit DAC, the NES 2A03 and the Game Boy. Each follows its chip's own arithmetic where that
 * is what gives it its sound (the register widths that quantise the pitch, the polynomial counters, the bit depths,
 * the volume steps); none is a cycle-exact emulation, and none uses another emulator's code. Also the helpers every
 * chip voice shares: the wave bank, STACK and ARP. */
#include <string.h>
#include "eng_dsp.h"

float ENG_WB[WB_WAVES][WB_LEN];
static uint8_t POLY4[15], POLY5[31], POLY9[511], POLY17[131071 / 8 + 1];

static const int8_t STK[8][4] = {{0, 0, 0, 0}, {0, 12, -12, 24}, {0, 7, 12, 19}, {0, 4, 7, 12}, {0, 3, 7, 12},
                                 {0, 5, 7, 12}, {0, 4, 7, 11}, {0, 1, 2, 3}};

float chip_stack(int stack, int ch) { return (float)STK[stack & 7][ch & 3]; }

/* ARP: OFF, UP, DOWN, UP DOWN, RANDOM (over the STACK's chord; a major chord when the STACK is UNISON), OCT UP, MAJOR,
 * MINOR. 4 .. 50 notes a second. */
float chip_arp(ArpSt *a, int mode, float speed, int stack, int n, int trig)
{
    static const int8_t OCTS[4] = {0, 12, 24, 12};
    const int8_t *ch = mode == 5 ? OCTS : mode == 6 ? STK[3] : mode == 7 ? STK[4] : STK[stack ? stack & 7 : 3];
    if (!mode) { a->on = 0; return 0.f; }
    if (trig || !a->on) { a->ph = 0.f; a->i = mode == 2 ? 3 : 0; a->dir = 1; a->on = 1; }
    a->ph += 4.f * exp2f(clampe(speed, 0, 1) * 3.64f) * (float)n / SR;
    while (a->ph >= 1.f) {
        a->ph -= 1.f;
        switch (mode) {
        case 2: a->i = (int8_t)((a->i + 3) & 3); break;
        case 3:
            if (a->i + a->dir > 3 || a->i + a->dir < 0) a->dir = (int8_t)-a->dir;
            a->i = (int8_t)(a->i + a->dir);
            break;
        case 4: a->i = (int8_t)(xrand(&a->rnd) & 3); break;
        default: a->i = (int8_t)((a->i + 1) & 3); break;
        }
    }
    return (float)ch[a->i & 3];
}

/* ---------------------------------------------------------------- the tables */
static void wb_add(float *w, const float *h, int nh)
{
    int i, k;
    float pk = 0.f;
    for (i = 0; i < WB_LEN; i++) {
        float s = 0.f;
        for (k = 0; k < nh; k++) if (h[k] != 0.f) s += h[k] * sinf(TWO_PI_F * (float)((k + 1) * i) / WB_LEN);
        w[i] = s;
        if (fabsf(s) > pk) pk = fabsf(s);
    }
    for (i = 0; i < WB_LEN; i++) w[i] /= pk > 0.f ? pk : 1.f;
}

void chips_tables_init(void)
{
    int i, k;
    uint32_t r;
    float h[24];
    for (i = 0; i < WB_LEN; i++) {
        const float t = (float)i / WB_LEN;
        ENG_WB[0][i] = sinf(TWO_PI_F * t);
        ENG_WB[1][i] = t < .25f ? 4.f * t : t < .75f ? 2.f - 4.f * t : 4.f * t - 4.f;
        ENG_WB[2][i] = 2.f * t - 1.f;
        ENG_WB[3][i] = t < .5f ? 1.f : -1.f;
        ENG_WB[4][i] = t < .25f ? 1.f : -1.f;
        ENG_WB[5][i] = t < .125f ? 1.f : -1.f;
    }
    memset(h, 0, sizeof h); h[0] = 1; h[1] = .8f; h[2] = .6f; h[3] = .5f; h[5] = .35f; h[7] = .3f; wb_add(ENG_WB[6], h, 24);
    for (k = 0; k < 24; k++) h[k] = (1.f / (float)(k + 1)) * (k == 2 || k == 3 || k == 8 ? 1.8f : 1.f) * (k > 12 ? .4f : 1.f);
    wb_add(ENG_WB[7], h, 24);                                                        /* STRINGS */
    for (k = 0; k < 24; k++) h[k] = expf(-(float)((k - 3) * (k - 3)) / 14.f) + .3f / (float)(k + 1);
    wb_add(ENG_WB[8], h, 24);                                                        /* BRASS */
    for (k = 0; k < 24; k++) h[k] = 1.f / (float)((k + 1) * (k + 1)) * (k % 2 ? .6f : 1.f) + (k == 6 ? .08f : 0.f);
    wb_add(ENG_WB[9], h, 24);                                                        /* PIANO */
    memset(h, 0, sizeof h); h[0] = 1; h[1] = .5f; h[2] = .12f; h[3] = .2f; wb_add(ENG_WB[10], h, 24);   /* BASS */
    for (k = 0; k < 24; k++) h[k] = .15f / (float)(k + 1) + expf(-(float)((k - 4) * (k - 4)) / 3.f) +
                                    .6f * expf(-(float)((k - 10) * (k - 10)) / 5.f);
    wb_add(ENG_WB[11], h, 24);                                                       /* VOICE */
    memset(h, 0, sizeof h); h[0] = 1; h[3] = .6f; h[6] = .45f; h[10] = .35f; h[15] = .25f; h[21] = .15f;
    wb_add(ENG_WB[12], h, 24);                                                       /* BELL */
    for (k = 0; k < 24; k++) h[k] = k < 2 ? .3f : 1.f;
    wb_add(ENG_WB[13], h, 24);                                                       /* BUZZ */
    r = 0x1234567u;
    for (i = 0; i < WB_LEN; i++) ENG_WB[14][i] = brand(&r);                          /* NOISE */
    memset(h, 0, sizeof h); h[0] = .6f; h[2] = 1; h[4] = .8f; h[8] = .7f; h[12] = .6f; h[17] = .5f; h[22] = .4f;
    wb_add(ENG_WB[15], h, 24);                                                       /* METAL */
    /* POKEY's polynomial counters: 4, 5, 9 and 17 bits */
    r = 0xF; for (i = 0; i < 15; i++) { POLY4[i] = (uint8_t)(r & 1); r = (r >> 1) | ((((r >> 1) ^ r) & 1) << 3); }
    r = 0x1F; for (i = 0; i < 31; i++) { POLY5[i] = (uint8_t)(r & 1); r = (r >> 1) | ((((r >> 2) ^ r) & 1) << 4); }
    r = 0x1FF; for (i = 0; i < 511; i++) { POLY9[i] = (uint8_t)(r & 1); r = (r >> 1) | ((((r >> 5) ^ r) & 1) << 8); }
    r = 0x1FFFF;
    memset(POLY17, 0, sizeof POLY17);
    for (i = 0; i < 131071; i++) { if (r & 1) POLY17[i >> 3] |= (uint8_t)(1 << (i & 7)); r = (r >> 1) | ((((r >> 5) ^ r) & 1) << 16); }
}

/* ---------------------------------------------------------------- small shared parts */
static inline float note_hz(float note) { return 440.f * exp2f((note - 69.f) * (1.f / 12.f)); }
static inline float wb_at(int w, float t) { return ENG_WB[w & 15][(int)(t * WB_LEN) & (WB_LEN - 1)]; }
static inline float qbits(float x, float bits)
{
    const float q = exp2f(bits - 1.f);
    return floorf(x * q + .5f) / q;
}
/* TREMOLO in 16 steps, as a chip's volume register does it */
static float trem16(float *ph, float depth, float rate, int n)
{
    if (depth < .005f) return 1.f;
    *ph += (1.f + rate * 15.f) * (float)n / SR;
    *ph -= floorf(*ph);
    return floorf((1.f - depth * (.5f - .5f * esinf(*ph))) * 15.f + .5f) / 15.f;
}
/* VOLUME STEPS: the amp envelope in a 4-bit register's 16 steps (the voice's VCA applies the envelope itself) */
static inline float volsteps(float env, float amt)
{
    if (amt < .005f || env < .004f) return 1.f;
    return 1.f + amt * (floorf(env * 15.f + .999f) / 15.f / env - 1.f);
}
static inline float lfsr15(uint32_t *l, int shortMode)
{
    const uint32_t fb = ((*l) ^ ((*l) >> (shortMode ? 6 : 1))) & 1u;
    *l = ((*l) >> 1) | (fb << 14);
    return (*l & 1u) ? 1.f : -1.f;
}

/* ---------------------------------------------------------------- SID 6581 / 8580
 * Three oscillators on 24-bit accumulators, the SID's waveforms from the accumulator's bits (triangle, saw, pulse, a
 * 23-bit noise register clocked by bit 19, the combined waveforms as the AND of their bits), hard sync and ring
 * modulation as the chip does them, and the chip's own multimode filter (two integrators). The 6581 differs from the
 * 8580 by its weaker combined waveforms, its filter's limited range and its distortion. 4x oversampled. */
static inline uint32_t sid_wave(int wave, uint32_t acc, uint32_t pw12, uint32_t ringMsb, uint32_t *noise, int m6581)
{
    const uint32_t saw = acc >> 20;
    const uint32_t x = ((acc ^ ringMsb) & 0x80000000u) ? ~(acc >> 19) : (acc >> 19);
    const uint32_t tri = x & 0xFFFu;
    const uint32_t pul = saw >= pw12 ? 0xFFFu : 0u;
    uint32_t v;
    switch (wave) {
    case 0: return tri;
    case 1: return saw;
    case 2: return pul;
    case 3: v = saw & tri; break;
    case 4: v = pul & tri; break;
    case 5: v = pul & saw; break;
    case 6: v = pul & saw & tri; break;
    default: return ((*noise >> 11) & 0xFF0u) | ((*noise >> 3) & 0xFu);
    }
    return m6581 ? (v & (v << 1)) & 0xFFFu : v;      /* the 6581's combined waveforms: the bits pull each other low */
}

static void sid_render(FamSt *s, const EngIn *in, float *out, int n, int m6581)
{
    const float *p = in->p;
    const int wave = zone(p[0], 8), fmode = zone(p[9], 5);
    const float ring = p[4], sync = p[5], det = p[8];
    const float i2 = (float)(zone(p[6], 25) - 12), i3 = (float)(zone(p[7], 25) - 12);
    const float f1 = in->freq, f2 = note_hz(in->note + i2 + det * .3f), f3 = note_hz(in->note + i3 - det * .3f);
    const float OS = 4.f;
    const uint32_t inc1 = (uint32_t)(clampe(f1 * (1.f + 3.f * sync), 0, 30000.f) * (PH_ONE / (SR * OS)));
    const uint32_t incM = (uint32_t)(clampe(f1, 0, 20000.f) * (PH_ONE / (SR * OS)));
    const uint32_t inc2 = (uint32_t)(clampe(f2, 0, 20000.f) * (PH_ONE / (SR * OS)));
    const uint32_t inc3 = (uint32_t)(clampe(f3, 0, 20000.f) * (PH_ONE / (SR * OS)));
    /* the filter: the 8580's cutoff runs 30 Hz .. 12 kHz evenly; the 6581's starts higher and bends */
    const float fc = m6581 ? 220.f + 9000.f * p[10] * p[10] : 30.f * exp2f(p[10] * 8.64f);
    const float g = 2.f * sinf(3.14159265f * clampe(fc, 20.f, 14000.f) / (SR * OS));
    const float q = 1.f / (.7f + p[11] * (m6581 ? 4.f : 6.f));
    int k, o;
    if (!s->lfsr[0]) s->lfsr[0] = 0x7FFFF8u;
    if (in->trig) { s->pwmPh = 0.f; }
    for (k = 0; k < n; k++) {
        float acc = 0.f, pwm;
        uint32_t pw12;
        s->pwmPh += (.1f * exp2f(p[3] * 6.64f)) / SR;
        s->pwmPh -= floorf(s->pwmPh);
        pwm = p[1] + p[2] * .45f * (4.f * fabsf(s->pwmPh - .5f) - 1.f);
        pw12 = (uint32_t)(clampe(.5f + .49f * (pwm * 2.f - 1.f) * .96f, .02f, .98f) * 4095.f);
        for (o = 0; o < 4; o++) {
            const uint32_t prevM = s->ph[3], prev1 = s->ph[0];
            uint32_t w1, w2, w3;
            float x, hp, bp, lp;
            s->ph[3] += incM;                         /* the sync master: the note itself */
            s->ph[0] += inc1;
            if (sync > .005f && s->ph[3] < prevM) s->ph[0] = 0;
            s->ph[1] += inc2;
            s->ph[2] += inc3;
            if ((~prev1 & s->ph[0]) & 0x08000000u) {  /* the noise register: clocked when bit 19 of 24 rises */
                const uint32_t b = ((s->lfsr[0] >> 22) ^ (s->lfsr[0] >> 17)) & 1u;
                s->lfsr[0] = ((s->lfsr[0] << 1) | b) & 0x7FFFFFu;
            }
            w1 = sid_wave(wave, s->ph[0], pw12, ring > .5f ? s->ph[2] : 0, &s->lfsr[0], m6581);
            w2 = sid_wave(wave == 7 ? 2 : wave, s->ph[1], pw12, 0, &s->lfsr[0], m6581);
            w3 = sid_wave(wave == 7 ? 0 : wave, s->ph[2], 4095u - pw12, 0, &s->lfsr[0], m6581);
            x = ((float)w1 - 2048.f) * (1.f / 2048.f);
            if (ring > .005f && ring <= .5f)          /* below half: the ring-modulated triangle mixed in */
                x += ring * 2.f * (((float)sid_wave(0, s->ph[0], pw12, s->ph[2], &s->lfsr[0], m6581) - 2048.f) / 2048.f - x);
            x = (x + .7f * ((float)w2 - 2048.f) / 2048.f + .7f * ((float)w3 - 2048.f) / 2048.f) * .42f;
            if (m6581) x = etanh(x * 1.5f + .06f) * .8f;   /* the 6581's output stage: asymmetric and soft */
            if (fmode) {
                hp = x - s->aux[1] - q * s->aux[0];
                bp = s->aux[0] + g * hp;
                lp = s->aux[1] + g * bp;
                if (m6581) bp = etanh(bp);
                s->aux[0] = bp; s->aux[1] = lp;
                x = fmode == 1 ? lp : fmode == 2 ? bp : fmode == 3 ? hp : lp + hp;
            }
            acc += x;
        }
        out[k] = acc * .25f * (m6581 ? 1.f : .85f);
    }
}

/* ---------------------------------------------------------------- POKEY
 * Four 8-bit dividers (or two 16-bit ones: RESOLUTION) on the 64 kHz, 15 kHz or 1.79 MHz clock, each tick sampling
 * the chip's polynomial counters as the distortion (MODE) says; the high-pass flip-flop of channel 1 clocked by a
 * partner divider. The chip's time is counted in its own clocks and each output sample is the mean over them. */
#define POKEY_CLK 1789773.f
static void pokey_render(FamSt *s, const EngIn *in, float *out, int n)
{
    const float *p = in->p;
    const int mode = zone(p[0], 8), stack = zone(p[2], 8), res16 = zone(p[4], 2), clk = zone(p[5], 3);
    const int nch = res16 ? 2 : 4;
    const float arp = chip_arp(&s->arp, zone(p[8], 8), p[9], stack, n, in->trig);
    const float trem = trem16(&s->tremPh, p[10], .4f, n);
    const float base = clk == 0 ? 28.f : clk == 1 ? 114.f : 1.f;
    const float polyRate = exp2f((p[6] - .5f) * 4.f);
    const float cps = POKEY_CLK / SR;
    float per[4], perHp;
    int c, k;
    for (c = 0; c < nch; c++) {
        const float f = note_hz(in->note + (arp != 0.f ? arp : chip_stack(stack, c)) + p[3] * .25f * ((float)c - (float)(nch - 1) * .5f));
        float N;
        if (res16) N = clampe(floorf(POKEY_CLK / (2.f * f) - 7.f + .5f), 0, 65535.f) + 7.f;
        else if (clk == 2) N = clampe(floorf(POKEY_CLK / (2.f * f) - 4.f + .5f), 0, 255.f) + 4.f;
        else N = (clampe(floorf(POKEY_CLK / (base * 2.f * f) - 1.f + .5f), 0, 255.f) + 1.f) * base;
        per[c] = N;
    }
    perHp = per[0] * (1.f + .002f + p[7] * .12f);
    if (in->trig && s->cnt[0] <= 0.f) for (c = 0; c < 4; c++) s->cnt[c] = per[c & (nch - 1)];
    for (k = 0; k < n; k++) {
        float mix = 0.f;
        for (c = 0; c < nch; c++) {
            float rem = cps, acc = 0.f, t = 0.f;
            const float lvl = c ? p[11] : 1.f;
            while (rem > 0.f) {
                const float step = s->cnt[c] < rem ? s->cnt[c] : rem;
                acc += (s->bit[c] ^ (c == 0 ? s->bit[5] : 0)) ? step : 0.f;
                s->cnt[c] -= step; rem -= step; t += step;
                if (s->cnt[c] <= 0.f) {
                    const uint32_t T = (uint32_t)((s->clock + (double)t) * (double)polyRate);
                    const int g5 = POLY5[T % 31u];
                    switch (mode) {
                    case 0: s->bit[c] ^= 1; break;
                    case 1: s->bit[c] = POLY4[T % 15u]; break;
                    case 2: if (g5) s->bit[c] ^= 1; break;
                    case 3: if (g5) s->bit[c] = POLY4[T % 15u]; break;
                    case 4: s->bit[c] = POLY9[T % 511u]; break;
                    case 5: { const uint32_t i = T % 131071u; s->bit[c] = (POLY17[i >> 3] >> (i & 7)) & 1; } break;
                    case 6: if (g5) { const uint32_t i = T % 131071u; s->bit[c] = (POLY17[i >> 3] >> (i & 7)) & 1; } break;
                    default: if (g5 && POLY5[(T * 3u) % 31u]) s->bit[c] ^= 1; break;
                    }
                    s->cnt[c] += per[c] < 1.f ? 1.f : per[c];
                }
            }
            mix += lvl * (acc / cps * 2.f - 1.f);
        }
        if (p[1] > .02f) {                             /* the high-pass: channel 1's output latched at the partner's rate */
            s->aux[2] -= cps;
            while (s->aux[2] <= 0.f) { s->bit[5] = s->bit[0]; s->aux[2] += perHp < 1.f ? 1.f : perHp; }
        } else s->bit[5] = 0;
        s->clock += (double)cps;
        if (s->clock > 4.0e9) s->clock -= 4.0e9;
        s->aux[0] += .0015f * (mix - s->aux[0]);       /* the output capacitor */
        out[k] = (mix - s->aux[0]) * trem * (nch == 4 ? .25f : .38f);
    }
}

/* ---------------------------------------------------------------- SAA1099
 * Three of the chip's six square channels (an 8-bit frequency and a 3-bit octave: f = 15625 * 2^octave / (511 - n)),
 * its noise generator and its envelope generator (16 steps, the envelope shapes of the chip), which here shapes every
 * channel. */
static float saa_hz(float f)
{
    int oct = 0;
    float n;
    if (f < 31.f) f = 31.f;
    while (oct < 7 && f * 256.f > 15625.f * (float)(1 << oct)) oct++;
    n = floorf(15625.f * (float)(1 << oct) / f + .5f);
    if (n < 256.f) n = 256.f;
    if (n > 511.f) n = 511.f;
    return 15625.f * (float)(1 << oct) / n;
}
static void saa_render(FamSt *s, const EngIn *in, float *out, int n)
{
    const float *p = in->p;
    const int mixer = zone(p[0], 3), stack = zone(p[2], 8), shape = zone(p[4], 8), nrate = zone(p[6], 4);
    const float arp = chip_arp(&s->arp, zone(p[8], 8), p[9], stack, n, in->trig);
    const float trem = trem16(&s->tremPh, p[11], .4f, n);
    const float erate = .5f * exp2f(p[5] * 12.f) / SR;
    const int os = (int)(p[7] * 2.99f);
    uint32_t inc[3];
    float dt[3], nInc;
    int c, k;
    for (c = 0; c < 3; c++) {
        const float f = saa_hz(note_hz(in->note + (arp != 0.f ? arp : chip_stack(stack, c)) + p[3] * .3f * (float)(c - 1) +
                                       (c == 1 ? 12.f * (float)os : c == 2 ? -12.f * (float)(os > 1) : 0.f)));
        inc[c] = ph_inc(f);
        dt[c] = (float)inc[c] / PH_ONE;
    }
    nInc = (nrate == 0 ? 31250.f : nrate == 1 ? 15625.f : nrate == 2 ? 7812.f : (float)inc[0] * SR / PH_ONE * 2.f) / SR;
    if (!s->lfsr[0]) s->lfsr[0] = 0x1FFFF;
    if (in->trig) s->envPh = 0.f;
    for (k = 0; k < n; k++) {
        float tone = 0.f, env = 1.f, x;
        for (c = 0; c < 3; c++) {
            s->ph[c] += inc[c];
            tone += (c == 1 ? p[10] : 1.f) * sq_blep(ph_unit(s->ph[c]), dt[c], .5f);
        }
        s->holdPh += nInc;
        while (s->holdPh >= 1.f) {
            const uint32_t b = ((s->lfsr[0] >> 17) ^ (s->lfsr[0] >> 10)) & 1u;
            s->lfsr[0] = ((s->lfsr[0] << 1) | b) & 0x3FFFFu;
            s->holdPh -= 1.f;
        }
        if (shape) {
            float e;
            s->envPh += erate;
            e = s->envPh;
            switch (shape) {
            case 1: e = 1.f - (e - floorf(e)); break;                                  /* SAW DOWN */
            case 2: e = e - floorf(e); break;                                         /* SAW UP */
            case 3: e = e - floorf(e); e = e < .5f ? e * 2.f : 2.f - e * 2.f; break;   /* TRIANGLE */
            case 4: e = e >= 1.f ? 0.f : 1.f - e; break;                               /* DECAY */
            case 5: e = e >= 1.f ? 1.f : e; break;                                     /* ATTACK */
            case 6: e = e - floorf(e); e = 1.f - e * e; break;                         /* REPEAT DECAY */
            default: e = e - floorf(e * .5f) * 2.f; e = e < 1.f ? 1.f - e : (e < 1.5f ? (e - 1.f) * 2.f : 1.f); break;
            }
            if (s->envPh > 1.0e6f) s->envPh -= 1.0e6f;
            env = floorf(e * 15.f + .5f) / 15.f;
        }
        x = mixer == 0 ? tone : mixer == 2 ? ((s->lfsr[0] & 1u) ? 3.f : -3.f) * p[1] :
            tone * (1.f - p[1] * .6f) + ((s->lfsr[0] & 1u) ? 1.8f : -1.8f) * p[1];
        out[k] = x * env * trem * .3f;
    }
}

/* ---------------------------------------------------------------- VIC-20
 * The VIC's voices: 7-bit dividers, f = clock / D / (128 - x) with D = 256 (BASS), 128 (ALTO), 64 (SOPRANO) and 32
 * (NOISE). A note outside a voice's range moves to the neighbouring voice. PERIOD STEP: the divider's resolution
 * (half way: the chip's 7 bits). */
static float vic_hz(float f, float clock, int voice, float step)
{
    float D = voice == 0 ? 256.f : voice == 1 ? 128.f : 64.f, nn;
    const float res = exp2f(floorf((step - .5f) * 8.f + .5f));        /* 1/16 .. 16 steps per register step */
    while (D > 32.f && clock / D / f < 8.f) D *= .5f;
    while (D < 512.f && clock / D / f > 128.f) D *= 2.f;
    nn = floorf(clock / D / f * res + .5f) / res;
    if (nn < 1.f) nn = 1.f;
    return clock / D / nn;
}
static void vic_render(FamSt *s, const EngIn *in, float *out, int n)
{
    const float *p = in->p;
    const int voice = zone(p[0], 4), stack = zone(p[1], 8);
    const float clock = zone(p[5], 2) ? 1022727.f : 1108405.f;
    const float arp = chip_arp(&s->arp, zone(p[7], 8), p[8], stack, n, in->trig);
    const float trem = trem16(&s->tremPh, p[9], p[10], n);
    const float vs = volsteps(in->env, p[6]);
    uint32_t inc[4];
    float dt[4];
    int c, k;
    for (c = 0; c < 3; c++) {
        const float f = vic_hz(note_hz(in->note + (arp != 0.f ? arp : chip_stack(stack, c)) + p[2] * .3f * (float)(c - 1)),
                               clock, voice == 3 ? 2 : voice, p[4]);
        inc[c] = ph_inc(f);
        dt[c] = (float)inc[c] / PH_ONE;
    }
    inc[3] = ph_inc(vic_hz(in->freq * .5f, clock, 0, p[4]));
    dt[3] = (float)inc[3] / PH_ONE;
    if (!s->lfsr[0]) s->lfsr[0] = 0x7FFF;
    for (k = 0; k < n; k++) {
        float tone = 0.f, nz;
        for (c = 0; c < 3; c++) { s->ph[c] += inc[c]; tone += sq_blep(ph_unit(s->ph[c]), dt[c], .5f); }
        s->ph[3] += inc[3];
        tone = tone * .5f + p[11] * sq_blep(ph_unit(s->ph[3]), dt[3], .5f);
        s->ph[4] += inc[0] << 2;                       /* the noise voice: its register clocked four times faster */
        if (s->ph[4] < (inc[0] << 2)) s->hold = lfsr15(&s->lfsr[0], 0);
        nz = s->hold;
        out[k] = (voice == 3 ? nz * (.6f + .4f * p[3]) + tone * .0f : tone * (1.f - p[3] * .5f) + nz * p[3]) * vs * trem * .36f;
    }
}

/* ---------------------------------------------------------------- the wave machines: Paula, the STe's DMA, the 6-bit DAC */
static inline float wb_morph(int a, int b, float m, float t) { const float x = wb_at(a, t); return x + m * (wb_at(b, t) - x); }

/* Paula: four 8-bit channels, each reading a short sample at an integer period of the 3.55 MHz clock (so the pitch
 * moves in the Amiga's steps, coarser the shorter the sample: LENGTH), no interpolation; a channel can modulate the
 * next one's volume (AM) or period (FM), as Paula's attach bits do. */
static void paula_render(FamSt *s, const EngIn *in, float *out, int n)
{
    const float *p = in->p;
    const int wa = zone(p[0], 16), wbk = zone(p[1], 16), len = 8 << zone(p[3], 5), mod = zone(p[5], 4), stack = zone(p[8], 8);
    const float bits = 2.f + 6.f * p[4];
    const float arp = chip_arp(&s->arp, zone(p[10], 8), p[11], stack, n, in->trig);
    const float ratio = exp2f(floorf((p[7] - .5f) * 48.f + .5f) / 12.f);
    const int nch = mod ? 2 : 4;
    uint32_t inc[4], incM;
    int c, k;
    for (c = 0; c < nch; c++) {
        const float f = note_hz(in->note + (arp != 0.f ? arp : chip_stack(stack, c)) + p[9] * .25f * ((float)c - (float)(nch - 1) * .5f));
        float per = floorf(3546895.f / (f * (float)len) + .5f);
        if (per < 124.f) per = 124.f;                  /* Paula's fastest period */
        inc[c] = ph_inc(3546895.f / (per * (float)len));
    }
    incM = ph_inc(clampe(in->freq * ratio, 0, 12000.f));
    for (k = 0; k < n; k++) {
        float mix = 0.f, m = 0.f, am = 1.f;
        if (mod) {
            s->ph[4] += incM;
            m = floorf(wb_at(wbk, floorf(ph_unit(s->ph[4]) * 32.f) / 32.f) * 127.f) / 127.f;
            if (mod & 1) am = floorf((1.f - p[6] * (.5f - .5f * m)) * 64.f) / 64.f;     /* the 6-bit volume */
        }
        for (c = 0; c < nch; c++) {
            float t, x;
            s->ph[c] += (mod & 2) ? (uint32_t)((float)inc[c] * (1.f + p[6] * .9f * m)) : inc[c];
            t = floorf(ph_unit(s->ph[c]) * (float)len) / (float)len;
            x = mod ? wb_at(wa, t) : wb_morph(wa, wbk, p[2], t);
            mix += qbits(x, bits > 8.f ? 8.f : bits);
        }
        out[k] = mix * am * (nch == 4 ? .5f : .8f);
    }
}

/* the STe: software-mixed voices played through the 8-bit DMA sound at one of its four rates (6.25, 12.5, 25, 50 kHz) */
static void ste_render(FamSt *s, const EngIn *in, float *out, int n)
{
    const float *p = in->p;
    const int wa = zone(p[0], 16), wbk = zone(p[1], 16), stack = zone(p[6], 8), lin = zone(p[5], 2);
    const float rate = 6258.f * (float)(1 << zone(p[3], 4));
    const float bits = 2.f + 6.f * p[4];
    const float arp = chip_arp(&s->arp, zone(p[8], 8), p[9], stack, n, in->trig);
    const float trem = trem16(&s->tremPh, p[10], p[11], n);
    const float step = rate / SR;
    uint32_t inc[4];
    int c, k;
    for (c = 0; c < 4; c++)
        inc[c] = (uint32_t)(clampe(note_hz(in->note + (arp != 0.f ? arp : chip_stack(stack, c)) + p[7] * .25f * ((float)c - 1.5f)),
                                    0, rate * .5f) * (PH_ONE / rate));
    for (k = 0; k < n; k++) {
        s->holdPh += step;
        while (s->holdPh >= 1.f) {                     /* one DMA sample */
            float mix = 0.f;
            for (c = 0; c < 4; c++) { s->ph[c] += inc[c]; mix += wb_morph(wa, wbk, p[2], ph_unit(s->ph[c])); }
            s->hold2 = s->hold;
            s->hold = qbits(mix * .25f, bits > 8.f ? 8.f : bits);
            s->holdPh -= 1.f;
        }
        out[k] = (lin ? s->hold2 + (s->hold - s->hold2) * s->holdPh : s->hold) * trem * 2.f;
    }
}

/* the 6-bit DAC of the CoCo and the Dragon: the CPU writes every sample, so the sample rate is the program's loop */
static void dac6_render(FamSt *s, const EngIn *in, float *out, int n)
{
    const float *p = in->p;
    const int wa = zone(p[0], 16), wbk = zone(p[1], 16), stack = zone(p[5], 8);
    const float rate = 2000.f * exp2f(p[3] * 4.4627f);
    const float bits = 1.f + 5.f * p[4];
    const float arp = chip_arp(&s->arp, zone(p[7], 8), p[8], stack, n, in->trig);
    const float trem = trem16(&s->tremPh, p[10], p[11], n);
    uint32_t inc[3];
    int c, k;
    for (c = 0; c < 3; c++)
        inc[c] = ph_inc(note_hz(in->note + (arp != 0.f ? arp : chip_stack(stack, c)) + p[6] * .25f * (float)(c - 1)));
    if (!s->lfsr[0]) s->lfsr[0] = 0x7FFF;
    for (k = 0; k < n; k++) {
        float mix = 0.f;
        for (c = 0; c < 3; c++) { s->ph[c] += inc[c]; mix += wb_morph(wa, wbk, p[2], ph_unit(s->ph[c])); }
        mix *= .34f;
        s->holdPh += rate / SR;
        if (s->holdPh >= 1.f) {
            s->holdPh -= floorf(s->holdPh);
            if (p[9] > .005f) mix += p[9] * (lfsr15(&s->lfsr[0], 0) - mix) * .8f;
            s->hold = qbits(clampe(mix, -1, 1), bits > 6.f ? 6.f : bits);
        }
        out[k] = s->hold * trem * .85f;
    }
}

/* ---------------------------------------------------------------- the 1-bit beeper
 * One output bit. 1 CHANNEL: a pulse. TRITONE: three pulse channels sharing the bit (it is high while any channel's
 * pulse is). PHASER: two channels XORed. SQUEEKER: four channels counted, the bit set above a threshold. OCTODE: eight
 * very narrow pulses. LOOP RATE: the engine's loop, which is when the bit can change. */
static void beeper_render(FamSt *s, const EngIn *in, float *out, int n)
{
    const float *p = in->p;
    const int mode = zone(p[0], 5), stack = zone(p[4], 8);
    const int nch = mode == 0 ? 1 : mode == 1 ? 3 : mode == 2 ? 2 : mode == 3 ? 4 : 8;
    const float arp = chip_arp(&s->arp, zone(p[5], 8), p[6], stack, n, in->trig);
    const float rate = 3500.f * exp2f(p[8] * 4.66f);          /* 3.5 kHz .. 88 kHz */
    uint32_t inc[8], w;
    float width;
    int c, k, o;
    if (in->trig) { s->aux[0] = 1.f; s->pwmPh = 0.f; }
    for (c = 0; c < nch; c++) {
        const float semi = arp != 0.f ? arp : chip_stack(stack, c) + (c >= 4 ? 12.f : 0.f);
        const float drum = p[11] * 36.f * s->aux[0];
        inc[c] = (uint32_t)(clampe(note_hz(in->note + semi + drum + p[3] * .35f * ((float)c - (float)(nch - 1) * .5f) +
                                           (mode == 2 && c ? .02f + p[3] * .2f : 0.f)), 0, 20000.f) * (PH_ONE / (SR * 2.f)));
    }
    if (!s->lfsr[0]) s->lfsr[0] = 0x7FFF;
    for (k = 0; k < n; k++) {
        float acc = 0.f;
        s->pwmPh += (.2f + p[2] * 8.f) / SR;
        s->pwmPh -= floorf(s->pwmPh);
        width = clampe(p[1] * (mode == 0 || mode == 2 ? .96f : mode == 4 ? .12f : .4f) *
                       (1.f - p[2] * (.5f - .5f * esinf(s->pwmPh)) * .9f), .01f, .97f);
        w = (uint32_t)(width * PH_ONE);
        s->aux[0] *= .9992f;
        for (o = 0; o < 2; o++) {
            int cnt = 0, bit;
            for (c = 0; c < nch; c++) {
                s->ph[c] += inc[c];
                if (s->ph[c] + (c == 1 && mode == 2 ? (uint32_t)(p[10] * PH_ONE) : 0u) < w) cnt++;
            }
            bit = mode == 2 ? (cnt & 1) : mode == 3 ? cnt >= 1 + (int)(p[10] * 2.99f) : cnt > 0;
            s->holdPh += rate / (SR * 2.f);
            if (s->holdPh >= 1.f) {
                s->holdPh -= floorf(s->holdPh);
                if (p[7] > .005f && frand(&s->rnd) < p[7] * p[7] * .5f) bit ^= 1;
                if (p[11] > .005f && s->aux[0] > .3f && frand(&s->rnd) < p[11] * s->aux[0] * .4f) bit ^= 1;
                s->hold = bit ? 1.f : -1.f;
            }
            acc += s->hold;
        }
        s->aux[1] += .002f * (acc * .5f - s->aux[1]);  /* the speaker passes no DC */
        out[k] = (acc * .5f - s->aux[1]) * .5f + (in->trig && k == 0 ? p[9] : 0.f);
    }
}

/* ---------------------------------------------------------------- NES 2A03
 * PULSE: an 11-bit timer (f = 1.79 MHz / 16 / (t + 1)) and the four duties, a second pulse channel (DETUNE), the sweep
 * unit. TRIANGLE: the 32-step 4-bit triangle (f = clock / 32 / (t + 1)). NOISE: the 15-bit register at one of its 16
 * periods (the nearest to the note), long or short (93 steps). */
static const uint16_t NES_NOISE[16] = {4, 8, 16, 32, 64, 96, 128, 160, 202, 254, 380, 508, 762, 1016, 2034, 4068};
static const float DUTY4[4] = {.125f, .25f, .5f, .75f};
static void nes_render(FamSt *s, const EngIn *in, float *out, int n)
{
    const float *p = in->p;
    const int chan = zone(p[0], 4), stack = zone(p[8], 8);
    const float arp = chip_arp(&s->arp, zone(p[5], 8), p[6], stack, n, in->trig);
    const float trem = trem16(&s->tremPh, p[10], p[11], n);
    const float vs = volsteps(in->env, p[7]);
    float f[3], duty;
    uint32_t inc[3];
    float dt[3];
    int c, k;
    if (in->trig) { s->aux[0] = 0.f; s->pwmPh = 0.f; }
    s->aux[0] = clampe(s->aux[0] + (p[4] - .5f) * fabsf(p[4] - .5f) * 96.f * (float)n / SR * 4.f, -36.f, 36.f);
    s->pwmPh += (1.f + p[2] * 20.f) * (float)n / SR;
    s->pwmPh -= floorf(s->pwmPh);
    duty = DUTY4[(zone(p[1], 4) + (p[2] > .02f ? (int)(s->pwmPh * 4.f) : 0)) & 3];
    for (c = 0; c < 3; c++) {
        const float want = note_hz(in->note + s->aux[0] + (arp != 0.f ? arp : chip_stack(stack, c)) +
                                   (c == 1 ? p[3] * .5f : 0.f) + p[9] * .25f * (float)(c - 1));
        const float div = c == 2 || chan == 1 ? 32.f : 16.f;
        float t = floorf(1789773.f / (div * want) - 1.f + .5f);
        if (t < 8.f) t = 8.f;
        if (t > 2047.f) t = 2047.f;
        f[c] = 1789773.f / (div * (t + 1.f));
        inc[c] = ph_inc(f[c]);
        dt[c] = (float)inc[c] / PH_ONE;
    }
    if (!s->lfsr[0]) s->lfsr[0] = 1;
    for (k = 0; k < n; k++) {
        float x;
        if (chan == 0) {
            const float two = p[3] > .005f || stack ? 1.f : 0.f;
            s->ph[0] += inc[0]; s->ph[1] += inc[1]; s->ph[2] += inc[2];
            x = sq_blep(ph_unit(s->ph[0]), dt[0], duty) + two * sq_blep(ph_unit(s->ph[1]), dt[1], duty);
            if (stack) x += floorf((1.f - fabsf(2.f * ph_unit(s->ph[2]) - 1.f)) * 15.f + .5f) / 7.5f - 1.f;
            x *= two > 0.f ? (stack ? .4f : .55f) : .8f;
        } else if (chan == 1) {
            s->ph[0] += inc[0];
            x = floorf((1.f - fabsf(2.f * ph_unit(s->ph[0]) - 1.f)) * 15.f + .5f) / 7.5f - 1.f;
        } else {
            int idx = 15 - (int)clampe((in->note + s->aux[0] - 24.f) / 5.f, 0, 15.f);
            s->holdPh += 1789773.f / (float)NES_NOISE[idx] / SR;
            while (s->holdPh >= 1.f) { s->hold = lfsr15(&s->lfsr[0], chan == 3); s->holdPh -= 1.f; }
            x = s->hold * .8f;
        }
        out[k] = x * vs * trem * .6f;
    }
}

/* ---------------------------------------------------------------- Game Boy
 * PULSE (f = 131072 / (2048 - x), four duties), WAVE (32 four-bit samples from the wave bank, f = 65536 / (2048 - x)),
 * NOISE (the 15- or 7-bit register on its clock divider). */
static void gb_render(FamSt *s, const EngIn *in, float *out, int n)
{
    const float *p = in->p;
    const int chan = zone(p[0], 3), wave = zone(p[2], 16), stack = zone(p[8], 8), w7 = zone(p[3], 2);
    const float arp = chip_arp(&s->arp, zone(p[10], 8), p[11], stack, n, in->trig);
    const float vs = volsteps(in->env, p[6]);
    float duty;
    uint32_t inc[3];
    float dt[3];
    int c, k;
    if (in->trig) { s->aux[0] = 0.f; s->pwmPh = 0.f; }
    s->aux[0] = clampe(s->aux[0] + (p[7] - .5f) * fabsf(p[7] - .5f) * 96.f * (float)n / SR * 4.f, -36.f, 36.f);
    s->pwmPh += (1.f + p[5] * 20.f) * (float)n / SR;
    s->pwmPh -= floorf(s->pwmPh);
    duty = DUTY4[(zone(p[1], 4) + (p[5] > .02f ? (int)(s->pwmPh * 4.f) : 0)) & 3];
    for (c = 0; c < 3; c++) {
        const float want = note_hz(in->note + s->aux[0] + (arp != 0.f ? arp : chip_stack(stack, c)) + p[9] * .25f * (float)(c - 1));
        const float base = chan == 1 ? 65536.f : 131072.f;
        float x = floorf(2048.f - base / want + .5f);
        if (x < 0.f) x = 0.f;
        if (x > 2040.f) x = 2040.f;
        inc[c] = ph_inc(base / (2048.f - x));
        dt[c] = (float)inc[c] / PH_ONE;
    }
    if (!s->lfsr[0]) s->lfsr[0] = 0x7FFF;
    for (k = 0; k < n; k++) {
        float x = 0.f;
        const int nv = stack ? 3 : 1;
        if (chan == 2) {
            s->holdPh += 524288.f * exp2f(-(1.f - p[4]) * 9.f + (in->note - 60.f) / 12.f) / SR;
            while (s->holdPh >= 1.f) {
                const uint32_t b = (s->lfsr[0] ^ (s->lfsr[0] >> 1)) & 1u;
                s->lfsr[0] = (s->lfsr[0] >> 1) | (b << 14);
                if (w7) s->lfsr[0] = (s->lfsr[0] & ~0x40u) | (b << 6);
                s->hold = (s->lfsr[0] & 1u) ? -1.f : 1.f;
                s->holdPh -= 1.f;
            }
            x = s->hold * .8f;
        } else {
            for (c = 0; c < nv; c++) {
                s->ph[c] += inc[c];
                if (chan == 0) x += sq_blep(ph_unit(s->ph[c]), dt[c], duty);
                else x += floorf(wb_at(wave, floorf(ph_unit(s->ph[c]) * 32.f) / 32.f) * 7.5f + .5f) / 7.5f;
            }
            x *= nv == 3 ? .4f : .8f;
        }
        out[k] = x * vs * .7f;
    }
}

/* ---------------------------------------------------------------- dispatch */
void fam_render(int type, FamSt *s, const EngIn *in, float *out, int n)
{
    if (!s->rnd) s->rnd = 0x2545F491u;
    switch (type) {
    case ENG_SID6581: sid_render(s, in, out, n, 1); break;
    case ENG_SID8580: sid_render(s, in, out, n, 0); break;
    case ENG_POKEY: pokey_render(s, in, out, n); break;
    case ENG_SAA: saa_render(s, in, out, n); break;
    case ENG_VIC: vic_render(s, in, out, n); break;
    case ENG_PAULA: paula_render(s, in, out, n); break;
    case ENG_STE: ste_render(s, in, out, n); break;
    case ENG_DAC6: dac6_render(s, in, out, n); break;
    case ENG_BEEPER: beeper_render(s, in, out, n); break;
    case ENG_NES: nes_render(s, in, out, n); break;
    case ENG_GB: gb_render(s, in, out, n); break;
    default: memset(out, 0, sizeof(float) * (size_t)n); break;
    }
}
