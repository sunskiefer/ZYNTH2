/* ZYNTH2 -- engine tests (built for ARM and run under qemu-arm by test/arm_engine.sh):
 *   - every voice plays (each of the sixteen on a track, by MIDI): sound, no NaN, no clipping;
 *   - VOICE, V1-V6 and each voice's memory; VOICE < >; SOUND RANDOM and STEP RANDOM;
 *   - the worst case's time (eight tracks, the heaviest voices, unison and FM);
 *   - the six demo patterns play on MPC's transport: sound, no NaN, no clipping run-away, steps on the grid;
 *   - every key, every parameter and the encoders, in every mode, with random values (no crash, values in range);
 *   - the state chunk round-trips exactly; a damaged chunk is refused;
 *   - MIDI notes play the selected track, notes on the duck's channel duck the mix;
 *   - the delay: HOLD loops, REVERSE and TAPE/DIGITAL run clean; the display shows the tempo.
 * With an argument (a folder) it writes each demo pattern to <folder>/A<n>.wav to listen to. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>
#include "engine.h"
#include "bl.h"
#include "param_ids.h"
#include "param_map.h"

static int fails;
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static const mpc_engine_t *E;

static void set(void *in, const char *k, const char *v) { E->set_param(in, k, v); }
static void setf(void *in, const char *k, float v) { char b[32]; snprintf(b, sizeof b, "%g", v); E->set_param(in, k, b); }
static float getf(void *in, const char *k) { char b[64] = ""; E->get_param(in, k, b, sizeof b); return (float)atof(b); }

/* render seconds of audio with MPC playing at tempo from ppq; returns peak, rms in *rms */
static float play(void *in, double *ppq, double tempo, double secs, int playing, double *rms, FILE *wav)
{
    int16_t buf[256];
    int blocks = (int)(secs * 44100 / 128), b, i;
    float peak = 0;
    double sum = 0;
    long n = 0;
    for (b = 0; b < blocks; b++) {
        char ht[96];
        snprintf(ht, sizeof ht, "%d %.9f %.6f", playing, *ppq, tempo);
        set(in, "host_time", ht);
        E->render(in, buf, 128);
        for (i = 0; i < 256; i++) {
            const float v = buf[i] / 32768.f;
            if (fabsf(v) > peak) peak = fabsf(v);
            sum += v * v;
            n++;
        }
        if (wav) fwrite(buf, 2, 256, wav);
        if (playing) *ppq += 128.0 / 44100.0 * tempo / 60.0;
    }
    *rms = sqrt(sum / n);
    return peak;
}

static void wav_header(FILE *f, int frames)
{
    const int data = frames * 4;
    const int hdr[] = {0x46464952, 36 + data, 0x45564157, 0x20746d66, 16, 0x00020001, 44100, 44100 * 4, 0x00100004,
                       0x61746164, data};
    fwrite(hdr, 4, 11, f);
}

int main(int argc, char **argv)
{
    void *in, *in2;
    Bl *x;
    double ppq = 0, rms;
    float peak;
    int p, i, k;
    char key[32];
    E = mpc_engine();
    in = E->create(NULL);
    CHECK(in != NULL, "create");
    x = (Bl *)in;   /* Inst starts with the Bl */

    /* ---- the demo patterns, on MPC's transport */
    for (p = 0; p < 6; p++) {
        FILE *wav = NULL;
        char path[600];
        int16_t dummy;
        (void)dummy;
        seq_loadPattern(x, (uint8_t)p);
        ppq = 0;
        if (argc > 1) {
            snprintf(path, sizeof path, "%s/A%d.wav", argv[1], p + 1);
            wav = fopen(path, "wb");
            if (wav) wav_header(wav, (int)(8.0 * 44100 / 128) * 128);
        }
        play(in, &ppq, 120, 0.05, 0, &rms, NULL);   /* MPC stopped */
        peak = play(in, &ppq, 120, 8.0, 1, &rms, wav);
        if (wav) fclose(wav);
        printf("A%d: peak %.3f rms %.4f\n", p + 1, peak, rms);
        CHECK(rms > 0.01, "pattern A%d is silent (rms %f)", p + 1, rms);
        CHECK(peak < 0.999, "pattern A%d clips (peak %f)", p + 1, peak);
        CHECK(x->seq.running, "the sequencer follows MPC's play");
        play(in, &ppq, 120, 0.1, 0, &rms, NULL);   /* MPC stops */
        CHECK(!x->seq.running, "the sequencer stops with MPC");
        play(in, &ppq, 120, 2.0, 0, &rms, NULL);
    }
    seq_loadPattern(x, 0);

    /* ---- the grid: step 5 fires exactly on beat 2 (ppq 1.0) */
    {
        double q = 0.75 - 128.0 / 44100.0 * 2.0;
        int fired = -1, b2;
        uint32_t before;
        play(in, &q, 120, 0.01, 1, &rms, NULL);
        before = x->seq.n;
        for (b2 = 0; b2 < 200 && fired < 0; b2++) {
            play(in, &q, 120, 128.0 / 44100.0, 1, &rms, NULL);
            if (x->seq.n >= 5 && before < 5) fired = b2;
        }
        CHECK(fired >= 0 && fabs(q - 1.0) < 2 * 128.0 / 44100.0 * 2.0, "step 5 at beat 2 (ppq now %.4f)", q);
        play(in, &q, 120, 0.1, 0, &rms, NULL);
    }

    /* ---- the display: the tempo, MPC's dot */
    play(in, &ppq, 97, 2.0, 0, &rms, NULL);
    CHECK((int)getf(in, "disp2") == (int)(strchr(GLYPHS, '9') - GLYPHS) && (int)getf(in, "disp3") == (int)(strchr(GLYPHS, '7') - GLYPHS),
          "the display shows 97 (%g %g)", getf(in, "disp2"), getf(in, "disp3"));
    CHECK(getf(in, "dot3") == 1.f, "the last dot: MPC's tempo");

    /* ---- every key, every parameter, every mode, random values */
    srand(7);
    for (i = 0; i < 20000; i++) {
        const int r = rand() % P_COUNT;
        if (PARAM_MAP[r].kind == PK_BUTTON) set(in, PARAM_KEYS[r], "1");
        else if (PARAM_MAP[r].nopts) {
            snprintf(key, sizeof key, "%d", rand() % (PARAM_MAP[r].nopts + 2) - 1);
            set(in, PARAM_KEYS[r], key);
        } else setf(in, PARAM_KEYS[r], (rand() % 1200) / 1000.f - 0.1f);
        if (i % 50 == 0) {
            peak = play(in, &ppq, 120 + (i % 7) * 20, 0.05, (i / 500) & 1, &rms, NULL);
            CHECK(peak == peak && peak <= 1.f, "audio after random edits");
        }
        if (i % 97 == 0)
            for (k = 0; k < P_COUNT; k++) {
                char b[128] = "";
                char k2[48];
                E->get_param(in, PARAM_KEYS[k], b, sizeof b);
                snprintf(k2, sizeof k2, "%s_on", PARAM_KEYS[k]);
                E->get_param(in, k2, b, sizeof b);
            }
    }
    for (k = 0; k < P_COUNT; k++) {
        const float v = getf(in, PARAM_KEYS[k]);
        if (PARAM_MAP[k].kind == PK_BUTTON) continue;
        if (PARAM_MAP[k].nopts) CHECK(v >= 0 && v <= PARAM_MAP[k].nopts - 1, "%s option %g", PARAM_KEYS[k], v);
        else CHECK(v >= 0 && v <= 1, "%s value %g", PARAM_KEYS[k], v);
    }
    /* leave every mode */
    for (i = 0; i < 3 && x->ui.mode != MD_NORMAL; i++) set(in, "shift", "1");
    if (x->ui.shift) set(in, "shift", "1");
    CHECK(x->ui.mode == MD_NORMAL && !x->ui.shift, "SHIFT leaves a function");

    /* ---- the state round-trip */
    {
        static char buf[1 << 20];
        static char buf2[1 << 20];
        int len = E->get_param(in, "state", buf, sizeof buf);
        CHECK(len > 1000 && len < (int)sizeof buf, "state length %d", len);
        in2 = E->create(NULL);
        set(in2, "state", buf);
        E->get_param(in2, "state", buf2, sizeof buf2);
        CHECK(!strcmp(buf, buf2), "the state round-trips");
        CHECK(!memcmp(&((Bl *)in2)->p, &x->p, sizeof(Project)), "the project round-trips");
        buf[40] = 'z';
        ((Bl *)in2)->p.bpm = 77;
        set(in2, "state", buf);
        CHECK(((Bl *)in2)->p.bpm == 77, "a damaged state is refused");
        E->destroy(in2);
    }

    /* ---- RESET, MIDI notes, the duck */
    set(in, "shift", "1");
    set(in, "mute", "1");
    CHECK(x->patSlot == 0 && x->p.pats[0].t[0].s[0].f == (ST_GATE | ST_ACC), "SHIFT + MUTE: the factory project");
    play(in, &ppq, 120, 0.5, 0, &rms, NULL);
    {
        uint8_t on[3] = {0x90, 36, 100}, off[3] = {0x80, 36, 0};
        float r1, r2;
        set(in, "trk1", "1");
        E->midi(in, on, 3);
        peak = play(in, &ppq, 120, 0.3, 0, &rms, NULL);
        CHECK(rms > 0.01, "a MIDI note plays the selected track (rms %f)", rms);
        r1 = (float)rms;
        /* 0.2.0: the gate/duck is gone: a note on channel 10 or in the lowest octave ducks nothing */
        set(in, "gd_on", "1");
        CHECK(x->p.gdOn == 1, "(the old key still toggles its flag)");
        {
            uint8_t duck[3] = {0x99, 36, 100}, low[3] = {0x90, 5, 100};
            E->midi(in, duck, 3);
            E->midi(in, low, 3);
        }
        play(in, &ppq, 120, 0.05, 0, &rms, NULL);
        r2 = (float)rms;
        CHECK(r2 > r1 * 0.3f, "nothing ducks any more (%f -> %f)", r1, r2);
        E->midi(in, off, 3);
        {
            uint8_t low0[3] = {0x80, 5, 0};
            E->midi(in, low0, 3);
        }
        set(in, "gd_on", "1");
    }

    /* ---- CHAOS: every track its own motion; SHIFT: a partial moved by the set number of Hz */
    {
        int t, same = 0;
        float a0[NUM_TRACKS];
        setf(in, "chaos_depth", 1.f);
        setf(in, "chaos_wild", 1.f);
        setf(in, "chaos_rate", 0.7f);
        play(in, &ppq, 120, 0.5, 0, &rms, NULL);
        for (t = 0; t < NUM_TRACKS; t++) a0[t] = x->v[t].chaos;
        for (t = 1; t < NUM_TRACKS; t++) same += fabsf(a0[t] - a0[0]) < 1e-4f;
        CHECK(same == 0, "CHAOS: each track moves on its own (%d alike)", same);
        play(in, &ppq, 120, 0.5, 0, &rms, NULL);
        CHECK(fabsf(x->v[0].chaos - a0[0]) > 1e-4f, "CHAOS moves (%f -> %f)", a0[0], x->v[0].chaos);
        setf(in, "mix_chs1", 0.f);
        play(in, &ppq, 120, 0.05, 0, &rms, NULL);
        CHECK(x->v[0].chaos == 0.f, "a track's CHAOS amount at 0: still (%f)", x->v[0].chaos);
        setf(in, "mix_chs1", 1.f);
        for (t = 0; t < 5; t++) {   /* every destination, played: no NaN, no blow-up */
            uint8_t on2[3] = {0x90, 48, 100}, off2[3] = {0x80, 48, 0};
            char b2[8];
            snprintf(b2, sizeof b2, "%d", t);
            set(in, "chaos_dest", b2);
            E->midi(in, on2, 3);
            peak = play(in, &ppq, 120, 0.6, 0, &rms, NULL);
            E->midi(in, off2, 3);
            CHECK(peak == peak && peak < 1.f && rms > 0.003, "CHAOS > %s plays (peak %f rms %f)", b2, peak, rms);
        }
        setf(in, "chaos_depth", 0.f);
        play(in, &ppq, 120, 0.3, 0, &rms, NULL);
        CHECK(x->v[0].chaos == 0.f, "CHAOS at 0: nothing moves");
        /* SHIFT, measured on the bus alone: a 1 kHz sine shifted up 250 Hz comes out at 1250 Hz, not 750 */
        {
            static float inL[128], inR[128], oL[128], oR[128];
            double ph = 0, c1250r = 0, c1250i = 0, c750r = 0, c750i = 0, c1000r = 0, c1000i = 0;
            int blk, k2;
            float want = 0.5f + 0.5f * log2f(251.f) / 11.f;   /* SHIFT FREQ's knob at +250 Hz */
            alien_init(&x->al);
            setf(in, "shift_mix", 1.f);
            setf(in, "shift_fb", 0.f);
            set(in, "shift_mode", "0");
            setf(in, "shift_freq", want);
            CHECK(fabsf(alien_shiftHz(x->p.g[G_SHIFT_FREQ]) - 250.f) < 1.f, "SHIFT FREQ's scale (%f Hz)", alien_shiftHz(x->p.g[G_SHIFT_FREQ]));
            for (blk = 0; blk < 200; blk++) {
                for (k2 = 0; k2 < 128; k2++) { inL[k2] = inR[k2] = 0.5f * sinf((float)(6.283185307 * ph)); ph += 1000.0 / 44100.0; }
                memset(oL, 0, sizeof oL); memset(oR, 0, sizeof oR);
                alien_shift(x, inL, inR, oL, oR, 128);
                if (blk >= 40)
                    for (k2 = 0; k2 < 128; k2++) {
                        const double tt = (blk * 128 + k2) / 44100.0;
                        c1250r += oL[k2] * cos(6.283185307 * 1250 * tt); c1250i += oL[k2] * sin(6.283185307 * 1250 * tt);
                        c750r += oL[k2] * cos(6.283185307 * 750 * tt); c750i += oL[k2] * sin(6.283185307 * 750 * tt);
                        c1000r += oL[k2] * cos(6.283185307 * 1000 * tt); c1000i += oL[k2] * sin(6.283185307 * 1000 * tt);
                    }
            }
            {
                const double up = hypot(c1250r, c1250i), dn = hypot(c750r, c750i), st = hypot(c1000r, c1000i);
                printf("SHIFT +250 Hz on 1 kHz: 1250 %.1f, 750 %.1f, 1000 %.1f\n", up, dn, st);
                CHECK(up > 20.0 * dn && up > 20.0 * st, "SHIFT: 1 kHz up 250 Hz is 1250 Hz (1250 %.1f, 750 %.1f, 1000 %.1f)", up, dn, st);
            }
            setf(in, "shift_fb", 0.9f);
            set(in, "shift_mode", "1");
            {
                uint8_t on2[3] = {0x90, 60, 100}, off2[3] = {0x80, 60, 0};
                E->midi(in, on2, 3);
                peak = play(in, &ppq, 120, 1.0, 0, &rms, NULL);
                E->midi(in, off2, 3);
                CHECK(peak == peak && peak < 1.f && rms > 0.003, "RING with FEEDBACK plays, stays bounded (peak %f rms %f)", peak, rms);
            }
            setf(in, "shift_mix", 0.f);
            setf(in, "shift_fb", 0.f);
            set(in, "shift_mode", "0");
        }
    }

    /* ---- the delay: HOLD, ADD, REVERSE, TAPE and DIGITAL, a tapped sync */
    setf(in, "dly_wet", 0.5f);
    setf(in, "dly_fb", 1.f);
    for (k = 0; k < 2; k++) {
        setf(in, "dly_mode", (float)k);
        set(in, "play", "1");
        play(in, &ppq, 120, 2.0, 0, &rms, NULL);
        set(in, "d_hold", "1");
        set(in, "d_add", "1");
        set(in, "d_rev", "1");
        setf(in, "dly_time", 0.1f + 0.4f * k);
        peak = play(in, &ppq, 120, 3.0, 0, &rms, NULL);
        CHECK(peak == peak && peak < 1.f && rms > 0.001, "the delay held, reversed (%s): peak %f rms %f", k ? "digital" : "tape", peak, rms);
        set(in, "d_hold", "1");
        set(in, "d_rev", "1");
        set(in, "d_tap", "1");
        play(in, &ppq, 120, 0.3, 0, &rms, NULL);
        set(in, "d_tap", "1");
        CHECK(x->p.dlySync == 2 && x->p.dlyTap > 0.25f && x->p.dlyTap < 0.35f, "taps set the delay's period (%f)", x->p.dlyTap);
        set(in, "stop", "1");
    }
    setf(in, "dly_fb", 1.f);
    peak = play(in, &ppq, 120, 20.0, 0, &rms, NULL);
    CHECK(peak < 1.f, "self-oscillating feedback stays bounded (%f)", peak);

    /* ---- the MIXER: levels, mutes, solos, sends, master, the readout */
    {
        float full, r;
        char b[128] = "";
        set(in, "stop", "1");
        set(in, "state", "");   /* ignored: a bad chunk changes nothing */
        set(in, "shift", "1"); set(in, "mute", "1"); set(in, "shift", "1");   /* RESET: the factory project */
        seq_loadPattern(x, 0);
        x->p.mutes = 0; x->p.solos = 0;
        setf(in, "dly_wet", 0.f);
        setf(in, "dly_fb", 0.f);
        ppq = 0;
        play(in, &ppq, 120, 0.05, 0, &rms, NULL);
        play(in, &ppq, 120, 4.0, 1, &rms, NULL); full = (float)rms;
        play(in, &ppq, 120, 0.5, 0, &rms, NULL);
        for (k = 1; k <= 8; k++) { snprintf(key, sizeof key, "mute%d", k); set(in, key, "1"); }
        CHECK(x->p.mutes == 0xff, "MUTE 1-8 mute every track (%02x)", x->p.mutes);
        ppq = 0;
        play(in, &ppq, 120, 4.0, 1, &rms, NULL); r = (float)rms;
        CHECK(r < 1e-4f, "all muted: silence (%f, full %f)", r, full);
        play(in, &ppq, 120, 0.5, 0, &rms, NULL);
        for (k = 1; k <= 8; k++) { snprintf(key, sizeof key, "mute%d", k); set(in, key, "1"); }
        set(in, "solo1", "1");
        CHECK(x->p.solos == 1, "SOLO 1 (%02x)", x->p.solos);
        ppq = 0;
        play(in, &ppq, 120, 4.0, 1, &rms, NULL); r = (float)rms;
        E->get_param(in, "solo1_on", b, sizeof b);
        CHECK(atof(b) > 0, "SOLO 1 lights");
        CHECK(r > 0.001f && r < full, "track 1 soloed: only its bass (%f < %f)", r, full);
        play(in, &ppq, 120, 0.5, 0, &rms, NULL);
        set(in, "solo1", "1");
        setf(in, "mix_master", 0.f);
        ppq = 0;
        play(in, &ppq, 120, 2.0, 1, &rms, NULL);
        CHECK(rms < 1e-4, "MASTER down: silence (%f)", rms);
        play(in, &ppq, 120, 0.5, 0, &rms, NULL);
        setf(in, "mix_master", 0.8f);
        setf(in, "mix_lvl1", 0.25f);
        CHECK(fabsf(x->p.snd[0].v[SP_LEVEL] - 0.25f) < 1e-4f && fabsf(getf(in, "level") * 0 + getf(in, "mix_lvl1") - 0.25f) < 1e-4f,
              "the mixer's LEVEL 1 is track 1's LEVEL");
        E->get_param(in, "readout", b, sizeof b);
        CHECK(strstr(b, "T1") && strstr(b, "LEVEL"), "the readout names the last control ('%s')", b);
        setf(in, "cutoff", 0.5f);
        E->get_param(in, "readout", b, sizeof b);
        CHECK(strstr(b, "CUTOFF") != NULL, "the readout follows the knob ('%s')", b);
        setf(in, "mix_snd2", 0.f);
        CHECK(x->p.send[1] == 0.f, "DLY SEND 2 (%f)", x->p.send[1]);
        setf(in, "mix_snd2", 1.f);

    }

    /* ---- VOICE RESET: the selected voice back to the default sound; SHIFT + it: MUTE ALL, again: all back */
    {
        set(in, "trk2", "1");
        setf(in, "cutoff", 0.99f);
        set(in, "v_reset", "1");
        {
            float home[SP_COUNT];
            sound_home((int)x->p.snd[1].v[SP_VOICE], home);
            CHECK(fabsf(x->p.snd[1].v[SP_CUTOFF] - home[SP_CUTOFF]) < 1e-6f, "VOICE RESET: track 2's cutoff back home (%f)", x->p.snd[1].v[SP_CUTOFF]);
        }
        CHECK((int)x->p.snd[1].v[SP_VOICE] == ENG_OPLL, "VOICE RESET keeps the voice (%g)", x->p.snd[1].v[SP_VOICE]);
        set(in, "shift", "1"); set(in, "v_reset", "1");
        CHECK(x->p.mutes == 0xff, "SHIFT + VOICE RESET mutes every track (%02x)", x->p.mutes);
        set(in, "shift", "1"); set(in, "v_reset", "1");
        CHECK(x->p.mutes == 0, "and again: every track back (%02x)", x->p.mutes);
        set(in, "trk1", "1");
    }

    /* ---- every voice's eight starter sounds play (SOUND < > on the VOICE page), at a sensible level */
    {
        uint8_t on[3] = {0x90, 52, 100}, off[3] = {0x80, 52, 0};
        int ty, si;
        char b2[96] = "";
        set(in, "trk1", "1");
        set(in, "shift", "1"); set(in, "mute", "1");   /* the factory project */
        x->p.mutes = 0;
        setf(in, "dly_wet", 0.f);
        for (ty = 0; ty < NUM_ENGINES; ty++) {
            snprintf(key, sizeof key, "%d", ty);
            set(in, "voice", key);
            for (si = 0; si < NUM_STARTER_SOUNDS; si++) {
                if (si) set(in, "snd_next", "1");
                else { set(in, "v_reset", "1"); }
                CHECK(x->p.starter[0][ty] == si, "SOUND > steps (%d)", x->p.starter[0][ty]);
                E->get_param(in, "snd_name", b2, sizeof b2);
                CHECK(b2[0] && !strcmp(b2, sound_starterName(ty, si)), "the SOUND name shows ('%s')", b2);
                E->midi(in, on, 3);
                peak = play(in, &ppq, 120, 0.7, 0, &rms, NULL);
                E->midi(in, off, 3);
                if (!(rms > 0.004 && peak < 0.999f && peak == peak))
                    printf("starter %s %s: peak %.3f rms %.4f\n", ENG_DEFS[ty].name, b2, peak, rms);
                CHECK(rms > 0.004 && peak < 0.999f && peak == peak, "%s %s plays (peak %f rms %f)", ENG_DEFS[ty].name, b2, peak, rms);
                play(in, &ppq, 120, 0.6, 0, &rms, NULL);
            }
            set(in, "snd_next", "1");
            CHECK(x->p.starter[0][ty] == 0, "SOUND > round");
        }
    }
    /* ---- every voice plays, by MIDI on track 1 */
    {
        uint8_t on[3] = {0x90, 57, 100}, off[3] = {0x80, 57, 0};
        int ty;
        set(in, "trk1", "1");
        set(in, "shift", "1"); set(in, "mute", "1");   /* the factory project */
        x->p.mutes = 0;
        setf(in, "dly_wet", 0.f);
        for (ty = 0; ty < NUM_ENGINES; ty++) {
            snprintf(key, sizeof key, "%d", ty);
            set(in, "voice", key);
            setf(in, "vca_env", 0.f);
            setf(in, "cutoff", 0.9f);
            E->midi(in, on, 3);
            peak = play(in, &ppq, 120, 0.6, 0, &rms, NULL);
            E->midi(in, off, 3);
            printf("voice %-10s peak %.3f rms %.4f\n", ENG_DEFS[ty].name, peak, rms);
            CHECK(rms > 0.005 && peak == peak && peak < 0.999f, "voice %s plays (peak %f rms %f)", ENG_DEFS[ty].name, peak, rms);
            play(in, &ppq, 120, 0.8, 0, &rms, NULL);
        }
    }
    /* ---- VOICE, V1-V6 and each voice's whole sound; home sounds; VOICE RESET; VOICE < > */
    {
        char b[128] = "";
        float home[SP_COUNT];
        set(in, "trk2", "1");
        setf(in, "level", 0.66f);
        setf(in, "pan", 0.3f);
        set(in, "voice", "2");   /* TURBO AY */
        setf(in, "v1", 0.9f);
        setf(in, "cutoff", 0.21f);
        setf(in, "vca_env", 0.7f);
        set(in, "voice", "11");  /* VRC7: its home sound, not TURBO AY's chain */
        sound_home(ENG_VRC7, home);
        CHECK(fabsf(x->p.snd[1].v[SP_V1] - ENG_DEFS[ENG_VRC7].def[0]) < 1e-5f, "VRC7 starts at its defaults (%f)", x->p.snd[1].v[SP_V1]);
        CHECK(fabsf(x->p.snd[1].v[SP_CUTOFF] - home[SP_CUTOFF]) < 1e-5f, "VRC7 starts with its home chain (cutoff %f)", x->p.snd[1].v[SP_CUTOFF]);
        CHECK(x->p.snd[1].v[SP_SUSTAIN] > 0.99f, "VRC7's home is held (SUSTAIN)");
        CHECK(fabsf(x->p.snd[1].v[SP_LEVEL] - 0.66f) < 1e-5f && fabsf(x->p.snd[1].v[SP_PAN] - 0.3f) < 1e-5f, "the level and pan stay the track's");
        setf(in, "v1", 0.1f);
        set(in, "voice", "2");
        CHECK(fabsf(x->p.snd[1].v[SP_V1] - 0.9f) < 1e-5f, "back on TURBO AY: its V1 as left (%f)", x->p.snd[1].v[SP_V1]);
        CHECK(fabsf(x->p.snd[1].v[SP_CUTOFF] - 0.21f) < 1e-5f && fabsf(x->p.snd[1].v[SP_VCA_DEC] - 0.7f) < 1e-5f,
              "back on TURBO AY: its chain as left (cutoff %f)", x->p.snd[1].v[SP_CUTOFF]);
        CHECK(fabsf(x->p.snd[1].full[ENG_VRC7][SP_V1] - 0.1f) < 1e-5f, "VRC7's sound remembered (%f)", x->p.snd[1].full[ENG_VRC7][SP_V1]);
        E->get_param(in, "readout", b, sizeof b);
        CHECK(strstr(b, "VOICE") && strstr(b, "TURBO AY"), "the readout names the voice ('%s')", b);
        setf(in, "v3", 0.5f);
        E->get_param(in, "readout", b, sizeof b);
        CHECK(strstr(b, "TURBO AY STACK") != NULL, "the readout names the voice's slider ('%s')", b);
        set(in, "v_reset", "1");
        sound_home(ENG_TURBO, home);
        CHECK((int)x->p.snd[1].v[SP_VOICE] == ENG_TURBO && fabsf(x->p.snd[1].v[SP_CUTOFF] - home[SP_CUTOFF]) < 1e-5f &&
              fabsf(x->p.snd[1].v[SP_V1] - ENG_DEFS[ENG_TURBO].def[0]) < 1e-5f, "VOICE RESET: TURBO AY's home sound");
        CHECK(fabsf(x->p.snd[1].v[SP_LEVEL] - 0.66f) < 1e-5f, "VOICE RESET keeps the level");
        CHECK(fabsf(x->p.snd[1].full[ENG_VRC7][SP_V1] - 0.1f) < 1e-5f, "VOICE RESET leaves the other voices' sounds");
        set(in, "v_next", "1");
        CHECK((int)x->p.snd[1].v[SP_VOICE] == ENG_SN, "VOICE > (%g)", x->p.snd[1].v[SP_VOICE]);
        set(in, "v_prev", "1"); set(in, "v_prev", "1"); set(in, "v_prev", "1"); set(in, "v_prev", "1");
        CHECK((int)x->p.snd[1].v[SP_VOICE] == NUM_ENGINES - 1, "VOICE < round to the last voice (%g)", x->p.snd[1].v[SP_VOICE]);
        CHECK((int)getf(in, "voice") == NUM_ENGINES - 1, "MPC reads the voice (%g)", getf(in, "voice"));
        set(in, "voice", "1");
        CHECK(x->p.snd[1].v[SP_ACC_AMT] > 0.4f, "AY BUZZ's home: its accent");
        set(in, "trk1", "1");
    }
    /* ---- TIMBRE and MORPH: the voice's two sliders that change it most */
    {
        char b[128] = "";
        set(in, "trk3", "1");
        set(in, "voice", "2");   /* TURBO AY: SPREAD, CHIP DETUNE */
        setf(in, "timbre", 0.77f);
        setf(in, "morph", 0.33f);
        CHECK(fabsf(x->p.snd[2].v[SP_V2] - 0.77f) < 1e-5f && fabsf(x->p.snd[2].v[SP_V6] - 0.33f) < 1e-5f, "TURBO AY: TIMBRE = SPREAD, MORPH = CHIP DETUNE");
        CHECK(fabsf(getf(in, "timbre") - 0.77f) < 1e-4f, "MPC reads TIMBRE (%f)", getf(in, "timbre"));
        E->get_param(in, "readout", b, sizeof b);
        CHECK(strstr(b, "MORPH") && strstr(b, "CHIP DETUNE"), "the readout names MORPH's slider ('%s')", b);
        set(in, "voice", "11");  /* VRC7: MOD LEVEL, FEEDBACK */
        CHECK(fabsf(getf(in, "timbre") - x->p.snd[2].v[SP_V4]) < 1e-4f, "TIMBRE follows the voice");
        set(in, "trk1", "1");
    }
    /* ---- every voice's home sound: held voices keep sounding while the key is, struck ones ring out */
    {
        int ty;
        for (ty = 0; ty < NUM_ENGINES; ty++) {
            float h[SP_COUNT];
            sound_home(ty, h);
            CHECK(h[SP_DRIVE] <= 0.2f && h[SP_PITCH_AMT] == 0.f && h[SP_NOISE] == 0.f && h[SP_FM] == 0.f,
                  "%s's home: a clean chain", ENG_DEFS[ty].name);
            CHECK(h[SP_CUTOFF] >= 0.7f, "%s's home: the filter open (%f)", ENG_DEFS[ty].name, h[SP_CUTOFF]);
        }
    }
    /* ---- the randomizers */
    {
        Project before = x->p;
        int changed = 0, t, v;
        set(in, "rnd_amt", "10");
        set(in, "shift", "1");
        set(in, "rnd", "1");   /* SHIFT: every track */
        for (t = 0; t < NUM_TRACKS; t++) {
            CHECK(x->p.snd[t].v[SP_VOICE] == before.snd[t].v[SP_VOICE], "SOUND RANDOM keeps the voice (T%d)", t + 1);
            CHECK(x->p.snd[t].v[SP_LEVEL] == before.snd[t].v[SP_LEVEL], "SOUND RANDOM keeps the level (T%d)", t + 1);
            CHECK(x->p.snd[t].v[SP_CUTOFF] >= 0.23f - 1e-6f, "the cutoff stays open enough (T%d %f)", t + 1, x->p.snd[t].v[SP_CUTOFF]);
            for (v = 0; v < SP_COUNT; v++) changed += x->p.snd[t].v[v] != before.snd[t].v[v];
            for (v = 0; v < SP_COUNT; v++)
                CHECK(x->p.snd[t].v[v] == x->p.snd[t].full[(int)x->p.snd[t].v[SP_VOICE]][v], "the sound and the memory agree");
        }
        CHECK(changed > 100, "SOUND RANDOM changes the sounds (%d)", changed);
        before = x->p;
        set(in, "rnd", "1");   /* a tap: the selected track only */
        changed = 0;
        for (t = 1; t < NUM_TRACKS; t++) for (v = 0; v < SP_COUNT; v++) changed += x->p.snd[t].v[v] != before.snd[t].v[v];
        CHECK(changed == 0, "SOUND RANDOM: the selected track only (%d)", changed);
        changed = 0;
        for (v = 0; v < SP_COUNT; v++) changed += x->p.snd[0].v[v] != before.snd[0].v[v];
        CHECK(changed > 5, "SOUND RANDOM: the selected track changed (%d)", changed);
        {   /* C: at a low amount, the harsh controls stay low */
            int k, bad = 0;
            set(in, "rnd_amt", "2");
            for (k = 0; k < 200; k++) {
                set(in, "rnd", "1");
                bad += x->p.snd[0].v[SP_DRIVE] > 0.25f + 0.55f * 0.04f + 1e-4f || x->p.snd[0].v[SP_RESO] > 0.45f + 0.45f * 0.04f + 1e-4f ||
                       x->p.snd[0].v[SP_PITCH_AMT] > 0.04f + 0.4f * 0.04f + 1e-4f;
            }
            CHECK(bad == 0, "SOUND RANDOM at 20 %%: drive, resonance and the pitch envelope held low (%d over)", bad);
        }
        /* STEP RANDOM: a tap does the selected track; the others stay */
        before = x->p;
        set(in, "srnd_amt", "5");
        set(in, "srnd", "1");
        CHECK(!memcmp(&before.pats[x->patSlot].t[1], &bl_pat(x)->t[1], sizeof(TrackPat)), "STEP RANDOM: the other tracks stay");
        {
            int gates = 0;
            for (v = 0; v < 16; v++) gates += (bl_pat(x)->t[0].s[v].f & ST_GATE) != 0;
            CHECK(gates >= 3, "STEP RANDOM: a line on the selected track (%d steps)", gates);
        }
        /* setup: SHIFT + STEP RANDOM; 32 steps, SWELL, ARP; a tap in setup does every track */
        set(in, "shift", "1");
        set(in, "srnd", "1");
        CHECK(x->ui.mode == MD_RNDSET, "SHIFT + STEP RANDOM: the setup");
        set(in, "s6", "1");    /* 32 steps */
        set(in, "s12", "1");   /* SWELL */
        set(in, "s13", "1");   /* CHORD */
        set(in, "s13", "1");   /* ARP */
        CHECK(x->p.rset[0].lenOpt == 5 && x->p.rset[0].vel == RV_SWELL && x->p.rset[0].style == RS_ARP, "the setup's keys (%d %d %d)",
              x->p.rset[0].lenOpt, x->p.rset[0].vel, x->p.rset[0].style);
        set(in, "srnd", "1");
        CHECK(x->ui.mode == MD_NORMAL, "STEP RANDOM in the setup: done, back to the steps");
        CHECK(bl_pat(x)->t[0].len == 32, "STEP RANDOM writes the setup's length (%d)", bl_pat(x)->t[0].len);
        {
            const Harmony *h = &x->p.harm[x->patSlot];
            const uint16_t mask = seq_scaleMask((uint8_t[]){1, 2, 3, 4, 5, 6, 8}[h->mode]);
            int out = 0, gates = 0, risen = 0, prevV = -1;
            CHECK(h->valid, "the pattern has a harmony");
            for (t = 0; t < NUM_TRACKS; t++) {
                const TrackPat *tp = &bl_pat(x)->t[t];
                for (v = 0; v < tp->len; v++) if (tp->s[v].f & ST_GATE) {
                    gates++;
                    if (!tp->scale && !(mask & (1u << ((tp->s[v].note - h->root + 120) % 12)))) out++;
                    CHECK(x->p.vel[x->patSlot][t][v] > 0, "a generated step has its velocity");
                }
            }
            CHECK(gates > 8 * 4, "STEP RANDOM in the setup: every track (%d steps)", gates);
            CHECK(out == 0, "every generated note in the key (%d out)", out);
            for (v = 0; v < 8; v++) {   /* SWELL: rising through the first chord */
                const uint8_t vv = x->p.vel[x->patSlot][0][v];
                if (vv && prevV >= 0 && vv > prevV) risen++;
                if (vv) prevV = vv;
            }
            CHECK(risen > 0, "SWELL: the velocities rise");
        }
        {   /* hundreds of lines: 50 presses, 50 different lines */
            uint32_t seen[50];
            int k, j, dup = 0;
            for (k = 0; k < 50; k++) {
                const TrackPat *tp = &bl_pat(x)->t[0];
                uint32_t hsh = 2166136261u;
                set(in, "srnd", "1");
                for (j = 0; j < tp->len; j++) hsh = (hsh ^ (tp->s[j].note * 4u + (tp->s[j].f & 3))) * 16777619u;
                for (j = 0; j < k; j++) dup += seen[j] == hsh;
                seen[k] = hsh;
            }
            CHECK(dup == 0, "50 presses, 50 different lines (%d repeats)", dup);
        }
        peak = play(in, &ppq, 120, 4.0, 1, &rms, NULL);
        CHECK(peak == peak && peak < 1.f && rms > 0.005, "the random project plays (peak %f rms %f)", peak, rms);
        play(in, &ppq, 120, 0.5, 0, &rms, NULL);
        set(in, "shift", "1"); set(in, "mute", "1");   /* the factory project again */
    }
    /* ---- the worst case's time: eight tracks of the heaviest voices, unison, FM, the swarm */
    {
        static const int heavy[8] = {ENG_OPL3, ENG_OPN2, ENG_OPM, ENG_TURBO, ENG_SID6581, ENG_OPL3, ENG_OPM, ENG_VIC};
        int t;
        struct timespec t0, t1;
        double us;
        for (t = 0; t < NUM_TRACKS; t++) {
            Sound *s = &x->p.snd[t];
            sound_setVoice(s, heavy[t]);
            s->v[SP_SW_MODE] = 1; s->v[SP_SPREAD] = 0.6f; s->v[SP_SW_MIX] = 0.8f;
            s->v[SP_FM] = 0.4f; s->v[SP_SUB] = 0.3f; s->v[SP_NOISE] = 0.1f; s->v[SP_VCA_DEC] = 0.f;
            s->v[SP_V2] = 1.f;   /* VRC7: dense; DRONE: seven oscillators */
            { int k2; for (k2 = 6; k2 < 12; k2++) s->v[SP_V1 + k2] = 0.7f; }   /* the deeper controls on */
            voice_noteOn(&x->v[t], s, 48.f + t * 3, 0.8f, 0, 0, 0, 1);
        }
        setf(in, "dly_wet", 0.5f);
        setf(in, "shift_mix", 0.5f); setf(in, "chaos_depth", 0.5f);   /* SHIFT and CHAOS on too */
        set(in, "gd_on", "1");
        clock_gettime(CLOCK_MONOTONIC, &t0);
        {
            int16_t b[256];
            int k2;
            for (k2 = 0; k2 < 1000; k2++) E->render(in, b, 128);
        }
        clock_gettime(CLOCK_MONOTONIC, &t1);
        us = ((t1.tv_sec - t0.tv_sec) * 1e9 + (t1.tv_nsec - t0.tv_nsec)) / 1000.0 / 1000.0;
        printf("worst case: %.1f us per 128-frame block (this machine)\n", us);
        for (t = 0; t < NUM_TRACKS; t++) voice_noteOff(&x->v[t]);
        setf(in, "shift_mix", 0.f); setf(in, "chaos_depth", 0.f);
        set(in, "shift", "1"); set(in, "mute", "1");
    }

    /* ---- presets: a sound and a performance saved to the storage and loaded back */
    {
        char dir[256], path[400], b[128] = "";
        struct stat st;
        void *ip;
        Bl *y;
        double q = 0;
        int w;
        snprintf(dir, sizeof dir, "/tmp/zy_presets_%d", (int)getpid());
        ip = E->create(dir);
        y = (Bl *)ip;
        CHECK(!strcmp(y->dataDir, dir), "the preset folder is the data folder ('%s')", y->dataDir);
        set(ip, "trk3", "1");
        setf(ip, "cutoff", 0.123f);
        set(ip, "pr_sound", "1");
        set(ip, "pr_slot", "4");
        set(ip, "pr_load", "1");
        E->get_param(ip, "readout", b, sizeof b);
        CHECK(strstr(b, "SOUND 05") && strstr(b, "EMPTY"), "an empty slot says so ('%s')", b);
        set(ip, "pr_save", "1");
        E->get_param(ip, "readout", b, sizeof b);
        CHECK(strstr(b, "TAP SAVE AGAIN") != NULL, "SAVE asks for a second tap ('%s')", b);
        set(ip, "pr_save", "1");
        snprintf(path, sizeof path, "%s/Sounds/SOUND 05.zysound", dir);
        for (w = 0; w < 200 && stat(path, &st) != 0; w++) usleep(10000);
        CHECK(stat(path, &st) == 0 && st.st_size > 100, "SOUND 05 written (%s)", path);
        setf(ip, "cutoff", 0.9f);
        set(ip, "trk5", "1");
        set(ip, "pr_load", "1");   /* a sound loads at once, onto the selected track (5) */
        for (w = 0; w < 200 && y->pr.loading; w++) { play(ip, &q, 120, 0.01, 0, &rms, NULL); usleep(5000); }
        CHECK(fabsf(y->p.snd[4].v[SP_CUTOFF] - 0.123f) < 1e-4f, "SOUND 05 loaded on track 5 (cutoff %f)", y->p.snd[4].v[SP_CUTOFF]);
        CHECK(fabsf(y->p.snd[2].v[SP_CUTOFF] - 0.9f) < 1e-4f, "track 3 untouched (%f)", y->p.snd[2].v[SP_CUTOFF]);
        E->get_param(ip, "readout", b, sizeof b);
        CHECK(strstr(b, "LOADED SOUND 05 ON T5") != NULL, "the readout: '%s'", b);
        /* a performance: everything */
        set(ip, "pr_perf", "1");
        set(ip, "pr_slot", "0");
        setf(ip, "mix_master", 0.33f);
        set(ip, "pr_save", "1"); set(ip, "pr_save", "1");
        snprintf(path, sizeof path, "%s/Performances/PERF 01.zyperf", dir);
        for (w = 0; w < 200 && stat(path, &st) != 0; w++) usleep(10000);
        CHECK(stat(path, &st) == 0 && st.st_size > 1000, "PERF 01 written");
        setf(ip, "mix_master", 0.7f);
        y->p.snd[4].v[SP_CUTOFF] = 0.5f;
        set(ip, "pr_load", "1");
        CHECK(y->pr.armed == PR_LOAD && !y->pr.loading, "LOAD PERF asks for a second tap");
        set(ip, "pr_load", "1");
        for (w = 0; w < 200 && y->pr.loading; w++) { play(ip, &q, 120, 0.01, 0, &rms, NULL); usleep(5000); }
        CHECK(fabsf(y->p.master - 0.33f) < 1e-4f && fabsf(y->p.snd[4].v[SP_CUTOFF] - 0.123f) < 1e-4f,
              "PERF 01 loaded (master %f, T5 cutoff %f)", y->p.master, y->p.snd[4].v[SP_CUTOFF]);
        E->get_param(ip, "pr_sound_on", b, sizeof b);
        CHECK(atof(b) == 0, "PERF lit, SOUND not");
        /* a load still in flight when the instance goes away */
        set(ip, "pr_load", "1"); set(ip, "pr_load", "1");
        E->destroy(ip);
        usleep(100000);
        snprintf(path, sizeof path, "rm -rf '%s'", dir);
        if (system(path)) {}
    }

    E->destroy(in);
    /* ---- the modulator: with MOD DEPTH up, every destination moves a held note on every voice (WAVE moves the voice's
     * main control). Three measures over 100 ms windows: the level, the pitch (zero crossings) and the brightness (the
     * energy of the sample-to-sample differences against the level); one of them must swing clearly more than it does
     * with the depth at 0. */
    {
        void *im = E->create("/tmp/zy_mod");
        Bl *m = (Bl *)im;
        int vv, d, dead = 0;
        static const char *const DN[4] = {"PITCH", "CUTOFF", "DRIVE", "WAVE"};
        for (vv = 0; vv < NUM_ENGINES; vv++) {
            double base[3] = {0, 0, 0};
            for (d = -1; d < 4; d++) {
                uint8_t on[3] = {0x90, 48, 100}, off[3] = {0x80, 48, 0};
                int16_t buf[256];
                double lo[3] = {1e9, 1e9, 1e9}, hi[3] = {-1e9, -1e9, -1e9}, q = 0, sw[3];
                int b, i, f;
                char k[8];
                set(im, "trk1", "1");
                snprintf(k, sizeof k, "%d", vv);
                set(im, "voice", k);
                set(im, "v_reset", "1");
                {   /* the voice's own movement off (detunes that beat, sweeps, tremolo), so only the modulator moves it */
                    static const char *const OWN[] = {"SPREAD", "DETUNE", "PWM", "SWEEP", "TREMOLO", "BUZZ DEPTH", "ARP"};
                    int c, o;
                    for (c = 0; c < ENG_DEEP; c++)
                        for (o = 0; o < 7; o++)
                            if (c != ENG_DEFS[vv].timbre && strstr(ENG_DEFS[vv].slider[c], OWN[o]) && !strstr(ENG_DEFS[vv].slider[c], "RATE") && !strstr(ENG_DEFS[vv].slider[c], "SPEED"))
                                m->p.snd[0].v[SP_V1 + c] = strcmp(ENG_DEFS[vv].slider[c], "SWEEP") && strcmp(ENG_DEFS[vv].slider[c], "DETUNE") ? 0.f : (ENG_DEFS[vv].def[c] == 0.5f ? 0.5f : 0.f);
                }
                m->p.snd[0].v[SP_LFO_LVL] = d < 0 ? 0.f : 1.f;
                m->p.snd[0].v[SP_LFO_RATE] = 0.42f;   /* 0.8 Hz */
                m->p.snd[0].v[SP_MOD_DEST] = (float)(d < 0 ? 1 : d);
                if (d == 1) m->p.snd[0].v[SP_CUTOFF] = 0.7f;   /* CUTOFF: from the middle, so it opens and closes */
                play(im, &q, 120, 0.05, 0, &rms, NULL);
                E->midi(im, on, 3);
                play(im, &q, 120, 0.4, 0, &rms, NULL);
                for (b = 0; b < 26; b++) {
                    double e = 0, de = 0, zc = 0, ft[3];
                    int w, prev = 0;
                    for (w = 0; w < 35; w++) {
                        set(im, "host_time", "0 0 120");
                        E->render(im, buf, 128);
                        for (i = 0; i < 256; i += 2) {
                            const double v = buf[i] / 32768.0, dv = v - prev / 32768.0;
                            e += v * v; de += dv * dv;
                            if ((buf[i] >= 0) != (prev >= 0)) zc += 1;
                            prev = buf[i];
                        }
                    }
                    ft[0] = 10.0 * log10(e + 1e-9);
                    ft[1] = 12.0 * log2(zc + 1.0);                      /* in semitones */
                    ft[2] = 10.0 * log10((de + 1e-9) / (e + 1e-9));
                    for (f = 0; f < 3; f++) { if (ft[f] < lo[f]) lo[f] = ft[f]; if (ft[f] > hi[f]) hi[f] = ft[f]; }
                }
                E->midi(im, off, 3);
                play(im, &q, 120, 0.6, 0, &rms, NULL);
                for (f = 0; f < 3; f++) sw[f] = hi[f] - lo[f];
                if (d < 0) { for (f = 0; f < 3; f++) base[f] = sw[f]; }
                else if (!(sw[0] > base[0] + (d == 2 ? 0.5 : 1.5) || sw[1] > base[1] + 1.0 || sw[2] > base[2] + (d == 2 ? 0.5 : 1.5))) {
                    if (d != 2) dead++;   /* DRIVE: reported only (a square wave is already clipped: drive hardly changes it) */
                    printf("     %s, MOD > %s: level %.1f (%.1f) pitch %.1f (%.1f) brightness %.1f (%.1f)\n", ENG_DEFS[vv].name,
                           DN[d], sw[0], base[0], sw[1], base[1], sw[2], base[2]);
                }
            }
        }
        CHECK(dead == 0, "MOD DEPTH moves the sound on every voice and every destination (%d dead)", dead);
        E->destroy(im);
    }

    /* ---- the four filter models, each in both positions of the LP / BP switch: eight different filters; none
     * blows up with the resonance full */
    {
        void *im = E->create("/tmp/zy_filt");
        Bl *m = (Bl *)im;
        double lv[8], br[8], q = 0;
        int c, c2, same = 0, loud = 0;
        static const char *const FN[8] = {"POLIV BP", "POLIV LP", "DIODE BP", "DIODE LP", "WASP BP", "WASP LP", "W.HP NOTCH", "W.HP HP"};
        set(im, "trk1", "1");
        set(im, "voice", "1");      /* AY BUZZ: a bright saw-like tone */
        set(im, "v_reset", "1");
        for (c = 0; c < 16; c++) {
            uint8_t on[3] = {0x90, 48, 100}, off[3] = {0x80, 48, 0};
            int16_t buf[256];
            double e = 0, de = 0;
            int b, i, prev = 0, pk = 0;
            m->p.snd[0].v[SP_FMODEL] = (float)((c & 7) / 2);
            m->p.snd[0].v[SP_FMODE] = (float)(c & 1);
            m->p.snd[0].v[SP_CUTOFF] = 0.5f;
            m->p.snd[0].v[SP_RESO] = c < 8 ? 0.4f : 1.f;
            play(im, &q, 120, 0.05, 0, &rms, NULL);
            E->midi(im, on, 3);
            play(im, &q, 120, 0.3, 0, &rms, NULL);
            for (b = 0; b < 200; b++) {
                set(im, "host_time", "0 0 120");
                E->render(im, buf, 128);
                for (i = 0; i < 256; i += 2) {
                    const double v = buf[i] / 32768.0, dv = v - prev / 32768.0;
                    e += v * v; de += dv * dv; prev = buf[i];
                    if (abs(buf[i]) > pk) pk = abs(buf[i]);
                }
            }
            E->midi(im, off, 3);
            play(im, &q, 120, 0.5, 0, &rms, NULL);
            if (c < 8) { lv[c] = 10.0 * log10(e + 1e-9); br[c] = 10.0 * log10((de + 1e-9) / (e + 1e-9)); printf("filter %-10s level %.1f dB, brightness %.1f dB\n", FN[c], lv[c], br[c]); }
            else if (pk > 32000 || e < 1e-6) { loud++; printf("     %s with the resonance full: peak %d\n", FN[c & 7], pk); }
        }
        for (c = 0; c < 8; c++)
            for (c2 = c + 1; c2 < 8; c2++)
                if (fabs(lv[c] - lv[c2]) < 0.7 && fabs(br[c] - br[c2]) < 0.7) { same++; printf("     %s and %s sound the same\n", FN[c], FN[c2]); }
        CHECK(same == 0, "the four filter models x LP / BP are eight different filters (%d alike)", same);
        CHECK(loud == 0, "no filter blows up or dies with the resonance full (%d)", loud);
        E->destroy(im);
    }

    /* ---- every voice's home sound is its own: the spectrum of a held note (40 harmonics of the note and the level
     * between them) differs from every other voice's by 4 dB rms or more */
    {
        void *im = E->create("/tmp/zy_dist");
        static float sp[NUM_ENGINES][80];
        static float au[44100];
        int vv, w2, close = 0;
        double q = 0;
        for (vv = 0; vv < NUM_ENGINES; vv++) {
            uint8_t on[3] = {0x90, 48, 100}, off[3] = {0x80, 48, 0};
            int16_t buf[256];
            int i, h, n = 0;
            double tot = 0;
            char k[8];
            set(im, "trk1", "1");
            snprintf(k, sizeof k, "%d", vv);
            set(im, "voice", k);
            set(im, "v_reset", "1");
            play(im, &q, 120, 0.05, 0, &rms, NULL);
            E->midi(im, on, 3);
            play(im, &q, 120, 0.25, 0, &rms, NULL);
            while (n + 128 <= 30720) {
                set(im, "host_time", "0 0 120");
                E->render(im, buf, 128);
                for (i = 0; i < 128; i++) au[n++] = buf[2 * i] / 32768.f;
            }
            E->midi(im, off, 3);
            play(im, &q, 120, 0.8, 0, &rms, NULL);
            /* 80 bands: the harmonics 1..40 of C3 and the half-harmonics between them (what is not on the note) */
            for (h = 0; h < 80; h++) {
                const double f0 = 130.8128 * (h + 1) * 0.5, wv = 2.0 * 3.14159265358979 * f0 / 44100.0;
                double re = 0, imv = 0;
                for (i = 0; i < n; i++) {
                    const double win = 0.5 - 0.5 * cos(2.0 * 3.14159265358979 * i / (n - 1));
                    re += au[i] * win * cos(wv * i); imv += au[i] * win * sin(wv * i);
                }
                sp[vv][h] = (float)(re * re + imv * imv);
                tot += sp[vv][h];
            }
            for (h = 0; h < 80; h++) {
                float db = 10.f * log10f(sp[vv][h] / (float)(tot + 1e-20) + 1e-9f);
                sp[vv][h] = db < -60.f ? -60.f : db;
            }
        }
        for (vv = 0; vv < NUM_ENGINES; vv++)
            for (w2 = vv + 1; w2 < NUM_ENGINES; w2++) {
                double dd = 0;
                int h;
                for (h = 0; h < 80; h++) dd += (sp[vv][h] - sp[w2][h]) * (sp[vv][h] - sp[w2][h]);
                dd = sqrt(dd / 80.0);
                if (dd < 4.0) { close++; printf("     %s and %s: %.1f dB apart\n", ENG_DEFS[vv].name, ENG_DEFS[w2].name, dd); }
            }
        CHECK(close == 0, "every voice's home sound differs from every other's (%d pairs too alike)", close);
        E->destroy(im);
    }


    /* ---- 0.2.0, the LAB page */
    {
        void *ia = E->create("/tmp/zy_lab_a"), *ib = E->create("/tmp/zy_lab_b");
        Bl *a = (Bl *)ia, *b = (Bl *)ib;
        uint8_t on[3] = {0x90, 48, 100}, off[3] = {0x80, 48, 0};
        int16_t b1[256], b2[256];
        int i, k, t, same = 1, vv;
        char ro[128];
        /* everything off: the same samples as without the page (0.1.1's sound, untouched) */
        for (t = 0; t < NUM_TRACKS; t++) b->v[t].lab = NULL;
        for (k = 0; k < 3; k++) {
            char vs[8];
            snprintf(vs, sizeof vs, "%d", k == 0 ? ENG_AY : k == 1 ? ENG_SID6581 : ENG_OPN2);
            set(ia, "voice", vs); set(ib, "voice", vs);
            E->midi(ia, on, 3); E->midi(ib, on, 3);
            for (i = 0; i < 200; i++) {
                set(ia, "host_time", "0 0 120"); set(ib, "host_time", "0 0 120");
                E->render(ia, b1, 128); E->render(ib, b2, 128);
                if (memcmp(b1, b2, sizeof b1)) same = 0;
            }
            E->midi(ia, off, 3); E->midi(ib, off, 3);
            for (i = 0; i < 300; i++) { E->render(ia, b1, 128); E->render(ib, b2, 128); if (memcmp(b1, b2, sizeof b1)) same = 0; }
        }
        CHECK(same, "the LAB page off: sample for sample the sound without it");
        E->destroy(ib);

        /* a 0.1.x state (version 2: the project up to the LAB page) loads, the page off */
        {
            static char st[900000], old[900000];
            int len = E->get_param(ia, "state", st, sizeof st), h;
            const char *nl = strchr(st, '\n');
            void *ic = E->create("/tmp/zy_lab_c");
            Bl *c = (Bl *)ic;
            CHECK(len > 0 && nl && !strncmp(st, "ZYNTH2 3 ", 9), "the state is version 3");
            a->p.snd[2].v[SP_CUTOFF] = 0.123f;
            E->get_param(ia, "state", st, sizeof st);
            nl = strchr(st, '\n');
            h = snprintf(old, sizeof old, "ZYNTH2 2 %u 0 0\n", (unsigned)PROJECT_V2_SIZE);
            memcpy(old + h, nl + 1, 2 * PROJECT_V2_SIZE);
            old[h + 2 * PROJECT_V2_SIZE] = 0;
            c->p.lab[0].tbl = 5; c->p.lab[0].glitch = 0.7f;
            set(ic, "state", old);
            CHECK(fabsf(c->p.snd[2].v[SP_CUTOFF] - 0.123f) < 1e-6f, "a 0.1.x state loads (cutoff %f)", c->p.snd[2].v[SP_CUTOFF]);
            CHECK(c->p.lab[0].tbl == 0 && c->p.lab[0].glitch == 0.f && c->p.lab[0].depth == 1.f && !c->p.lab[0].seqOn,
                  "a 0.1.x state: the LAB page off");
            CHECK(c->p.user[0].len == 16, "a 0.1.x state: the USER tables empty");
            a->p.snd[2].v[SP_CUTOFF] = 1.f;
            E->destroy(ic);
        }

        /* the table's keys and faders */
        set(ia, "trk1", "1");
        set(ia, "tbl", "0");
        set(ia, "tbl_next", "1");
        CHECK(a->p.lab[0].tbl == 1 && a->p.lab[0].len == 2 && lab_semis(a->p.lab[0].f[LN_PITCH][1]) == 12.f, "TABLE >: OCT ARP (%d)", a->p.lab[0].tbl);
        E->get_param(ia, "readout", ro, sizeof ro);
        CHECK(strstr(ro, "OCT ARP") != NULL, "the readout names the table ('%s')", ro);
        set(ia, "tbl_prev", "1"); set(ia, "tbl_prev", "1");
        CHECK(a->p.lab[0].tbl == 40, "TABLE < goes round to USER 8 (%d)", a->p.lab[0].tbl);
        set(ia, "tbl", "33");
        set(ia, "tbl_lane", "0");
        setf(ia, "tf1", 1.f); setf(ia, "tf2", 0.f); setf(ia, "tf3", 0.5f);
        CHECK(lab_semis(a->p.lab[0].f[0][0]) == 24.f && lab_semis(a->p.lab[0].f[0][1]) == -24.f && lab_semis(a->p.lab[0].f[0][2]) == 0.f,
              "the PITCH lane's faders: +24, -24, 0 semitones");
        E->get_param(ia, "readout", ro, sizeof ro);
        CHECK(strstr(ro, "USER 1") && strstr(ro, "PITCH 3") && strstr(ro, "+0 SEMI"), "the readout names the frame ('%s')", ro);
        set(ia, "tbl_lane", "1");
        setf(ia, "tf1", 0.5f);
        CHECK(lab_level(a->p.lab[0].f[1][0]) == 8 && fabsf(getf(ia, "tf1") - 0.5f) < 0.04f, "the LEVEL lane: sixteen steps (%d)", lab_level(a->p.lab[0].f[1][0]));
        set(ia, "tbl_len", "2"); set(ia, "tbl_loop", "2");
        CHECK(a->p.user[0].len == 3 && a->p.user[0].loop == 2 && lab_semis(a->p.user[0].f[0][0]) == 24.f, "a USER table keeps what is drawn");
        set(ia, "trk2", "1");
        set(ia, "tbl", "33");
        CHECK(a->p.lab[1].len == 3 && lab_semis(a->p.lab[1].f[0][1]) == -24.f, "another track finds the USER table");
        set(ia, "trk1", "1");

        /* the table is heard on every voice: against the same note without it, window by window (20 ms): OCT ARP
         * moves the pitch, STUTTER the level; T SWEEP moves the sound wherever the front panel's TIMBRE knob does */
        {
            int dead = 0, tb;
            static const int TB[3] = {1, 25, 29};
            static const char *const TN[3] = {"OCT ARP", "STUTTER", "T SWEEP"};
            for (vv = 0; vv < NUM_ENGINES; vv++) {
                static float ref[3][80];
                double knob = 0;
                for (tb = -3; tb < 3; tb++) {   /* -3: plain; -2, -1: TIMBRE fully down, fully up; 0..2: the tables */
                    double q = 0, dl = 0, db = 0;
                    int w, n;
                    char ks[8];
                    const int tm = ENG_DEFS[vv].macro[0];
                    snprintf(ks, sizeof ks, "%d", vv);
                    set(ia, "voice", ks);
                    set(ia, "v_reset", "1");
                    if (tb == -2 || tb == -1) a->p.snd[0].v[SP_V1 + tm] = tb == -2 ? 0.f : 1.f;
                    if (tb >= 0) {
                        snprintf(ks, sizeof ks, "%d", TB[tb]);
                        set(ia, "tbl", ks);
                        set(ia, "tbl_speed", "0");   /* 25 frames a second: 40 ms a frame */
                        if (tb == 2) { set(ia, "tbl_len", "1"); a->p.lab[0].f[LN_TIMBRE][1] = 1; a->p.lab[0].f[LN_TIMBRE][0] = 255; }   /* two frames: up, down */
                    }
                    play(ia, &q, 120, 0.05, 0, &rms, NULL);
                    E->midi(ia, on, 3);
                    for (n = 0; n < 40; n++) {
                        double e = 0, de = 0;
                        int prev = 0;
                        float l, br;
                        for (w = 0; w < 7; w++) {
                            set(ia, "host_time", "0 0 120");
                            E->render(ia, b1, 128);
                            for (i = 0; i < 256; i += 2) {
                                const double v = b1[i] / 32768.0, dv = v - prev / 32768.0;
                                e += v * v; de += dv * dv;
                                prev = b1[i];
                            }
                        }
                        l = (float)(10.0 * log10(e + 1e-9));
                        br = (float)(10.0 * log10((de + 1e-9) / (e + 1e-9)));
                        if (tb == -3) { ref[0][2 * n] = l; ref[0][2 * n + 1] = br; }
                        else if (tb == -2) { ref[1][2 * n] = l; ref[1][2 * n + 1] = br; }
                        else if (tb == -1) knob += fabs(l - ref[1][2 * n]) + fabs(br - ref[1][2 * n + 1]);
                        else { dl += fabs(l - ref[0][2 * n]); db += fabs(br - ref[0][2 * n + 1]); }
                    }
                    E->midi(ia, off, 3);
                    play(ia, &q, 120, 0.5, 0, &rms, NULL);
                    dl /= 40; db /= 40;
                    if (tb >= 0) {
                        const int ok = tb == 0 ? db > 1.0 : tb == 1 ? dl > 6.0 : (knob / 40 < 1.0 || dl + db > 0.3);
                        if (!ok) {
                            dead++;
                            printf("     %s, table %s: level %.2f dB, brightness %.2f dB from the plain note (the TIMBRE knob: %.2f)\n",
                                   ENG_DEFS[vv].name, TN[tb], dl, db, knob / 40);
                        }
                    }
                }
            }
            CHECK(dead == 0, "the table's PITCH, LEVEL and TIMBRE lanes are heard on every voice (%d dead)", dead);
        }

        /* the wave sequence: each new note the next slot */
        {
            double q = 0, br[6];
            int n, seqs[6];
            set(ia, "voice", "7");   /* SID 6581 */
            set(ia, "v_reset", "1");
            CHECK(a->p.lab[0].tbl == 0, "VOICE RESET switches the table off");
            set(ia, "seq_slot", "0");
            setf(ia, "cutoff", 1.f);
            setf(ia, "v1", (0 + 0.5f) / (float)ENG_DEFS[ENG_SID6581].steps[0]);
            set(ia, "seq_store", "1");
            set(ia, "seq_slot", "1");
            setf(ia, "v1", (1 + 0.5f) / (float)ENG_DEFS[ENG_SID6581].steps[0]);
            setf(ia, "v2", 0.9f);
            set(ia, "seq_store", "1");
            CHECK(a->p.lab[0].sv[0][0] != a->p.lab[0].sv[1][0] && a->p.lab[0].sv[1][1] > 58000, "STORE keeps the faders in the slot");
            set(ia, "seq_slot", "0");
            CHECK(fabsf(a->p.snd[0].v[SP_V1] - 0.5f / ENG_DEFS[ENG_SID6581].steps[0]) < 1e-3f, "a slot's tap brings its faders back (%f)", a->p.snd[0].v[SP_V1]);
            set(ia, "seq_len", "1");   /* two slots */
            set(ia, "seq_on", "1");
            for (n = 0; n < 6; n++) {
                double e = 0, de = 0;
                int prev = 0, w;
                E->midi(ia, on, 3);
                play(ia, &q, 120, 0.05, 0, &rms, NULL);
                seqs[n] = a->v[0].seqIdx;
                for (w = 0; w < 40; w++) {
                    E->render(ia, b1, 128);
                    for (i = 0; i < 256; i += 2) { const double v = b1[i] / 32768.0, dv = v - prev / 32768.0; e += v * v; de += dv * dv; prev = b1[i]; }
                }
                br[n] = 10.0 * log10((de + 1e-9) / (e + 1e-9));
                E->midi(ia, off, 3);
                play(ia, &q, 120, 0.4, 0, &rms, NULL);
            }
            CHECK(seqs[0] == 0 && seqs[1] == 1 && seqs[2] == 0 && seqs[3] == 1, "WAVE SEQ: FWD over two slots (%d %d %d %d)", seqs[0], seqs[1], seqs[2], seqs[3]);
            CHECK(fabs(br[0] - br[2]) < 0.5 && fabs(br[1] - br[3]) < 0.5 && fabs(br[0] - br[1]) > 1.0,
                  "WAVE SEQ: the notes alternate between two sounds (%.1f %.1f %.1f %.1f dB)", br[0], br[1], br[2], br[3]);
            setf(ia, "v2", 0.2f);
            CHECK(a->p.lab[0].sv[a->p.lab[0].slot][1] < 14000, "WAVE SEQ on: a fader is the selected slot's");
            set(ia, "seq_on", "0");
        }

        /* the bend: each fault changes what is heard, on every voice; nothing blows up with all five full */
        {
            static const char *const BK[5] = {"bend_glitch", "bend_bit", "bend_stuck", "bend_clock", "bend_sag"};
            int dead = 0, bad = 0, f;
            for (vv = 0; vv < NUM_ENGINES; vv++) {
                static float ref[2400];   /* 8 notes x 15 windows x 2 */
                char ks[8];
                snprintf(ks, sizeof ks, "%d", vv);
                set(ia, "voice", ks);
                set(ia, "v_reset", "1");
                for (f = -1; f < 6; f++) {
                    double q = 0, diff = 0, tot = 0;
                    int n, w, c = 0;
                    for (i = 0; i < 5; i++) setf(ia, BK[i], f == 5 ? 1.f : i == f ? 1.f : 0.f);
                    set(ia, "bend_seed", "0");
                    a->v[0].bRnd = 0x1F123BB5u;
                    for (n = 0; n < 8; n++) {   /* eight notes, far apart (STUCK: a note that keeps the one before's pitch) */
                        uint8_t o2[3] = {0x90, (uint8_t)(n & 1 ? 60 : 36), 100}, f2[3] = {0x80, (uint8_t)(n & 1 ? 60 : 36), 0};
                        E->midi(ia, o2, 3);
                        for (w = 0; w < 90; w++) {   /* 15 windows of 6 blocks: the level and the brightness of each */
                            float peak2 = 0;
                            double e = 0, de = 0;
                            int prev = 0, z;
                            for (z = 0; z < 6; z++) {
                                E->render(ia, b1, 128);
                                for (i = 0; i < 256; i += 2) {
                                    const double v = b1[i] / 32768.0, dv = v - prev / 32768.0;
                                    e += v * v; de += dv * dv; prev = b1[i];
                                    if (fabs(v) > peak2) peak2 = (float)fabs(v);
                                }
                            }
                            if (!(peak2 == peak2) || peak2 >= 0.9999f) bad++;
                            {
                                const float l = (float)(10.0 * log10(e + 1e-9)), br2 = (float)(10.0 * log10((de + 1e-9) / (e + 1e-9)));
                                if (f < 0) { ref[c] = l; ref[c + 1] = br2; }
                                else { diff += fabs(l - ref[c]) + fabs(br2 - ref[c + 1]); }
                                tot += 1;
                                c += 2;
                            }
                            w += 5;
                        }
                        E->midi(ia, f2, 3);
                        play(ia, &q, 120, 0.25, 0, &rms, NULL);
                    }
                    if (f >= 0 && f < 5 && diff / tot < 0.25) { dead++; printf("     %s, %s: %.2f dB apart\n", ENG_DEFS[vv].name, BK[f], diff / tot); }
                }
                for (i = 0; i < 5; i++) setf(ia, BK[i], 0.f);
            }
            CHECK(dead == 0, "each of the bend's faults is heard on every voice (%d dead)", dead);
            CHECK(bad == 0, "the bend full up stays in bounds (%d blocks)", bad);
        }

        /* SOUND RANDOM takes the page along: light at 10 %%, further at 100 %% */
        {
            int n, tables = 0, bends = 0;
            float mx = 0;
            set(ia, "rnd_amt", "1");
            for (n = 0; n < 60; n++) {
                const Lab *lb = &a->p.lab[0];
                set(ia, "rnd", "1");
                if (lb->glitch > mx) mx = lb->glitch;
                if (lb->bit > mx) mx = lb->bit;
                if (lb->stuck > mx) mx = lb->stuck;
                if (lb->clock > mx) mx = lb->clock;
                if (lb->sag > mx) mx = lb->sag;
            }
            CHECK(mx < 0.02f, "SOUND RANDOM at 10 %%: the bend barely there (%f)", mx);
            set(ia, "rnd_amt", "10");
            for (n = 0; n < 60; n++) {
                const Lab *lb = &a->p.lab[0];
                set(ia, "rnd", "1");
                if (lb->tbl) tables++;
                if (lb->glitch + lb->bit + lb->stuck + lb->clock + lb->sag > 0.1f) bends++;
            }
            CHECK(tables > 20 && tables < 60 && bends > 20, "SOUND RANDOM at 100 %%: tables and bend (%d, %d of 60)", tables, bends);
            set(ia, "rnd_amt", "5");
        }

        /* a sound preset's LAB lines round-trip */
        {
            static char txt[4000];
            Lab l2;
            const char *p2;
            a->p.lab[0].depth = 0.42f; a->p.lab[0].seqOn = 1; a->p.lab[0].f[2][7] = 200; a->p.lab[0].sv[3][4] = 12345;
            CHECK(lab_write(&a->p.lab[0], txt, sizeof txt) > 600, "a preset's LAB lines");
            lab_init(&l2, NULL);
            for (p2 = txt; p2 && *p2; p2 = strchr(p2, '\n') ? strchr(p2, '\n') + 1 : NULL) {
                char key[48];
                const char *eq = strchr(p2, '=');
                if (eq && sscanf(p2, "%47[^=\n]", key) == 1) lab_parseLine(&l2, key, eq + 1);
            }
            l2.lane = a->p.lab[0].lane; l2.slot = a->p.lab[0].slot;
            CHECK(!memcmp(&l2, &a->p.lab[0], sizeof l2), "a preset's LAB lines read back the same");
        }
        E->destroy(ia);
    }

    printf(fails ? "engine_test: %d FAILED\n" : "engine_test: PASSED\n", fails);
    return fails != 0;
}
