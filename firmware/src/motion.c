/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments
 * Drum machine fork: 2026 DEADACTIVE (FREITAKT: 6 tracks; 128 places, the LFOs' copy, FDR8) */
/* MOTION (upstream Felucca 1.0's motion.c, adapted): knob moves recorded per step and played with the pattern.
 * Recording (ui_input.c motion_capture): the selected track armed (song.rec) and playing, a turn of one of its sound
 * knobs (motion_param) stores the knob's value at the nearest step of that track (the one playing, or the next past
 * its half); the same knob and step again: replaced. Not recording, while motion plays: the turn is the new base.
 * Playback (seq.c seq_tick, motion_step): a track with PLAY on entering step s sets the knobs its events at s name
 * (clamped to the knob's range); a value holds until that knob's next event; step 0, STOP and PLAY off put the base
 * back (every knob as set, taken at PLAY). In a block an LFO on a knob holds its modulated copy in t->p and the
 * value it returns to in t->lsave (lfo.c): motion reads and writes the latter (motion_slot).
 * Store: the lock bank (lockbank.c): 1024 events (motion and parameter locks) shared by the 6 tracks (upstream: 64
 * for 4; FDR8..FDRE: 128), sorted, saved as the project's lock bank (FDRF, project.c). The main loop writes with the
 * audio IRQ off; the ISR reads.
 * Parameter locks (spec 2026-10-24): a lock event sets its knob for its own step only, on top of what the knob holds
 * there (the base, or motion's held value; an LFO modulates round it), when the step is on (an off step's locks stay,
 * dormant); entering the next step the knob snaps back to that value (under). Locks play whatever MOTION's PLAY says
 * and MOTION CLEAR leaves them. */
/* (MO_W: lockbank.c) */

static struct {
    lk_bank_t b;                     /* the events and PLAY bits (saved as the project's lock bank) */
    int16_t base[NTRK][P_COUNT];     /* every knob as set, while motion plays */
    uint32_t act[NTRK][MO_W];        /* the knobs motion moved off the base (bit = id) */
    uint8_t base_ok, full;           /* tracks whose base is taken; a turn found no free place (the UI says so) */
    uint32_t lact[NTRK][MO_W];       /* the knobs a lock holds now (this step) */
    int16_t under[NTRK][P_COUNT];    /* .. the value each goes back to */
    uint8_t lfull;                   /* a lock found the bank full (the UI says so) */
} mo;

/* SLIDE (FREITAKT 2.0, Elektron's parameter slide): a step with psl on glides its locked knobs over its length from its
 * own lock to the next ON step's value for that knob (its lock, else the knob's own value under the lock); set where
 * the step's locks apply (motion_step), played by seq.c seq_tick (motion_slide), dropped when the locks let go. Only
 * a continuous knob slides (not MODEL, a list, a switch, a slot or a destination) */
#define PSL_MAX 8u
static struct {
    uint8_t n;                       /* its slides now (0: none) */
    uint8_t to, span, el;            /* the ON step it glides to, the steps there, the steps gone (the empty steps
                                      * between keep the locks: the glide spans them all) */
    uint8_t id[PSL_MAX];
    int16_t a[PSL_MAX], b[PSL_MAX];  /* from (the lock), to */
    int8_t dn;                       /* the note's way: the next ON step's NOTE - this one's (0: no note glide) */
} psl[NTRK];
static int psl_fmt(uint32_t f)       /* 1: a knob of this format glides */
{
    return f != F_ENUM && f != F_ONOFF && f != F_SLOT && f != F_LDEST && f != F_OCT && f != F_MLEN && f != F_STEPS &&
           f != F_NOTE && f != F_LRATE1 && f != F_LRATE2;
}

/* the knobs motion records: the sound and ARP / RTRG (not the model, mute, choke, note, routing, timing, the LFOs' shapes); an LFO's
 * RATE and MORPH, a DEST slot's DEPTH (not its SRC / DEST: routing) */
static int motion_param(uint32_t id)
{
    if (id >= P_LFO1 && id < P_LFO1 + 2u * LF_N) {
        uint32_t f = (id - P_LFO1) % LF_N;
        return f == LF_RATE || f == LF_MORPH || f == LF_DEPTH;
    }
    if (id >= P_LSRC1 && id <= P_LS4DEPTH)
        return id == P_LS3DEPTH || id == P_LS4DEPTH;
    return (id >= P_E0 && id <= P_E7) || id == P_LEVEL || id == P_PAN || (id >= P_DIST && id <= P_REV) ||
           (id >= P_FCUT && id <= P_FDEC) ||                  /* the FILTER's knobs, not its TYPE */
           id == P_SRR || (id >= P_IA && id <= P_IMIX) ||   /* SRR; the INSERT's A B C MIX, not its TYPE */
           (id >= P_SATK && id <= P_SPLAY) ||              /* the SAMPLE model's ATK SUS REL LOOP (SOUND 5/5), PLAY */
           (id >= P_AMODE && id <= P_ARANGE) ||            /* ARP / RTRG: MODE too (a step's own repeats) */
           id == P_NLEN;                                   /* NLEN: a step's own note length */
}
/* the knobs a step can lock: the ones motion records, and MODEL (a machine lock: the step's hit plays that model with
 * the track's knobs, drum_core.c voice_model; motion never records it). ACID is no machine lock's (ACID_MAXTRK, its
 * gate): one in the bank plays the track's own model */
static int lock_param(uint32_t id) { return id == P_MODEL || motion_param(id); }
static int mlock_model(int32_t v) { return v >= 0 && v < (int32_t)NMODELS && v != DM_ACID; }
static int motion_on(uint32_t k) { return (int)((mo.b.on >> k) & 1u); }
static uint32_t motion_count(uint32_t k) { return lk_count(&mo.b, k, LK_MOTION); }   /* track k's motion events */
static int motion_moved(uint32_t k, uint32_t id) { return (int)((mo.act[k][id >> 5] >> (id & 31u)) & 1u); }
static void motion_mark(uint32_t k, uint32_t id) { mo.act[k][id >> 5] |= 1u << (id & 31u); }
static int lock_held(uint32_t k, uint32_t id) { return (int)((mo.lact[k][id >> 5] >> (id & 31u)) & 1u); }

/* knob id of t as it rests: an LFO on it this block keeps that in lsave (lfo.c), else t->p */
static int16_t *motion_slot(track_t *t, uint32_t id)
{
    uint32_t i;
    for (i = 0; i < t->lnum; i++)
        if (t->lpid[i] == id)
            return &t->lsave[i];
    return &t->p[id];
}
static void motion_take_base(uint32_t k)
{
    uint32_t id;
    for (id = 0; id < P_COUNT; id++)
        mo.base[k][id] = *motion_slot(&trk[k], id);
    mo.act[k][0] = mo.act[k][1] = mo.act[k][2] = 0;
    mo.base_ok |= (uint8_t)(1u << k);
}
static void motion_restore(uint32_t k)            /* the moved knobs back to the base (a locked one: after its step) */
{
    uint32_t w, id, bits;
    if (!((mo.base_ok >> k) & 1u))
        return;
    for (w = 0; w < MO_W; w++)                     /* (the moved ones only: a cue's switch runs this in the ISR) */
        for (bits = mo.act[k][w], id = w * 32u; bits; id++)
            if ((bits >> (id & 31u)) & 1u) {
                bits &= ~(1u << (id & 31u));
                if (lock_held(k, id))
                    mo.under[k][id] = mo.base[k][id];
                else
                    *motion_slot(&trk[k], id) = mo.base[k][id];
            }
    mo.act[k][0] = mo.act[k][1] = mo.act[k][2] = 0;
}
/* every knob a lock of track k holds back to its value under the lock (the ISR, or the IRQ off); 1 one was held */
static int lock_release(uint32_t k)
{
    uint32_t w, id, held = 0;
    for (w = 0; w < MO_W; w++) {
        held |= mo.lact[k][w];
        for (id = w * 32u; mo.lact[k][w]; id++)
            if ((mo.lact[k][w] >> (id & 31u)) & 1u) {
                if (id == P_MODEL)
                    mlock_end(&trk[k]);            /* a machine lock: the track's model again (MODEL never moved) */
                else
                    *motion_slot(&trk[k], id) = mo.under[k][id];
                mo.lact[k][w] &= ~(1u << (id & 31u));
            }
    }
    return held != 0;
}

/* ---- the ISR (seq.c) */
static void motion_begin(void)                    /* seq_start: the base of every track */
{
    uint32_t k;
    memset(psl, 0, sizeof psl);                    /* (SLIDE: none) */
    for (k = 0; k < NTRK; k++)
        trk[k].gl16 = 0;
    for (k = 0; k < NTRK; k++) {
        lock_release(k);                           /* (a restart while playing) */
        motion_restore(k);
        motion_take_base(k);
    }
}
static void motion_end(void)                      /* seq_stop: the patch back */
{
    uint32_t k;
    memset(psl, 0, sizeof psl);                    /* (SLIDE: none) */
    for (k = 0; k < NTRK; k++)
        trk[k].gl16 = 0;
    for (k = 0; k < NTRK; k++) {
        lock_release(k);
        motion_restore(k);
    }
    mo.base_ok = 0;
}
/* t enters step s: the last step's locks snap back; with PLAY on, at step 0 the base back; then the knobs its
 * events at s name (motion events with PLAY on; locks when the step is on), found by a binary search (lockbank.c).
 * what: MS_ALL; a nudged step (MICRO, seq.c) splits it: its locks (MS_LOCK) at its hit, the snap back (MS_REL) at the
 * step's start or at an early hit, the motion (MS_MOT) at the step's start (a knob a lock holds then: its value under
 * the lock moves) */
#define MS_REL 1u
#define MS_MOT 2u
#define MS_LOCK 4u
#define MS_ALL 7u
static int lock_get(uint32_t k, uint32_t s, uint32_t id, int16_t *v);
static uint32_t psl_next(const track_t *t, uint32_t s)   /* the ON step after s within LEN (s itself: no other) */
{
    uint32_t len = (uint32_t)clamp(t->p[P_SLEN], 1, NSTEP), j, n;
    for (j = 1; j <= len; j++) {
        n = (s + j) % len;
        if (t->step[n].on)
            return n;
    }
    return s;
}
static void psl_way(track_t *t, uint32_t s, uint32_t ns)   /* SLIDE: the glide's way, s to ns */
{
    uint32_t k = (uint32_t)(t - trk), len = (uint32_t)clamp(t->p[P_SLEN], 1, NSTEP);
    psl[k].to = (uint8_t)ns;
    psl[k].span = (uint8_t)((ns + len - s % len) % len);
    if (!psl[k].span)
        psl[k].span = 1;
    psl[k].el = 0;
}
static void psl_add(track_t *t, uint32_t s, uint32_t id, int16_t from)   /* SLIDE: knob id glides from its lock */
{
    uint32_t k = (uint32_t)(t - trk), ns = psl_next(t, s), j = psl[k].n;
    int16_t v, to;
    to = lock_get(k, ns, id, &v) ? (int16_t)knob_in(track_desc(t, id), v) : mo.under[k][id];
    if (ns == s || to == from)
        return;                                     /* (nothing to glide to) */
    psl_way(t, s, ns);
    psl[k].id[j] = (uint8_t)id;
    psl[k].a[j] = from;
    psl[k].b[j] = to;
    psl[k].n = (uint8_t)(j + 1u);
}
static __attribute__((noinline)) void motion_step(track_t *t, uint32_t s, uint32_t what)
{
    uint32_t k = (uint32_t)(t - trk), i, at = k << 6 | s, moved, play;
    const lk_bank_t *m = &mo.b;
    int on;
    if (what & MS_REL) {
        if ((psl[k].n || psl[k].dn) && s != psl[k].to && !t->step[s].on) {
            psl[k].el++;                            /* (SLIDE: an empty step on the way: the locks hold, gliding) */
            what &= ~MS_REL;
        } else {
            psl[k].n = 0;                           /* (SLIDE: the glide ends with its locks) */
            psl[k].dn = 0;
            t->gl16 = 0;
        }
    }
    if ((what & MS_LOCK) && t->step[s].on && t->step[s].psl && !t->step[s].tie) {   /* SLIDE: the note's glide */
        uint32_t ns = psl_next(t, s);
        int32_t dn = (int32_t)t->step[ns].nt - t->step[s].nt;
        if (ns != s && dn && !t->step[ns].tie) {
            psl_way(t, s, ns);
            psl[k].dn = (int8_t)clamp(dn, -48, 48);
        }
    }
    moved = what & MS_REL ? (uint32_t)lock_release(k) : 0u;
    play = (m->on >> k) & 1u;
    if (play && (what & MS_MOT)) {
        if (!((mo.base_ok >> k) & 1u))
            motion_take_base(k);
        if (!s) {
            moved |= mo.act[k][0] | mo.act[k][1] | mo.act[k][2];
            motion_restore(k);
        }
    }
    i = lk_seek(m, k, s);
    if (i >= m->count || (uint32_t)(m->key[i] >> 7) != at)
        goto done;                                  /* (most steps: no event) */
    on = t->step[s].on;
    for (; i < m->count && (uint32_t)(m->key[i] >> 7) == at; i++) {   /* the step's events: motion before lock */
        uint32_t id = m->key[i] & 127u;
        int lock = lk_is_lock(m, i);
        const param_desc_t *d;
        int16_t *slot;
        if (lock ? !on || !(what & MS_LOCK) : !play || !(what & MS_MOT))
            continue;
        d = track_desc(t, id);
        slot = !lock && lock_held(k, id) ? &mo.under[k][id] : motion_slot(t, id);   /* (MS_ALL: no lock held yet) */
        if (lock) {
            mo.under[k][id] = *slot;
            mo.lact[k][id >> 5] |= 1u << (id & 31u);
            if (id == P_MODEL) {                    /* a machine lock: the hit's model (MODEL itself untouched) */
                t->mlock = (uint8_t)(mlock_model(m->val[i]) ? m->val[i] + 1 : 0);
                continue;
            }
        } else {
            motion_mark(k, id);
        }
        *slot = (int16_t)knob_in(d, m->val[i]);    /* (presets.c: a SLOT's KEY note from before SLOT kept: it plays
                                                     * as it was recorded) */
        moved = 1;
        if (lock && t->step[s].psl && psl[k].n < PSL_MAX && psl_fmt(d->fmt))
            psl_add(t, s, id, *slot);
    }
done:
    if (moved && t->lnum && song.lfo_in) {         /* an LFO holds a knob this block: its copy from the new value, */
        lfo_restore_track(t);                       /* so this step's hit reads it (as lfo_hit does) */
        lfo_track(t, 0);
    }
}

/* SLIDE: t pos samples into its step cur long: its sliding knobs at their share of the way (the ISR, per block) */
static __attribute__((noinline)) void motion_slide(track_t *t, uint32_t pos, uint32_t cur)
{
    uint32_t k = (uint32_t)(t - trk), j, moved = 0;
    uint32_t q;
    int32_t f, g16;
    if (!cur)
        return;
    q = pos >= cur ? 1024u : (uint32_t)(((uint64_t)pos << 10) / cur);   /* this step's part, Q10 */
    q = ((uint32_t)psl[k].el * 1024u + q) / (psl[k].span ? psl[k].span : 1u);   /* (the whole way: every step
                                                                                 * there as long as this) */
    f = (int32_t)(q > 1024u ? 1024u : q);           /* Q10 */
    g16 = (int32_t)psl[k].dn * 16 * f >> 10;        /* (the note's way, 1/16 semitone) */
    for (j = 0; j < psl[k].n; j++) {
        int16_t *slot = motion_slot(t, psl[k].id[j]);
        int32_t dv = ((int32_t)psl[k].b[j] - psl[k].a[j]) * f;
        int16_t v = (int16_t)(psl[k].a[j] + (dv >> 10));
        if (psl[k].id[j] == P_E0 && track_desc(t, P_E0)->fmt == F_SEMI)
            g16 += (dv * 16 >> 10) - (dv >> 10) * 16;   /* (PITCH: its fraction, for a held model) */
        if (*slot != v) {
            *slot = v;
            moved = 1;
        }
    }
    t->gl16 = (int16_t)g16;
    if (moved && t->lnum && song.lfo_in) {          /* (as motion_step: an LFO's copy from the new value) */
        lfo_restore_track(t);
        lfo_track(t, 0);
    }
}

/* ---- the IRQ off (callers) */
static void motion_add(uint32_t k, uint32_t s, uint32_t id, int32_t v)   /* replaces the same place; full: refused */
{
    if (lk_put(&mo.b, lk_key(k, s, id), v, 0) < 0) {   /* (the bank's 1024 shared with the locks) */
        mo.full = 1;
        return;
    }
    mo.b.on |= (uint8_t)(1u << k);
}
static void motion_forget(void)                   /* new knobs (a project load, INIT ALL): nothing to put back */
{
    uint32_t k;
    memset(mo.act, 0, sizeof mo.act);
    memset(mo.lact, 0, sizeof mo.lact);
    for (k = 0; k < NTRK; k++)
        trk[k].mlock = 0;                          /* (the locks let go: no machine lock either) */
    mo.lfull = 0;
    mo.base_ok = 0;
    mo.full = 0;
}
static void motion_rebase(uint32_t k)             /* track k's sound replaced (a model, INIT SND): the new base */
{
    uint32_t id;
    for (id = 0; id < P_COUNT; id++)               /* its locks let go: the model's knobs keep the new model's values,
                                                    * the others go back to theirs */
        if (lock_held(k, id)) {
            if (id == P_MODEL)
                trk[k].mlock = 0;                   /* (a machine lock: the new model at once, drum_set_model's) */
            else if (id < P_E0 || id > P_E7)
                *motion_slot(&trk[k], id) = mo.under[k][id];
            mo.lact[k][id >> 5] &= ~(1u << (id & 31u));
        }
    if (!((mo.base_ok >> k) & 1u))
        return;
    for (id = 0; id < P_COUNT; id++)               /* the knobs the model left alone: back to the patch first, or */
        if (motion_moved(k, id) && (id < P_E0 || id > P_E7))   /* their recorded value would become the patch */
            *motion_slot(&trk[k], id) = mo.base[k][id];
    motion_take_base(k);
}

/* ---- the main loop (they take the IRQ guard) */
/* ui_input.c: knob id of t was just turned (t->p[id] is its new value) */
static void motion_capture(track_t *t, uint32_t id)
{
    uint32_t k = (uint32_t)(t - trk), s, len, cur;
    if (id >= P_COUNT || !motion_param(id))
        return;
    fm1_irq_off();
    if (song.playing && ((song.rec >> k) & 1u) && k == song.sel) {
        len = (uint32_t)clamp(t->p[P_SLEN], 1, NSTEP);
        if (t->seq_pos >= 0x7FFFFFFFu) {
            s = 0;                                 /* PLAY: step 0 comes next */
        } else {
            s = t->seq_idx % len;
            cur = step_samples(t, trk_period(t, t->seq_rem), t->seq_cnt);
            if (t->seq_pos > cur / 2u)
                s = (s + 1u) % len;                /* past the half: the next step */
        }
        if ((mo.base_ok >> k) & 1u)
            motion_mark(k, id);                    /* a STOP before its step still puts the base back */
        motion_add(k, s, id, t->p[id]);
    } else if ((mo.base_ok >> k) & 1u) {
        mo.base[k][id] = t->p[id];                 /* a turn while motion plays: the new base */
    }
    if (lock_held(k, id))
        mo.under[k][id] = t->p[id];                /* a turn during a locked step: what the knob goes back to */
    fm1_irq_on();
}
static void motion_set_play(uint32_t k, int on)   /* the MOTION page's PLAY */
{
    fm1_irq_off();
    if (on) {
        mo.b.on |= (uint8_t)(1u << k);
    } else {
        mo.b.on &= (uint8_t)~(1u << k);
        motion_restore(k);
    }
    fm1_irq_on();
}
static void motion_clear(uint32_t k)              /* track k's motion events gone (its locks kept), its knobs back */
{
    fm1_irq_off();
    motion_restore(k);
    lk_clear_track(&mo.b, k, LK_MOTION);
    mo.b.on &= (uint8_t)~(1u << k);
    mo.full = 0;
    fm1_irq_on();
}

/* ---- parameter locks: the main loop (the IRQ guard taken here) */
static void lock_set(uint32_t k, uint32_t s, uint32_t id, int32_t v)   /* track k's step s locks knob id at v */
{
    fm1_irq_off();
    if (lk_put(&mo.b, lk_key(k, s, id), v, 1) < 0)
        mo.lfull = 1;                              /* the bank full: refused (LOCKS FULL) */
    fm1_irq_on();
}
static int lock_get(uint32_t k, uint32_t s, uint32_t id, int16_t *v)   /* 1: step s of track k locks id (*v) */
{
    int i = lk_find(&mo.b, lk_key(k, s, id), 1);
    if (i < 0)
        return 0;
    *v = mo.b.val[i];
    return 1;
}
/* track k's locks at step s on the knobs in ids (MO_W words; 0: every knob) gone; returns how many */
static uint32_t lock_clear_step(uint32_t k, uint32_t s, const uint32_t *ids)
{
    uint32_t n;
    fm1_irq_off();
    n = lk_clear_step(&mo.b, k, s, ids);
    fm1_irq_on();
    return n;
}
static void lock_clear_track(uint32_t k)          /* track k's locks gone (a held one let go) */
{
    fm1_irq_off();
    lock_release(k);
    lk_clear_track(&mo.b, k, LK_LOCK);
    fm1_irq_on();
}
static uint32_t lock_count(uint32_t k) { return lk_count(&mo.b, k, LK_LOCK); }   /* track k's locks */
/* knob id of track k as set (not a lock's value, nor motion's): the base while motion plays, under a lock now, else
 * the knob */
static int16_t motion_rest(uint32_t k, uint32_t id)
{
    if ((mo.base_ok >> k) & 1u)
        return mo.base[k][id];
    if (lock_held(k, id))
        return mo.under[k][id];
    return *motion_slot(&trk[k], id);
}
