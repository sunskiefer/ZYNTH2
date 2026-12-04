/* ZYNTH2 -- the LAB page (0.2.0): three ways of making a sound that the chips' own players had and a plain synth
 * voice does not.
 *
 *   TABLE     an instrument table, as chip-music trackers have them: up to sixteen frames a note steps through, each
 *             frame setting the pitch (semitones), the level (the chips' sixteen volume steps), the voice's TIMBRE and
 *             MORPH controls and its WAVE (the voice's first control). 32 factory tables, 8 USER tables of your own.
 *   WAVE SEQ  eight slots, each a whole setting of the voice's twelve controls; every new note plays the next slot.
 *   BEND      circuit bending: faults in what is sent to the chip (GLITCH, BIT ERROR, STUCK), its CLOCK starved and
 *             its supply SAGging.
 *
 * This file is the page's data: the parameters, the tables, the slots, the readout and the presets' lines. The sound
 * is in voice.c (lab_noteOn, lab_tick). */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "bl.h"
#include "param_map.h"
#include "lab_tables.h"

static const uint8_t NEUTRAL[LAB_LANES] = {128, 255, 128, 128, 128};
static const char *const LANE_NAMES[LAB_LANES] = {"PITCH", "LEVEL", "TIMBRE", "MORPH", "WAVE"};

static int voice_of(const Sound *s) { return (int)clampf(s->v[SP_VOICE] + 0.5f, 0, NUM_ENGINES - 1); }

/* a frame's byte: PITCH 128 + 5 x semitones (-24..24); LEVEL 17 x step (0..15); TIMBRE / MORPH 128 + 127 x offset;
 * WAVE 128 + 8 x options (a stepped control) or as TIMBRE (a continuous one) */
float lab_semis(uint8_t b) { return (float)(int)lroundf(((int)b - 128) / 5.f); }
int lab_level(uint8_t b) { const int l = (int)lroundf(b / 17.f); return l > 15 ? 15 : l; }

static void frames_neutral(uint8_t f[LAB_LANES][LAB_FRAMES])
{
    int l;
    for (l = 0; l < LAB_LANES; l++) memset(f[l], NEUTRAL[l], LAB_FRAMES);
}

void lab_userInit(LabUser *u)
{
    memset(u, 0, sizeof *u);
    u->speed = 1;
    u->len = 16;
    u->loop = 1;
    frames_neutral(u->f);
}

void lab_userSanitize(LabUser *u)
{
    if (u->speed > 7) u->speed = 1;
    if (u->len < 1 || u->len > LAB_FRAMES) u->len = 16;
    if (u->loop > 2) u->loop = 1;
}

void lab_slotsFromSound(Lab *lb, const Sound *s)
{
    int i, j;
    for (i = 0; i < LAB_SLOTS; i++)
        for (j = 0; j < LAB_OWN; j++) lb->sv[i][j] = (uint16_t)lroundf(clampf(s->v[SP_V1 + j], 0, 1) * 65535.f);
}

void lab_init(Lab *lb, const Sound *s)
{
    memset(lb, 0, sizeof *lb);
    lb->depth = 1.f;
    lb->speed = 1;
    lb->len = 16;
    lb->loop = 1;
    lb->seqLen = 4;
    frames_neutral(lb->f);
    if (s) lab_slotsFromSound(lb, s);
}

static float unit_ok(float v, float d) { return v >= 0.f && v <= 1.f ? v : d; }

void lab_sanitize(Lab *lb)
{
    lb->depth = unit_ok(lb->depth, 1.f);
    lb->glide = unit_ok(lb->glide, 0.f);
    lb->glitch = unit_ok(lb->glitch, 0.f);
    lb->bit = unit_ok(lb->bit, 0.f);
    lb->stuck = unit_ok(lb->stuck, 0.f);
    lb->clock = unit_ok(lb->clock, 0.f);
    lb->sag = unit_ok(lb->sag, 0.f);
    if (lb->tbl > LAB_FACTORY + LAB_USER) lb->tbl = 0;
    if (lb->speed > 7) lb->speed = 1;
    if (lb->len < 1 || lb->len > LAB_FRAMES) lb->len = 16;
    if (lb->loop > 2) lb->loop = 1;
    lb->seqOn = lb->seqOn ? 1 : 0;
    if (lb->seqLen < 1 || lb->seqLen > LAB_SLOTS) lb->seqLen = 4;
    if (lb->order > 2) lb->order = 0;
    lb->seed = lb->seed ? 1 : 0;
    if (lb->lane >= LAB_LANES) lb->lane = 0;
    if (lb->slot >= LAB_SLOTS) lb->slot = 0;
}

const char *lab_tableName(int idx)
{
    static const char *const U[LAB_USER] = {"USER 1", "USER 2", "USER 3", "USER 4", "USER 5", "USER 6", "USER 7", "USER 8"};
    if (idx <= 0) return "OFF";
    if (idx <= LAB_FACTORY) return LAB_TABLES[idx - 1].name;
    if (idx <= LAB_FACTORY + LAB_USER) return U[idx - LAB_FACTORY - 1];
    return "OFF";
}

void lab_setTable(Project *p, int track, int idx)
{
    Lab *lb = &p->lab[track];
    if (idx < 0) idx = 0;
    if (idx > LAB_FACTORY + LAB_USER) idx = LAB_FACTORY + LAB_USER;
    lb->tbl = (uint8_t)idx;
    if (idx == 0) return;   /* OFF: the frames stay, to come back to */
    if (idx <= LAB_FACTORY) {
        const LabTable *t = &LAB_TABLES[idx - 1];
        memcpy(lb->f, t->f, sizeof lb->f);
        lb->speed = t->speed;
        lb->len = t->len;
        lb->loop = t->loop;
    } else {
        const LabUser *u = &p->user[idx - LAB_FACTORY - 1];
        memcpy(lb->f, u->f, sizeof lb->f);
        lb->speed = u->speed;
        lb->len = u->len;
        lb->loop = u->loop;
    }
}

/* a USER table in use: what is edited is the USER table (every track that picks it later finds it) */
static void user_follow(Project *p, const Lab *lb)
{
    if (lb->tbl > LAB_FACTORY && lb->tbl <= LAB_FACTORY + LAB_USER) {
        LabUser *u = &p->user[lb->tbl - LAB_FACTORY - 1];
        memcpy(u->f, lb->f, sizeof u->f);
        u->speed = lb->speed;
        u->len = lb->len;
        u->loop = lb->loop;
    }
}

static int opt(float v, int n) { const int i = (int)(v + 0.5f); return i < 0 ? 0 : i >= n ? n - 1 : i; }

/* a frame fader's 0..1 as the lane's byte (snapped to what the lane can hold) */
static uint8_t frame_byte(int lane, int stepped, float v)
{
    int b = (int)lroundf(clampf(v, 0, 1) * 255.f);
    switch (lane) {
    case LN_PITCH: {
        int s = (int)lroundf((b - 128) / 5.f);
        s = s < -24 ? -24 : s > 24 ? 24 : s;
        return (uint8_t)(128 + 5 * s);
    }
    case LN_LEVEL: return (uint8_t)(17 * (int)lroundf(clampf(v, 0, 1) * 15.f));
    case LN_WAVE:
        if (stepped) {
            int s = (int)lroundf((b - 128) / 8.f);
            s = s < -15 ? -15 : s > 15 ? 15 : s;
            return (uint8_t)(128 + 8 * s);
        }
        /* fall through */
    default:
        if (b > 124 && b < 132) b = 128;   /* the centre holds */
        return (uint8_t)(b < 1 ? 1 : b);
    }
}

void lab_store(Bl *x)
{
    Lab *lb = &x->p.lab[x->ui.track];
    const Sound *s = &x->p.snd[x->ui.track];
    int j;
    for (j = 0; j < LAB_OWN; j++) lb->sv[lb->slot][j] = (uint16_t)lroundf(clampf(s->v[SP_V1 + j], 0, 1) * 65535.f);
}

void lab_set(Bl *x, int id, float v)
{
    const int t = x->ui.track;
    Lab *lb = &x->p.lab[t];
    Sound *s = &x->p.snd[t];
    if (id >= LB_F1 && id <= LB_F16) {
        const int stepped = ENG_DEFS[voice_of(s)].steps[0] > 1;
        lb->f[lb->lane][id - LB_F1] = frame_byte(lb->lane, stepped, v);
        x->labPos[id - LB_F1] = clampf(v, 0, 1);
        user_follow(&x->p, lb);
        return;
    }
    switch (id) {
    case LB_TBL: lab_setTable(&x->p, t, opt(v, LAB_FACTORY + LAB_USER + 1)); break;
    case LB_SPEED: lb->speed = (uint8_t)opt(v, 8); user_follow(&x->p, lb); break;
    case LB_DEPTH: lb->depth = clampf(v, 0, 1); break;
    case LB_LEN: lb->len = (uint8_t)(opt(v, LAB_FRAMES) + 1); user_follow(&x->p, lb); break;
    case LB_LOOP: lb->loop = (uint8_t)opt(v, 3); user_follow(&x->p, lb); break;
    case LB_LANE: lb->lane = (uint8_t)opt(v, LAB_LANES); break;
    case LB_SEQ_ON: lb->seqOn = (uint8_t)opt(v, 2); break;
    case LB_SLOT: {   /* a slot: selected, and its controls on the VOICE page's faders */
        int j;
        lb->slot = (uint8_t)opt(v, LAB_SLOTS);
        for (j = 0; j < LAB_OWN; j++) sound_setSlider(s, j, lb->sv[lb->slot][j] / 65535.f);
        break;
    }
    case LB_SEQ_LEN: lb->seqLen = (uint8_t)(opt(v, LAB_SLOTS) + 1); break;
    case LB_ORDER: lb->order = (uint8_t)opt(v, 3); break;
    case LB_GLIDE: lb->glide = clampf(v, 0, 1); break;
    case LB_GLITCH: lb->glitch = clampf(v, 0, 1); break;
    case LB_BIT: lb->bit = clampf(v, 0, 1); break;
    case LB_STUCK: lb->stuck = clampf(v, 0, 1); break;
    case LB_CLOCK: lb->clock = clampf(v, 0, 1); break;
    case LB_SAG: lb->sag = clampf(v, 0, 1); break;
    case LB_SEED: lb->seed = (uint8_t)opt(v, 2); break;
    default: break;
    }
}

float lab_get(Bl *x, int id)
{
    const Lab *lb = &x->p.lab[x->ui.track];
    if (id >= LB_F1 && id <= LB_F16) {
        /* the fader stands where it was put while that is still this frame's value: the wheel's and a Q-Link's small
         * steps add up to the lane's next step */
        const int i = id - LB_F1, b = lb->f[lb->lane][i];
        const int stepped = ENG_DEFS[voice_of(&x->p.snd[x->ui.track])].steps[0] > 1;
        if (frame_byte(lb->lane, stepped, x->labPos[i]) == b && x->labPos[i] >= 0.f) return x->labPos[i];
        return b / 255.f;
    }
    switch (id) {
    case LB_TBL: return lb->tbl;
    case LB_SPEED: return lb->speed;
    case LB_DEPTH: return lb->depth;
    case LB_LEN: return (float)(lb->len - 1);
    case LB_LOOP: return lb->loop;
    case LB_LANE: return lb->lane;
    case LB_SEQ_ON: return lb->seqOn;
    case LB_SLOT: return lb->slot;
    case LB_SEQ_LEN: return (float)(lb->seqLen - 1);
    case LB_ORDER: return lb->order;
    case LB_GLIDE: return lb->glide;
    case LB_GLITCH: return lb->glitch;
    case LB_BIT: return lb->bit;
    case LB_STUCK: return lb->stuck;
    case LB_CLOCK: return lb->clock;
    case LB_SAG: return lb->sag;
    case LB_SEED: return lb->seed;
    default: return 0.f;
    }
}

void lab_text(Bl *x, int id, char *buf, int n)
{
    const int t = x->ui.track;
    const Lab *lb = &x->p.lab[t];
    const Sound *s = &x->p.snd[t];
    const int ty = voice_of(s);
    if (id >= LB_F1 && id <= LB_F16) {
        const int i = id - LB_F1, b = lb->f[lb->lane][i];
        char v[48];
        switch (lb->lane) {
        case LN_PITCH: snprintf(v, sizeof v, "%+d SEMI", (int)lab_semis((uint8_t)b)); break;
        case LN_LEVEL: snprintf(v, sizeof v, "%d / 15", lab_level((uint8_t)b)); break;
        case LN_WAVE:
            if (ENG_DEFS[ty].steps[0] > 1) {
                const int d = (int)lroundf((b - 128) / 8.f);
                if (d) snprintf(v, sizeof v, "%s %+d", ENG_DEFS[ty].slider[0], d);
                else snprintf(v, sizeof v, "%s AS SET", ENG_DEFS[ty].slider[0]);
            } else snprintf(v, sizeof v, "%s %+d %%", ENG_DEFS[ty].slider[0], (int)lroundf((b - 128) / 1.27f));
            break;
        default: {
            const int k = ENG_DEFS[ty].macro[lb->lane == LN_MORPH];
            snprintf(v, sizeof v, "%s %+d %%", k >= 0 ? ENG_DEFS[ty].slider[k] : "-", (int)lroundf((b - 128) / 1.27f));
            break;
        }
        }
        snprintf(buf, (size_t)n, "T%d   %s   %s %d   %s%s", t + 1, lab_tableName(lb->tbl), LANE_NAMES[lb->lane], i + 1, v,
                 i >= lb->len ? "   (PAST LENGTH)" : "");
        return;
    }
    switch (id) {
    case LB_TBL: snprintf(buf, (size_t)n, "T%d   TABLE   %s", t + 1, lab_tableName(lb->tbl)); break;
    case LB_DEPTH: snprintf(buf, (size_t)n, "T%d   TABLE DEPTH   %d %%", t + 1, (int)lroundf(lb->depth * 100.f)); break;
    case LB_SLOT: snprintf(buf, (size_t)n, "T%d   WAVE SEQ   SLOT %d ON THE VOICE FADERS", t + 1, lb->slot + 1); break;
    case LB_SEQ_ON: snprintf(buf, (size_t)n, "T%d   WAVE SEQ   %s", t + 1, lb->seqOn ? "ON: EACH NOTE THE NEXT SLOT" : "OFF"); break;
    case LB_GLIDE: case LB_GLITCH: case LB_BIT: case LB_STUCK: case LB_CLOCK: case LB_SAG:
        snprintf(buf, (size_t)n, "T%d   %s   %d %%", t + 1, LAB_DEFS[id].name, (int)lroundf(lab_get(x, id) * 100.f));
        break;
    default:
        if (LAB_DEFS[id].nopts && LAB_DEFS[id].opts)
            snprintf(buf, (size_t)n, "T%d   %s   %s", t + 1, LAB_DEFS[id].name, LAB_DEFS[id].opts[(int)lab_get(x, id)]);
        else snprintf(buf, (size_t)n, "T%d   %s", t + 1, LAB_DEFS[id].name);
        break;
    }
}

/* ---------------------------------------------------------------- a sound preset's LAB lines */
static const char HEX[] = "0123456789abcdef";

int lab_write(const Lab *lb, char *b, int cap)
{
    int n = 0, i, j;
    if (cap < 1200) return 0;
    n += snprintf(b + n, (size_t)(cap - n), "lab.set=%d %d %d %d %d %d %d %d\n", lb->tbl, lb->speed, lb->len, lb->loop,
                  lb->seqOn, lb->seqLen, lb->order, lb->seed);
    n += snprintf(b + n, (size_t)(cap - n), "lab.amt=%.9g %.9g %.9g %.9g %.9g %.9g %.9g\n", lb->depth, lb->glide,
                  lb->glitch, lb->bit, lb->stuck, lb->clock, lb->sag);
    n += snprintf(b + n, (size_t)(cap - n), "lab.frames=");
    for (i = 0; i < LAB_LANES; i++)
        for (j = 0; j < LAB_FRAMES; j++) { b[n++] = HEX[lb->f[i][j] >> 4]; b[n++] = HEX[lb->f[i][j] & 15]; }
    n += snprintf(b + n, (size_t)(cap - n), "\nlab.slots=");
    for (i = 0; i < LAB_SLOTS; i++)
        for (j = 0; j < LAB_OWN; j++) {
            const uint16_t v = lb->sv[i][j];
            b[n++] = HEX[v >> 12]; b[n++] = HEX[(v >> 8) & 15]; b[n++] = HEX[(v >> 4) & 15]; b[n++] = HEX[v & 15];
        }
    b[n++] = '\n';
    b[n] = 0;
    return n;
}

static int nib(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

/* key: "lab.set" ...; val: the text after '=' (to the line's end). 1: taken */
int lab_parseLine(Lab *lb, const char *key, const char *val)
{
    int i;
    if (!strcmp(key, "lab.set")) {
        int a[8];
        if (sscanf(val, "%d %d %d %d %d %d %d %d", &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6], &a[7]) == 8) {
            lb->tbl = (uint8_t)a[0]; lb->speed = (uint8_t)a[1]; lb->len = (uint8_t)a[2]; lb->loop = (uint8_t)a[3];
            lb->seqOn = (uint8_t)a[4]; lb->seqLen = (uint8_t)a[5]; lb->order = (uint8_t)a[6]; lb->seed = (uint8_t)a[7];
        }
        return 1;
    }
    if (!strcmp(key, "lab.amt")) {
        float a[7];
        if (sscanf(val, "%f %f %f %f %f %f %f", &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6]) == 7) {
            lb->depth = a[0]; lb->glide = a[1]; lb->glitch = a[2]; lb->bit = a[3]; lb->stuck = a[4]; lb->clock = a[5];
            lb->sag = a[6];
        }
        return 1;
    }
    if (!strcmp(key, "lab.frames")) {
        for (i = 0; i < LAB_LANES * LAB_FRAMES; i++) {
            const int h = nib(val[2 * i]), l = h < 0 ? -1 : nib(val[2 * i + 1]);
            if (l < 0) break;
            lb->f[i / LAB_FRAMES][i % LAB_FRAMES] = (uint8_t)(h << 4 | l);
        }
        return 1;
    }
    if (!strcmp(key, "lab.slots")) {
        for (i = 0; i < LAB_SLOTS * LAB_OWN; i++) {
            int k, v = 0;
            for (k = 0; k < 4; k++) {
                const int d = nib(val[4 * i + k]);
                if (d < 0) return 1;
                v = v << 4 | d;
            }
            lb->sv[i / LAB_OWN][i % LAB_OWN] = (uint16_t)v;
        }
        return 1;
    }
    return 0;
}
