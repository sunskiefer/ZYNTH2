// ZYNTH2 -- the voices that run on a chip core: AY / AY BUZZ / TURBO AY (emu2149), SN76489 (emu76489), SCC (emu2212),
// OPLL and VRC7 (emu2413), Y8950, OPL2, OPL3, OPN2 and OPM (ymfm). Each voice programs its chip through the chip's own
// registers, as a tracker or a sound driver would: the note as the chip's period or F-number (so the pitch moves in
// the chip's own steps), the patch from the voice's controls. One bank of cores per engine slot, made once (mi_new);
// nothing is allocated while playing.
//
// The FM chips are clocked so that their own sample rate is 44.1 kHz (an OPL makes a sample every 72 clocks: 3.1752
// MHz), and the F-numbers are worked out for that clock: the same tuning, no resampling.
#include <new>
#include <stdlib.h>
#include <string.h>
#include "eng_dsp.h"
#include "emu2149.h"
#include "emu76489.h"
#include "emu2212.h"
#include "emu2413.h"
#include "ymfm_opl.h"
#include "ymfm_opn.h"
#include "ymfm_opm.h"

namespace {

struct Intf : ymfm::ymfm_interface {};

struct Bank {
    PSG *psg[3];
    SNG *sng;
    SCC *scc;
    OPLL *opll;
    Intf intf;
    ymfm::ym3812 opl2;
    ymfm::y8950 y8950;
    ymfm::ymf262 opl3;
    ymfm::ym2612 opn2;
    ymfm::ym2151 opm;
    Bank() : opl2(intf), y8950(intf), opl3(intf), opn2(intf), opm(intf) {}
};

const uint32_t AY_CLK[5] = {1000000u, 1500000u, 1773400u, 2000000u, 3546800u};
const float FM_RATE = 44100.f;       // every FM chip's own sample rate here

inline float note_hz(float note) { return 440.f * exp2f((note - 69.f) * (1.f / 12.f)); }
inline int iround(float x) { return (int)floorf(x + .5f); }
inline int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

// a register written only when its value changes (slot: an index into CoreSt.last)
inline bool chg(CoreSt *st, int slot, int v)
{
    if (st->last[slot] == (uint8_t)v) return false;
    st->last[slot] = (uint8_t)v;
    return true;
}

float trem16(float *ph, float depth, float rate, int n)
{
    if (depth < .005f) return 1.f;
    *ph += (1.f + rate * 15.f) * (float)n / SR;
    *ph -= floorf(*ph);
    return floorf((1.f - depth * (.5f - .5f * esinf(*ph))) * 15.f + .5f) / 15.f;
}

inline float dcblock(CoreSt *st, float x)
{
    st->dc += .002f * (x - st->dc);
    return x - st->dc;
}

// ---------------------------------------------------------------- AY-3-8910 / YM2149
void ay_setup(PSG *g, CoreSt *st, int slot, int clk, int dac)
{
    if (chg(st, slot, clk * 2 + dac + 1)) {
        PSG_setClock(g, AY_CLK[clk]);
        PSG_setRate(g, 44100);
        PSG_setVolumeMode(g, dac ? 1 : 2);
    }
}
inline void ay_w(PSG *g, CoreSt *st, int slot, int reg, int v) { if (chg(st, slot, v)) PSG_writeReg(g, (uint32_t)reg, (uint32_t)v); }
inline void ay_tone(PSG *g, CoreSt *st, int slot, int ch, uint32_t clk, float hz)
{
    const int per = clampi(iround((float)clk / (16.f * hz)), 1, 4095);
    if (st->lastPer[slot] != per) {
        st->lastPer[slot] = per;
        PSG_writeReg(g, (uint32_t)(ch * 2), (uint32_t)(per & 255));
        PSG_writeReg(g, (uint32_t)(ch * 2 + 1), (uint32_t)(per >> 8));
    }
}

void ay_render(Bank *b, CoreSt *st, const EngIn *in, float *out, int n)
{
    const float *p = in->p;
    PSG *g = b->psg[0];
    const int mixer = zone(p[0], 3), stack = zone(p[2], 8), clk = zone(p[6], 5), dac = zone(p[7], 2);
    const float arp = chip_arp(&st->arp, zone(p[4], 8), p[5], stack, n, in->trig);
    const float trem = trem16(&st->tremPh, p[10], p[11], n);
    ay_setup(g, st, 0, clk, dac);
    for (int c = 0; c < 3; c++) {
        ay_tone(g, st, c, c, AY_CLK[clk], note_hz(in->note + (arp != 0.f ? arp : chip_stack(stack, c)) + p[3] * .3f * (float)(c - 1)));
        ay_w(g, st, 1 + c, 8 + c, iround((c == 0 ? 1.f : c == 1 ? p[8] : p[9]) * trem * 15.f));
    }
    ay_w(g, st, 4, 6, 31 - iround(p[1] * 30.f));
    ay_w(g, st, 5, 7, mixer == 0 ? 0x38 : mixer == 1 ? 0x00 : 0x07);
    for (int k = 0; k < n; k++) out[k] = dcblock(st, (float)PSG_calc(g) * (1.f / 9000.f));
}

// AY BUZZ: the hardware envelope as the oscillator (its period set from the note), a tone channel beside it and noise
void aybuzz_render(Bank *b, CoreSt *st, const EngIn *in, float *out, int n)
{
    static const uint8_t SHAPE[6] = {8, 12, 10, 14, 9, 13};
    static const float RATIO[6] = {0.f, -12.f, -24.f, 12.f, 7.02f, 3.86f};
    const float *p = in->p;
    PSG *g = b->psg[0];
    const int shape = zone(p[0], 6), clk = zone(p[6], 5), dac = zone(p[7], 2);
    const float mult = shape == 2 || shape == 3 ? 512.f : 256.f;
    float lfo, fe;
    ay_setup(g, st, 0, clk, dac);
    st->lfoPh += (.2f * exp2f(p[10] * 6.f)) * (float)n / SR;
    st->lfoPh -= floorf(st->lfoPh);
    lfo = p[9] * esinf(st->lfoPh);
    fe = shape >= 4 ? .5f * exp2f(p[10] * 6.64f)
                    : note_hz(in->note + (p[5] - .5f) * 2.f + lfo - 12.f * (float)(int)(p[11] * 3.99f));
    {
        const int ep = clampi(iround((float)AY_CLK[clk] / (mult * fe)), 1, 65535);
        if (st->lastPer[3] != ep) {
            st->lastPer[3] = ep;
            PSG_writeReg(g, 11, (uint32_t)(ep & 255));
            PSG_writeReg(g, 12, (uint32_t)(ep >> 8));
        }
    }
    if (in->trig || chg(st, 6, shape + 1)) { st->last[6] = (uint8_t)(shape + 1); PSG_writeReg(g, 13, SHAPE[shape]); }
    ay_tone(g, st, 1, 1, AY_CLK[clk], note_hz(in->note + RATIO[zone(p[2], 6)] + floorf((p[8] - .5f) * 24.f + .5f)));
    ay_tone(g, st, 0, 0, AY_CLK[clk], 30.f);                     // (A's unused tone kept low: the core mutes a channel whose tone is above its range)
    ay_w(g, st, 1, 8, 0x10);                                     // A: the envelope, its tone off
    ay_w(g, st, 2, 9, iround(p[1] * 15.f));                      // B: the tone
    ay_w(g, st, 3, 10, iround(p[3] * 15.f));                     // C: the noise
    ay_w(g, st, 4, 6, 31 - iround(p[4] * 30.f));
    ay_w(g, st, 5, 7, 0x1D);
    for (int k = 0; k < n; k++) out[k] = dcblock(st, (float)PSG_calc(g) * (1.f / 7000.f));
}

// TURBO AY: one, two or three chips (TurboSound, the Next), up to nine voices on one note
void turbo_render(Bank *b, CoreSt *st, const EngIn *in, float *out, int n)
{
    const float *p = in->p;
    const int chips = zone(p[0], 3) + 1, stack = zone(p[2], 8), mixer = zone(p[3], 3), clk = zone(p[8], 5), dac = zone(p[9], 2);
    const float arp = chip_arp(&st->arp, zone(p[6], 8), p[7], stack, n, in->trig);
    const float trem = trem16(&st->tremPh, p[10], p[11], n);
    for (int ci = 0; ci < chips; ci++) {
        PSG *g = b->psg[ci];
        ay_setup(g, st, 30 + ci, clk, dac);
        for (int c = 0; c < 3; c++) {
            ay_tone(g, st, ci * 3 + c, c, AY_CLK[clk],
                    note_hz(in->note + (arp != 0.f ? arp : chip_stack(stack, c)) + p[1] * .3f * (float)(c - 1) +
                            p[5] * .35f * ((float)ci - (float)(chips - 1) * .5f)));
            ay_w(g, st, ci * 6 + c, 8 + c, iround(trem * 15.f));
        }
        ay_w(g, st, ci * 6 + 3, 6, clampi(31 - iround(p[4] * 30.f) + ci * 3, 1, 31));
        ay_w(g, st, ci * 6 + 4, 7, mixer == 0 ? 0x38 : mixer == 1 ? 0x00 : 0x07);
    }
    for (int k = 0; k < n; k++) {
        int s = 0;
        for (int ci = 0; ci < chips; ci++) s += PSG_calc(b->psg[ci]);
        out[k] = dcblock(st, (float)s * (1.f / 9000.f) / (chips == 1 ? 1.f : chips == 2 ? 2.f : 3.2f));
    }
}

// ---------------------------------------------------------------- SN76489
void sn_render(Bank *b, CoreSt *st, const EngIn *in, float *out, int n)
{
    static const uint32_t CLK[3] = {3579545u, 4000000u, 2000000u};
    const float *p = in->p;
    SNG *g = b->sng;
    const int nmode = zone(p[0], 2), nrate = zone(p[1], 4), stack = zone(p[4], 8), clk = zone(p[7], 3);
    const bool buzz = p[8] > .02f;
    const float arp = chip_arp(&st->arp, zone(p[5], 8), p[6], stack, n, in->trig);
    const float trem = trem16(&st->tremPh, p[9], p[10], n);
    if (chg(st, 0, clk + 1)) { g->clk = CLK[clk]; SNG_set_rate(g, 44100); }
    for (int c = 0; c < 3; c++) {
        float hz = note_hz(in->note + (arp != 0.f ? arp : chip_stack(stack, c)) + p[3] * .3f * (float)(c - 1));
        if (c == 2 && buzz) hz = in->freq * 15.f;                // the periodic noise repeats every 15 shifts of tone 3
        {
            const int per = clampi(iround((float)CLK[clk] / (32.f * hz)), 1, 1023);
            if (st->lastPer[c] != per) {
                st->lastPer[c] = per;
                SNG_writeIO(g, (uint32_t)(0x80 | (c << 5) | (per & 15)));
                SNG_writeIO(g, (uint32_t)((per >> 4) & 0x3F));
            }
        }
        {
            const float lvl = c == 2 ? (buzz ? 0.f : p[11]) : 1.f;
            const int att = 15 - iround(lvl * trem * 15.f);
            if (chg(st, 1 + c, att + 1)) SNG_writeIO(g, (uint32_t)(0x90 | (c << 5) | att));
        }
    }
    {
        const int ctl = buzz ? 3 : (nmode << 2) | nrate;
        const int att = 15 - iround((buzz ? p[8] : p[2]) * 15.f);
        if (chg(st, 5, ctl + 1)) SNG_writeIO(g, (uint32_t)(0xE0 | ctl));
        if (chg(st, 6, att + 1)) SNG_writeIO(g, (uint32_t)(0xF0 | att));
    }
    for (int k = 0; k < n; k++) out[k] = dcblock(st, (float)SNG_calc(g) * (1.f / 12000.f));
}

// ---------------------------------------------------------------- Konami SCC+ : five channels of 32-byte waves
void scc_render(Bank *b, CoreSt *st, const EngIn *in, float *out, int n)
{
    const float *p = in->p;
    SCC *g = b->scc;
    const int wa = zone(p[0], 16), wbk = zone(p[1], 16), stack = zone(p[3], 8);
    const float arp = chip_arp(&st->arp, zone(p[9], 8), p[10], stack, n, in->trig);
    const int q[6] = {wa, wbk, iround(p[2] * 63.f), iround(p[5] * 31.f), iround(p[6] * 31.f), iround(p[7] * 31.f) * 32 + iround(p[8] * 31.f)};
    bool wave = false;
    if (!st->init) { st->init = 1; SCC_writeReg(g, 0xE0, 1); SCC_writeReg(g, 0xE1, 0x1F); wave = true; }
    for (int i = 0; i < 6; i++) if (st->lastPer[i + 3] != q[i]) { st->lastPer[i + 3] = q[i]; wave = true; }
    if (wave) {
        float w[32];
        const float m = (float)q[2] / 63.f, bits = 2.f + 6.f * (float)q[3] / 31.f, sm = (float)q[4] / 31.f;
        const float fold = (float)(q[5] / 32) / 31.f, k = .5f - ((float)(q[5] % 32) / 31.f) * .45f;
        const float qd = exp2f(bits - 1.f);
        for (int i = 0; i < 32; i++) {
            float t = (float)i / 32.f, x;
            t = t < k ? t * .5f / k : .5f + (t - k) * .5f / (1.f - k);
            x = ENG_WB[wa][(int)(t * WB_LEN) & (WB_LEN - 1)];
            x += m * (ENG_WB[wbk][(int)(t * WB_LEN) & (WB_LEN - 1)] - x);
            if (fold > .01f) { x *= 1.f + 4.f * fold; x = fabsf(fmodf(fabsf(x - 1.f), 4.f) - 2.f) - 1.f; }
            w[i] = x;
        }
        for (int i = 0; i < 32; i++) {
            float x = w[i] + sm * .5f * ((w[(i + 31) & 31] + w[(i + 1) & 31]) * .5f - w[i]) * 2.f * .66f;
            x = floorf(x * qd + .5f) / qd;
            const int v = clampi(iround(x * 127.f), -128, 127);
            for (int c = 0; c < 5; c++) SCC_writeReg(g, (uint32_t)(c * 32 + i), (uint32_t)(v & 255));
        }
    }
    for (int c = 0; c < 5; c++) {
        const float hz = note_hz(in->note + (arp != 0.f ? arp : chip_stack(stack, c) + (c == 4 ? 12.f : 0.f)) + p[4] * .25f * (float)(c - 2));
        const int per = clampi(iround(3579545.f / (32.f * hz)) - 1, 1, 4095);
        if (c > 2 ? st->last[10 + c] != (uint8_t)(per ^ (per >> 8)) || st->last[20 + c] != (uint8_t)(per >> 4) : st->lastPer[c] != per) {
            if (c <= 2) st->lastPer[c] = per;
            else { st->last[10 + c] = (uint8_t)(per ^ (per >> 8)); st->last[20 + c] = (uint8_t)(per >> 4); }
            SCC_writeReg(g, (uint32_t)(0xC0 + c * 2), (uint32_t)(per & 255));
            SCC_writeReg(g, (uint32_t)(0xC1 + c * 2), (uint32_t)(per >> 8));
        }
        {
            const int vol = c == 0 ? 15 : iround(p[11] * 15.f);
            if (chg(st, 1 + c, vol + 1)) SCC_writeReg(g, (uint32_t)(0xD0 + c), (uint32_t)vol);
        }
    }
    for (int k = 0; k < n; k++) out[k] = (float)SCC_calc(g) * (1.f / 6000.f);
}

// ---------------------------------------------------------------- the FM chips: shared arithmetic
inline bool fm_key(CoreSt *st, const EngIn *in) { return in->gate || in->env > .01f; }
inline int rate_atk(float p, int max) { return max - iround(p * (float)(max - 3)); }      // ATTACK as a time
inline int rate_dec(float p, int max) { return max - 1 - iround(p * (float)(max - 3)); }  // DECAY as a time

// an OPL-family F-number: f = fnum * rate / 2^(bits - block)
inline void fnum_of(float hz, int bits, int top, int *fnum, int *block)
{
    int b = 0;
    float f = hz * (float)(1u << bits) / FM_RATE;
    while (b < 7 && f > (float)top) { f *= .5f; b++; }
    *fnum = clampi(iround(f), 1, top);
    *block = b;
}

// ---- OPLL / VRC7 (emu2413): channel 1, the USER patch from the controls or one of the chip's fifteen
void opll_render(Bank *b, CoreSt *st, const EngIn *in, float *out, int n, int vrc7)
{
    const float *p = in->p;
    OPLL *g = b->opll;
    const int lfo = zone(p[10], 4);
    int fnum, block;
    const bool key = fm_key(st, in);
    if (!st->init) { st->init = 1; OPLL_setChipType(g, (uint8_t)(vrc7 ? 1 : 0)); OPLL_reset(g); OPLL_resetPatch(g, (uint8_t)(vrc7 ? 1 : 0)); }
#define OW(slot, reg, v) do { const int v_ = (v); if (chg(st, slot, v_ + 1)) OPLL_writeReg(g, reg, (uint8_t)v_); } while (0)
    OW(0, 0x00, ((lfo & 1) << 7) | ((lfo & 2) << 5) | 0x20 | zone(p[1], 16));
    OW(1, 0x01, ((lfo & 1) << 7) | ((lfo & 2) << 5) | 0x20 | zone(p[2], 16));
    OW(2, 0x02, (iround(p[11] * 3.f) << 6) | iround((1.f - p[3]) * (1.f - p[3]) * 63.f));
    OW(3, 0x03, (zone(p[9], 2) << 4) | (zone(p[8], 2) << 3) | iround(p[4] * 7.f));
    OW(4, 0x04, (rate_atk(p[5], 15) << 4) | rate_dec(p[6], 15));
    OW(5, 0x05, (rate_atk(p[5], 15) << 4) | rate_dec(p[6], 15));
    OW(6, 0x06, ((15 - iround(p[7] * 15.f)) << 4) | 5);
    OW(7, 0x07, ((15 - iround(p[7] * 15.f)) << 4) | 7);
    OW(8, 0x30, zone(p[0], 16) << 4);
    fnum_of(in->freq, 19, 511, &fnum, &block);
    if (in->trig && st->keyed) { OPLL_writeReg(g, 0x20, (uint8_t)((block << 1) | (fnum >> 8))); st->last[10] = 0; }
    OW(9, 0x10, fnum & 255);
    OW(10, 0x20, (key ? 0x10 : 0) | (block << 1) | (fnum >> 8));
    st->keyed = (uint8_t)key;
#undef OW
    for (int k = 0; k < n; k++) out[k] = (float)OPLL_calc(g) * (1.f / 2600.f);
}

// ---- OPL2 (YM3812) and Y8950 (ymfm): channel 1, two operators
template <class Chip>
void opl2_render(Chip &g, CoreSt *st, const EngIn *in, float *out, int n, bool y8950)
{
    const float *p = in->p;
    const int lfo = zone(p[10], 4), cnt = zone(p[0], 2);
    const int atkM = rate_atk(y8950 ? p[5] : p[7], 15), decM = rate_dec(y8950 ? p[6] : p[8], 15);
    const int atkC = rate_atk(y8950 ? p[7] : p[7], 15), decC = rate_dec(y8950 ? p[8] : p[8], 15);
    const int sl = 15 - iround(p[9] * 15.f);
    int fnum, block;
    const bool key = fm_key(st, in);
    if (!st->init) { st->init = 1; g.reset(); g.write_address(0x01); g.write_data(0x20); g.write_address(0xBD); g.write_data(0xC0); }
#define OW(slot, reg, v) do { const int v_ = (v); if (chg(st, slot, v_ + 1)) { g.write_address(reg); g.write_data((uint8_t)v_); } } while (0)
    OW(0, 0x20, ((lfo & 1) << 7) | ((lfo & 2) << 5) | 0x20 | zone(p[1], 16));
    OW(1, 0x23, ((lfo & 1) << 7) | ((lfo & 2) << 5) | 0x20 | zone(p[2], 16));
    OW(2, 0x40, (iround(p[11] * 3.f) << 6) | iround((1.f - p[3]) * (1.f - p[3]) * 63.f));
    OW(3, 0x43, cnt ? 6 : 0);
    OW(4, 0x60, (atkM << 4) | decM);
    OW(5, 0x63, (atkC << 4) | decC);
    OW(6, 0x80, (sl << 4) | 5);
    OW(7, 0x83, (sl << 4) | 7);
    if (!y8950) { OW(8, 0xE0, zone(p[5], 4)); OW(9, 0xE3, zone(p[6], 4)); }
    OW(10, 0xC0, (iround(p[4] * 7.f) << 1) | cnt);
    fnum_of(in->freq, 20, 1023, &fnum, &block);
    if (in->trig && st->keyed) { g.write_address(0xB0); g.write_data((uint8_t)((block << 2) | (fnum >> 8))); st->last[12] = 0; }
    OW(11, 0xA0, fnum & 255);
    OW(12, 0xB0, (key ? 0x20 : 0) | (block << 2) | (fnum >> 8));
    st->keyed = (uint8_t)key;
#undef OW
    for (int k = 0; k < n; k++) {
        typename Chip::output_data o;
        g.generate(&o, 1);
        out[k] = (float)o.data[0] * (1.f / 5500.f);
    }
}

// ---- OPL3 (YMF262): channel 1 as two operators, or channels 1 + 4 as four
void opl3_render(Bank *b, CoreSt *st, const EngIn *in, float *out, int n)
{
    static const uint8_t OP[4] = {0x00, 0x03, 0x08, 0x0B};
    const float *p = in->p;
    ymfm::ymf262 &g = b->opl3;
    const int algo = zone(p[0], 4), lfo = zone(p[11], 4), ws = zone(p[6], 8);
    const bool four = algo >= 2;
    const int mult[4] = {zone(p[1], 16), 1, zone(p[2], 16), zone(p[3], 16)};
    const int atk = rate_atk(p[8], 15), dec = rate_dec(p[9], 15), sl = 15 - iround(p[10] * 15.f);
    int tl[4], fnum, block;
    const bool key = fm_key(st, in);
    if (!st->init) {
        st->init = 1;
        g.reset();
        g.write_address_hi(0x05); g.write_data(0x01);          // NEW: the OPL3's own mode
        g.write_address(0xBD); g.write_data(0xC0);
    }
    // the levels: a modulator's from LEVEL 1 / LEVEL 3, a carrier's full
    tl[0] = iround((1.f - p[4]) * (1.f - p[4]) * 63.f);
    tl[1] = algo == 2 ? iround((1.f - p[4]) * (1.f - p[4]) * 50.f) : algo == 3 ? iround((1.f - p[5]) * (1.f - p[5]) * 63.f) : 0;
    tl[2] = algo == 2 ? iround((1.f - p[5]) * (1.f - p[5]) * 63.f) : algo == 3 ? 4 : 63;
    tl[3] = four ? (algo == 3 ? 4 : 0) : 63;
    if (algo == 3) tl[0] = 4 + iround((1.f - p[4]) * 30.f);
    if (algo == 1) tl[0] = 6 + iround((1.f - p[4]) * 30.f);
#define OW(slot, reg, v) do { const int v_ = (v); if (chg(st, slot, v_ + 1)) { g.write_address(reg); g.write_data((uint8_t)v_); } } while (0)
    if (chg(st, 0, four + 1)) {
        // the chip pairs the channels on its next clock: one sample, then the key from off, so all four operators start
        ymfm::ymf262::output_data o;
        g.write_address_hi(0x04); g.write_data(four ? 0x01 : 0x00);
        g.generate(&o, 1);
        g.write_address(0xB0); g.write_data(0x00);
        st->last[24] = 0;
    }
    for (int o = 0; o < 4; o++) {
        OW(1 + o * 5, 0x20 + OP[o], ((lfo & 1) << 7) | ((lfo & 2) << 5) | 0x20 | mult[o]);
        OW(2 + o * 5, 0x40 + OP[o], tl[o]);
        OW(3 + o * 5, 0x60 + OP[o], (atk << 4) | dec);
        OW(4 + o * 5, 0x80 + OP[o], (sl << 4) | (o == 3 || (!four && o == 1) ? 7 : 5));
        OW(5 + o * 5, 0xE0 + OP[o], o == 0 ? ws : (o == 3 || (!four && o == 1)) ? (ws >= 4 ? ws - 4 : 0) : ws);
    }
    OW(21, 0xC0, 0x30 | (iround(p[7] * 7.f) << 1) | (algo == 1 || algo == 3 ? 1 : 0));
    OW(22, 0xC3, 0x30 | (algo == 3 ? 1 : 0));
    fnum_of(in->freq, 20, 1023, &fnum, &block);
    if (in->trig && st->keyed) { g.write_address(0xB0); g.write_data((uint8_t)((block << 2) | (fnum >> 8))); st->last[24] = 0; }
    OW(23, 0xA0, fnum & 255);
    OW(24, 0xB0, (key ? 0x20 : 0) | (block << 2) | (fnum >> 8));
    OW(25, 0xA3, fnum & 255);
    OW(26, 0xB3, (block << 2) | (fnum >> 8));
    st->keyed = (uint8_t)key;
#undef OW
    for (int k = 0; k < n; k++) {
        ymfm::ymf262::output_data o;
        g.generate(&o, 1);
        out[k] = (float)o.data[0] * (1.f / 9000.f);
    }
}

// ---- the four-operator chips: which operators are heard in each of the eight algorithms
const uint8_t CARRIERS[8] = {0x8, 0x8, 0x8, 0x8, 0xA, 0xE, 0xE, 0xF};
const uint8_t CAR_ATT[5] = {0, 0, 8, 13, 16};
inline int popcount4(int m) { return (m & 1) + ((m >> 1) & 1) + ((m >> 2) & 1) + ((m >> 3) & 1); }

// ---- OPN2 (YM2612): channel 1
void opn2_render(Bank *b, CoreSt *st, const EngIn *in, float *out, int n)
{
    static const uint8_t OP[4] = {0, 8, 4, 12};
    const float *p = in->p;
    ymfm::ym2612 &g = b->opn2;
    const int alg = zone(p[0], 8), car = CARRIERS[alg];
    const int mult[4] = {zone(p[1], 16), zone(p[2], 16), zone(p[9], 16), 1};
    const int dt = iround(p[8] * 3.f), ams = iround(p[10] * 3.f), pms = iround(p[11] * 7.f);
    const int ar = 31 - iround(p[5] * 22.f), dr = 22 - iround(p[6] * 20.f), sl = 15 - iround(p[7] * 15.f);
    int fnum, block;
    const bool key = fm_key(st, in);
    if (!st->init) { st->init = 1; g.reset(); }
#define OW(slot, reg, v) do { const int v_ = (v); if (chg(st, slot, v_ + 1)) { g.write_address(reg); g.write_data((uint8_t)v_); } } while (0)
    OW(0, 0x22, ams || pms ? 0x0C : 0x00);
    for (int o = 0; o < 4; o++) {
        const bool c = (car >> o) & 1;
        OW(1 + o * 5, 0x30 + OP[o], ((o == 0 ? (dt ? dt + 4 : 0) : o == 2 ? dt : 0) << 4) | mult[o]);
        OW(2 + o * 5, 0x40 + OP[o], c ? CAR_ATT[popcount4(car)] : clampi(iround((1.f - p[3]) * 80.f) + (o == 0 ? 0 : 6), 0, 127));
        OW(3 + o * 5, 0x50 + OP[o], ar);
        OW(4 + o * 5, 0x60 + OP[o], (c && ams ? 0x80 : 0) | dr);
        OW(5 + o * 5, 0x80 + OP[o], (sl << 4) | (c ? 8 : 6));
    }
    OW(21, 0xB0, (iround(p[4] * 7.f) << 3) | alg);
    OW(22, 0xB4, 0xC0 | (ams << 4) | pms);
    fnum_of(in->freq, 21, 2047, &fnum, &block);
    {
        const int hi = (block << 3) | (fnum >> 8);
        if (st->lastPer[0] != hi * 256 + (fnum & 255)) {
            st->lastPer[0] = hi * 256 + (fnum & 255);
            g.write_address(0xA4); g.write_data((uint8_t)hi);
            g.write_address(0xA0); g.write_data((uint8_t)(fnum & 255));
        }
    }
    if (in->trig && st->keyed) { g.write_address(0x28); g.write_data(0x00); st->last[23] = 0; }
    OW(23, 0x28, key ? 0xF0 : 0x00);
    st->keyed = (uint8_t)key;
#undef OW
    for (int k = 0; k < n; k++) {
        ymfm::ym2612::output_data o;
        g.generate(&o, 1);
        out[k] = (float)o.data[0] * (1.f / 7000.f);
    }
}

// ---- OPM (YM2151): channel 1. The note as the chip's key code and key fraction (clocked at 64 * 44.1 kHz, the code
// is moved by the clock's ratio to the 3.58 MHz the chip's note table is for)
void opm_render(Bank *b, CoreSt *st, const EngIn *in, float *out, int n)
{
    static const uint8_t OP[4] = {0, 16, 8, 24};
    const float *p = in->p;
    ymfm::ym2151 &g = b->opm;
    const int alg = zone(p[0], 8), car = CARRIERS[alg];
    const int mult[4] = {zone(p[1], 16), zone(p[2], 16), zone(p[9], 16), 1};
    const int dt = iround(p[8] * 3.f), amd = iround(p[10] * 127.f), pmd = iround(p[11] * 127.f);
    const int ar = 31 - iround(p[5] * 22.f), dr = 22 - iround(p[6] * 20.f), sl = 15 - iround(p[7] * 15.f);
    const bool key = fm_key(st, in);
    if (!st->init) { st->init = 1; g.reset(); g.write_address(0x18); g.write_data(0xC4); g.write_address(0x1B); g.write_data(0x02); }
#define OW(slot, reg, v) do { const int v_ = (v); if (chg(st, slot, v_ + 1)) { g.write_address(reg); g.write_data((uint8_t)v_); } } while (0)
    OW(0, 0x19, amd);
    OW(27, 0x19, 0x80 | pmd);
    st->last[0] = 0;     // the two halves of register 0x19 share an address: both are written when either changes
    for (int o = 0; o < 4; o++) {
        const bool c = (car >> o) & 1;
        OW(1 + o * 5, 0x40 + OP[o], ((o == 0 ? (dt ? dt + 4 : 0) : o == 2 ? dt : 0) << 4) | mult[o]);
        OW(2 + o * 5, 0x60 + OP[o], c ? CAR_ATT[popcount4(car)] : clampi(iround((1.f - p[3]) * 80.f) + (o == 0 ? 0 : 6), 0, 127));
        OW(3 + o * 5, 0x80 + OP[o], ar);
        OW(4 + o * 5, 0xA0 + OP[o], (c && amd ? 0x80 : 0) | dr);
        OW(5 + o * 5, 0xE0 + OP[o], (sl << 4) | (c ? 8 : 6));
    }
    OW(21, 0x20, 0xC0 | (iround(p[4] * 7.f) << 3) | alg);
    OW(22, 0x38, (pmd ? 0x50 : 0) | (amd ? 2 : 0));
    {
        // semitones from A4 (key code 4:A at 3.579545 MHz), in 1/64ths
        const float semi = in->note - 69.f + 12.f * log2f(3579545.f / (64.f * FM_RATE));
        const int s64 = iround((semi + 56.f) * 64.f);
        const int sn = clampi(s64 >> 6, 0, 95), kf = s64 & 63, idx = sn % 12;
        const int kc = ((sn / 12) << 4) | (idx + idx / 3);
        if (st->lastPer[0] != kc * 64 + kf) {
            st->lastPer[0] = kc * 64 + kf;
            g.write_address(0x28); g.write_data((uint8_t)kc);
            g.write_address(0x30); g.write_data((uint8_t)(kf << 2));
        }
    }
    if (in->trig && st->keyed) { g.write_address(0x08); g.write_data(0x00); st->last[23] = 0; }
    OW(23, 0x08, key ? 0x78 : 0x00);
    st->keyed = (uint8_t)key;
#undef OW
    for (int k = 0; k < n; k++) {
        ymfm::ym2151::output_data o;
        g.generate(&o, 1);
        out[k] = (float)o.data[0] * (1.f / 10000.f);
    }
}

}  // namespace

extern "C" {

void *mi_new(void)
{
    void *mem = malloc(sizeof(Bank));
    Bank *b;
    if (!mem) return NULL;
    b = new (mem) Bank();
    b->psg[0] = b->psg[1] = b->psg[2] = NULL; b->sng = NULL; b->scc = NULL; b->opll = NULL;
    for (int i = 0; i < 3; i++) { b->psg[i] = PSG_new(AY_CLK[2], 44100); if (b->psg[i]) { PSG_setQuality(b->psg[i], 1); PSG_reset(b->psg[i]); } }
    b->sng = SNG_new(3579545, 44100);
    if (b->sng) { SNG_set_quality(b->sng, 1); SNG_reset(b->sng); }
    b->scc = SCC_new(3579545, 44100);
    if (b->scc) { SCC_set_quality(b->scc, 0); SCC_set_type(b->scc, SCC_ENHANCED); SCC_reset(b->scc); }
    b->opll = OPLL_new(72u * 44100u, 44100);
    if (!b->psg[0] || !b->psg[1] || !b->psg[2] || !b->sng || !b->scc || !b->opll) { mi_free(b); return NULL; }
    return b;
}

void mi_free(void *m)
{
    Bank *b = (Bank *)m;
    if (!b) return;
    for (int i = 0; i < 3; i++) if (b->psg[i]) PSG_delete(b->psg[i]);
    if (b->sng) SNG_delete(b->sng);
    if (b->scc) SCC_delete(b->scc);
    if (b->opll) OPLL_delete(b->opll);
    b->~Bank();
    free(b);
}

// a voice type takes the slot: its chip from rest (the FM chips reset themselves on their first block)
void mi_reset(void *m, int type)
{
    Bank *b = (Bank *)m;
    if (!b) return;
    switch (type) {
    case ENG_AY: case ENG_AYBUZZ: PSG_reset(b->psg[0]); break;
    case ENG_TURBO: for (int i = 0; i < 3; i++) PSG_reset(b->psg[i]); break;
    case ENG_SN: SNG_reset(b->sng); break;
    case ENG_SCC: SCC_reset(b->scc); break;
    default: break;
    }
}

void mi_render(void *m, int type, CoreSt *st, const EngIn *in, float *out, int n)
{
    Bank *b = (Bank *)m;
    if (!b) { memset(out, 0, sizeof(float) * (size_t)n); return; }
    switch (type) {
    case ENG_AY: ay_render(b, st, in, out, n); break;
    case ENG_AYBUZZ: aybuzz_render(b, st, in, out, n); break;
    case ENG_TURBO: turbo_render(b, st, in, out, n); break;
    case ENG_SN: sn_render(b, st, in, out, n); break;
    case ENG_SCC: scc_render(b, st, in, out, n); break;
    case ENG_OPLL: opll_render(b, st, in, out, n, 0); break;
    case ENG_VRC7: opll_render(b, st, in, out, n, 1); break;
    case ENG_Y8950: opl2_render(b->y8950, st, in, out, n, true); break;
    case ENG_OPL2: opl2_render(b->opl2, st, in, out, n, false); break;
    case ENG_OPL3: opl3_render(b, st, in, out, n); break;
    case ENG_OPN2: opn2_render(b, st, in, out, n); break;
    case ENG_OPM: opm_render(b, st, in, out, n); break;
    default: memset(out, 0, sizeof(float) * (size_t)n); break;
    }
}

}  // extern "C"
