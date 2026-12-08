/* SPDX-License-Identifier: GPL-3.0-only
 * Drum machine fork: 2026 DEADACTIVE */
/* SLIDE's retune (dmodel_t.retune, drum_core.c dv_retune): a sounding voice follows the track's tune. Every model but
 * ACID and CHORD (they follow on their own) has one; a hit slid an octave up mid-note sounds as a fresh hit an octave
 * up (its zero-crossing rate, the tonal ones' increments x 2). One line per test; any failure exits 1. Built with
 * UBSan: a signed overflow aborts. */
#include "drum_host.h"

static int fails;
static int check(const char *what, int ok)
{
    printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok)
        fails++;
    return ok;
}

#define PRE (CTL * 4)                                   /* the slide's moment: 4 blocks into the hit */
#define WIN (FS / 25)                                   /* the window after it: 40 ms */
static int32_t buf[PRE + WIN];

static int follows_alone(uint32_t m) { return m == DM_ACID || m == DM_CHORD; }

static track_t *hit(uint32_t k, uint32_t m, int32_t tune)   /* track k as model m, a hit at tune */
{
    track_t *t = &trk[k];
    old_set_model(t, m);
    t->p[P_E0] = (int16_t)tune;
    t->gl16 = 0;
    drum_play(t, 100, 0);
    return t;
}

static dvoice_t *sounding(track_t *t)
{
    uint32_t i;
    for (i = 0; i < NDV; i++)
        if (t->v[i].active)
            return &t->v[i];
    return &t->v[0];
}

static uint32_t zcr(const int32_t *x, uint32_t n)       /* sign changes (zero runs skipped) */
{
    uint32_t i, c = 0;
    int s = 0;
    for (i = 0; i < n; i++) {
        int si = x[i] > 0 ? 1 : x[i] < 0 ? -1 : 0;
        if (si && s && si != s)
            c++;
        if (si)
            s = si;
    }
    return c;
}

/* the window's zero crossings of model m hit at tune, slid by sl16 at PRE */
static uint32_t run(uint32_t m, int32_t tune, int32_t sl16)
{
    track_t *t;
    host_init();
    t = &trk[0];
    old_set_model(t, m);
    t->p[P_E0] = (int16_t)tune;
    if (m == DM_SDTRX)                                  /* (SNAP's noise doesn't follow the tune, as loud as the
                                                         * sines: their crossings then hang on the sines' phase) */
        t->p[P_E0 + 2] = 0;
    t->gl16 = 0;
    drum_play(t, 100, 0);
    render_track(t, buf, PRE);
    t->gl16 = (int16_t)sl16;
    render_track(t, buf + PRE, WIN);
    return zcr(buf + PRE, WIN);
}

static void test_all_have_retune(void)
{
    uint32_t m, miss = 0;
    for (m = 0; m < NMODELS; m++)
        if (!follows_alone(m) && !DMODELS[m].retune) {
            printf("      no retune: %s\n", DMODELS[m].name);
            miss++;
        }
    check("retune: every model but ACID and CHORD has one", miss == 0);
    check("retune: ACID and CHORD follow on their own (none)", !DMODELS[DM_ACID].retune && !DMODELS[DM_CHORD].retune);
}

/* every model: slid +12 at PRE, its window's crossings nearer a fresh hit at +12 than the unslid hit's (where the
 * tune moves them at all); then a slide down and back, and the extremes, under UBSan */
static void test_zcr(void)
{
    uint32_t m, bad = 0, n = 0;
    for (m = 0; m < NMODELS; m++) {
        double a, b, c;
        if (follows_alone(m))
            continue;
        c = run(m, 0, 0);
        b = run(m, 12, 0);
        a = run(m, 0, 192);
        if (b < 1.15 * c || c < 4)                      /* (the tune doesn't move its crossings: no verdict) */
            continue;
        n++;
        if (!(fabs(log(a / b)) < fabs(log(a / c)) && fabs(log(a / b)) < 0.25)) {
            printf("      %-5s crossings: unslid %.0f, slid %.0f, fresh +12 %.0f\n", DMODELS[m].name, c, a, b);
            bad++;
        }
    }
    printf("      (%u models with a verdict)\n", n);
    check("retune: slid an octave up, a hit's crossings as a fresh hit's an octave up", bad == 0 && n >= 20);
}

static void test_extremes(void)                          /* +-4 octaves of slide on top of +-24, every model */
{
    uint32_t m;
    static const int32_t TU[4] = {24, -24, 24, -24}, SL[4] = {768, -768, -768, 768};
    for (m = 0; m < NMODELS; m++) {
        int j;
        for (j = 0; j < 4; j++) {
            track_t *t;
            host_init();
            t = hit(0, m, TU[j]);
            render_track(t, buf, PRE);
            t->gl16 = (int16_t)SL[j];
            render_track(t, buf, PRE);
            t->gl16 = 0;
            render_track(t, buf, PRE);
        }
    }
    check("retune: +-24 with +-48 semitones of slide, every model, no overflow (UBSan)", 1);
}

/* the tonal ones: the sounding voice's increment x 2 (+-1 %) against an unslid twin's at the same age */
static void test_inc(void)
{
    static const uint32_t M[] = {DM_TOM, DM_CONGA, DM_K808, DM_K909, DM_FM, DM_MEMB, DM_RIM, DM_CLAVE};
    uint32_t j;
    for (j = 0; j < sizeof M / sizeof *M; j++) {
        track_t *a, *b;
        double r;
        char what[96];
        host_init();
        a = hit(0, M[j], 0);
        b = hit(1, M[j], 0);
        render_track(a, buf, PRE);
        render_track(b, buf, PRE);
        a->gl16 = 192;
        render_track(a, buf, CTL * 2);
        render_track(b, buf, CTL * 2);
        r = (double)sounding(a)->inc[0] / sounding(b)->inc[0];
        snprintf(what, sizeof what, "retune: %s's increment x 2 slid an octave (%.4f)", DMODELS[M[j]].name, r);
        check(what, fabs(r - 2.0) < 0.02);
    }
}

static void test_smpl(void)                              /* SAMPL: the playback rate x 2 (if the kit has a sample) */
{
    track_t *a, *b;
    double r;
    host_init();
    a = hit(0, DM_SMPL, 0);
    b = hit(1, DM_SMPL, 0);
    if (!sounding(a)->active) {
        printf("skip  retune: SAMPL (no sample in the host kit)\n");
        return;
    }
    render_track(a, buf, PRE);
    render_track(b, buf, PRE);
    a->gl16 = 192;
    render_track(a, buf, CTL);
    r = (double)(uint32_t)sounding(a)->sv.s[5] / (uint32_t)sounding(b)->sv.s[5];
    check("retune: SAMPL's playback rate x 2 slid an octave", fabs(r - 2.0) < 0.01);
    a->gl16 = 0;
    render_track(a, buf, CTL);
    r = (double)(uint32_t)sounding(a)->sv.s[5] / (uint32_t)sounding(b)->sv.s[5];
    check("retune: SAMPL back where it was slid back", fabs(r - 1.0) < 0.01);
}

static void test_no_slide_no_change(void)              /* no slide: a hit renders as before (retune never called) */
{
    uint32_t m, bad = 0;
    for (m = 0; m < NMODELS; m++) {
        static int32_t x[PRE * 3];
        track_t *t;
        uint32_t i;
        if (follows_alone(m))                           /* (they glide by the 1/16 themselves) */
            continue;
        host_init();
        t = hit(0, m, 5);
        render_track(t, x, PRE * 3);
        host_init();
        t = hit(0, m, 5);
        t->gl16 = 1;                                     /* (1/16 semitone: under dv_retune's threshold) */
        render_track(t, buf, PRE);
        for (i = 0; i < PRE; i++)
            if (buf[i] != x[i])
                break;
        if (i < PRE) {
            printf("      %s differs at %u\n", DMODELS[m].name, i);
            bad++;
        }
    }
    check("retune: a 1/16 semitone glide moves nothing (dv_retune's threshold)", bad == 0);
}

int main(void)
{
    test_all_have_retune();
    test_inc();
    test_smpl();
    test_zcr();
    test_extremes();
    test_no_slide_no_change();
    if (fails) {
        printf("retune_test: %d FAILED\n", fails);
        return 1;
    }
    printf("retune_test: all passed\n");
    return 0;
}
