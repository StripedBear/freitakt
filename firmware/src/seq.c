/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments
 * Drum machine fork: 2026 DEADACTIVE */
/* Drum sequencer and input. 6 tracks (NTRK; FREITAKT, Hortator's 8) x 64 steps (hit / accent / PROB / RATCH),
 * per-track length, division and swing. The white keys F3..D4 hit tracks 1..6 (E4 F4: nothing); MIDI notes play by GLO
 * ROUT (midi_block): NOTE, those on the drum channel hit every track whose NOTE matches; SEL, the selected track,
 * pitched; TRACK, channel 1..6 track 1..6, pitched (channels 7 8: nothing; upstream Felucca's ROUT SEL / CH1-4); an armed track records hits into the nearest step while playing. Runs in the audio ISR
 * before each block (events_block). KEYS (seq_mode 3): the keys play the selected track chromatically (keys_on). */
static volatile uint8_t transport_req;   /* 1 start, 2 stop (from the UI) */
static volatile uint8_t fill_on;         /* REC held off SEQ (ui_input.c rec_fill): FILL steps play, !FILL ones not */
static volatile uint8_t panic_req;       /* bit per track: cut its voices */
#if FELUCCA_BLE
static void bt_midi_out_isr(uint32_t pkt); /* bt_midi.c: what goes to USB MIDI out, to the BLE device too */
static uint32_t bt_link_downs(void);       /* bt_midi.c: the device's links dropped so far (the MIDI KEYBOARD's Offs) */
#define CLK_LINK 4u                       /* G_CLOCK LINK: FM-Link's follower (bt_fml.c) */
static void bt_fml_block(uint32_t n, uint32_t *seq_n);   /* bt_fml.c: FM-Link, CLK INT (leads) / LINK (follows) */
static void bt_fml_adv(void);                           /* .. a MIDI clock's leader: the clock's pulses */
#define CLK_FOLLOWS() (song.g[G_CLOCK] && song.g[G_CLOCK] != (int16_t)CLK_LINK)   /* a MIDI clock (LINK: its own
                                                                                    * clock, held on the leader's) */
#else
#define CLK_FOLLOWS() (song.g[G_CLOCK])
#endif
static uint32_t kb_prev;
/* QUANT (GLOBAL 3/7, spec 2026-10-31 §2): where live recording puts a hit (rec_hit); a device setting (the settings
 * record's palette bits 16..17, project.c), main writes, the ISR reads */
enum { QUANT_16, QUANT_8, QUANT_32, QUANT_OFF, QUANT_N };
static volatile uint8_t rec_quant;
/* the MIDI KEYBOARD (MIDI OUT 4/8 KBD, LOCL; midi_out.c mkb_*): device settings (the settings record's palette bits
 * 18..22 and 23, project.c), main writes, the ISR reads. KBD: 0 OFF, 1 TRK (the selected track's MIDI OUT channel),
 * 2..17 channel 1..16; LOCL OFF: the keys play no internal sound */
static volatile uint8_t mkb_kbd, mkb_local_off;
static uint32_t mkb_keys(uint32_t press, uint32_t rel, int on);   /* midi_out.c: the keys' Note On / Off */
/* live recording (the keys, MIDI notes, the SMC: rec_hit) while the web editor restores (editor_backup.c ed_restoring,
 * ED_RESTORE_LOCK: felucca.c, the editor's host tests): nothing recorded, the hits only play, as the device's other
 * edits are refused meanwhile (ui.c ui_locked) */
#ifdef ED_RESTORE_LOCK
static int ed_restoring(void);
#define REC_LOCKED() ed_restoring()
#else
#define REC_LOCKED() 0
#endif
#define MIC_DUE 1u                               /* track_t.mic (MICRO, seq_tick): the playing step's late hit to come */
#define MIC_EARLY 2u                             /* .. step mic_idx's early hit played (the step before it playing) */
static volatile uint32_t mute_mask;   /* main: GLO's, SEL's, ARP's bits while their combos may take keys (ui_input.c
                                       * mod_input), SEQ's (ui_tools.c), SAVE's
                                       * while the cue map may (cue_input), 0 = none; armed before the button is pressed
                                       * (a key struck with it is the screen's) */
static volatile uint32_t kb_mute;     /* ISR: the keys held that are a combo's (pressed with one of those buttons) */
static volatile uint32_t kb_mute_hit; /* ISR -> main: those presses, until the UI takes them */
static volatile uint32_t kb_mute_up;  /* ISR -> main: their releases (SOLO MOMENTARY: ui_input.c mute_ups) */
static volatile uint32_t keys_arp_btn; /* main: ARP's bit while KEYS is on and ARP's combo may take keys (ui_input.c
                                        * mod_input), 0 = none: ARP held, a white key plays, its roll RTRG (kr.live) */
#define BLACK_MASK 0x252A52Au         /* the 11 black keys' bits */
static volatile uint8_t ml_keys;      /* main: MIDI LEARN is on (ui_learn.c): a PERFORM layer key picks its effect */
static volatile uint32_t ml_kb_hit;   /* ISR -> main: those presses (no effect played), until the UI takes them */
/* key index (0 = F3, the lowest key) of the white keys F3 G3 A3 B3 C4 D4 -> tracks 1..6 (E4 F4, Hortator's
 * tracks 7 and 8: nothing) */
static const uint8_t KEY_TRK_KEY[NTRK] = {0, 2, 4, 6, 7, 9};
/* the STEP grid: steps 1..16 of a bank on the 16 white keys F3 G3 A3 B3 C4 D4 E4 F4 G4 A4 B4 C5 D5 E5 F5 G5
 * (key index from F3); the black keys do nothing there */
static const uint8_t STEP_KEY[16] = {0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26};

static uint32_t trk_index(const track_t *t) { return (uint32_t)(t - trk); }
static uint32_t drum_ch(void) { return (uint32_t)clamp(song.g[G_DRCH], 1, 16) - 1u; }

/* a division (N_DIV id) as num / den beats: ids 0..5 are 1 / DEN (fx.c), the slow ids 6..9 are 2, 4, 8, 16 beats.
 * A step's period carries the remainder of the one before (rem < den), so den steps last exactly num beats: no
 * division drifts against another, or against an external clock (each 1/16 at 120 BPM: 5512, 5513, 5512, 5513) */
static uint32_t div_num_den(uint32_t div, uint32_t *den)
{
    if (div >= 6u && div < 10u) {
        *den = 1u;
        return 1u << (div - 5u);
    }
    *den = DIV_DEN[div % 6u];
    return 1u;
}
static uint32_t div_period(uint32_t div, uint32_t rem)
{
    uint32_t den, num = div_num_den(div, &den);
    return (beat_samples() * num + rem) / den;
}
static uint32_t div_rem_next(uint32_t div, uint32_t rem)
{
    uint32_t den, num = div_num_den(div, &den);
    return (beat_samples() * num + rem) % den;
}
/* track t's DIV as num / den beats: FIT (DIV_FIT..DIV_MAX: F1/2 FBAR F2BR F4BR) spreads its LEN steps over 2, 4, 8,
 * 16 beats (den = LEN: LEN steps last exactly num beats, the remainder carried as for any division); the rest as
 * div_num_den. A LEN change while it plays is the step's den from then on (the step under way too, as a DIV change);
 * a remainder of the old LEN past the new one counts as den - 1 */
static uint32_t trk_num_den(const track_t *t, uint32_t *den)
{
    uint32_t div = (uint32_t)t->p[P_SDIV];
    if (div >= DIV_FIT) {
        *den = (uint32_t)clamp(t->p[P_SLEN], 1, NSTEP);
        return 2u << ((div - DIV_FIT) & 3u);
    }
    return div_num_den(div, den);
}
static uint32_t trk_period(const track_t *t, uint32_t rem)   /* the step's period (rem: the carried remainder) */
{
    uint32_t den, num = trk_num_den(t, &den);
    return (beat_samples() * num + (rem < den ? rem : den - 1u)) / den;
}
static uint32_t trk_rem_next(const track_t *t, uint32_t rem)
{
    uint32_t den, num = trk_num_den(t, &den);
    return (beat_samples() * num + (rem < den ? rem : den - 1u)) % den;
}
static uint32_t trk_div_samples(const track_t *t)   /* its step at the tempo (SWING's measure): fx.c div_samples */
{
    uint32_t div = (uint32_t)t->p[P_SDIV];
    return div >= DIV_FIT ? trk_period(t, 0) : div_samples(div);
}
/* the length of the step played as number cnt since PLAY: SWING (the track's + the global) makes the
 * even steps longer and the odd ones shorter, so every odd step starts late. Counted from PLAY, not from
 * the step index, so a pattern of any length (1, 3, ...) keeps the long / short pairs on the bar. */
static uint32_t step_samples(const track_t *t, uint32_t period, uint32_t cnt)
{
    int32_t sw = track_swing(t) * (int32_t)trk_div_samples(t) / 250;
    return period + (uint32_t)(((cnt ^ t->seq_par) & 1u) ? -sw : sw);
}

/* The global clock (METRO, the bar for MUTE, REPEAT STEP, perform.c, midi_out.c): 1/16s counted on the grid exactly
 * as a 1/16 step track (no track swing) counts its steps: the global swing makes every other 1/16 long; it marks
 * each 1/16 and its half. So a tempo change keeps it on the step tracks' 1/16s. */
#define MUTE_LEAD 256u   /* samples ahead of the bar: the COMP source mute fade (5 ms) and a declick end there */
static struct { uint32_t pos, cnt; uint8_t half, rem, at; } gclk;   /* samples into the 1/16, 1/16s since PLAY, odd 1/32
                                                                      * done; at: a 1/16 started this block (perform.c) */
/* REPEAT STEP (perform.c, the PERFORM layer's track keys): on, the tracks repeating (their steps paused); free, those
 * free-running (stopped), at fpos samples since their last hit; nt / vel, the sound each repeats */
static struct { uint8_t on, free; int8_t nt[NTRK]; uint8_t vel[NTRK]; uint32_t fpos[NTRK]; } rp;
static uint32_t gclk_l16(uint32_t cnt)
{
    uint32_t p16 = div_period(2u, gclk.rem);
    int32_t sw = song.g[G_SWING] * (int32_t)div_samples(2u) / 250;
    return p16 + (uint32_t)((cnt & 1u) ? -sw : sw);
}

static void rep_grid(uint32_t cnt, uint32_t half);   /* REPEAT STEP on the grid (below) */

static void gclk_tick(uint32_t n)
{
    if (!song.playing)
        return;
    gclk.pos += n;
    for (;;) {
        uint32_t l16 = gclk_l16(gclk.cnt);
        int start = gclk.pos == 0x7FFFFFFFu + n;    /* PLAY: the first 1/16 starts in this block */
        if (!start && !gclk.half && gclk.pos >= l16 / 2u) {
            gclk.half = 1;                          /* the 1/16's half */
            if (rp.on)
                rep_grid(gclk.cnt, 1);
            continue;
        }
        if (gclk.pos < l16 && !start)
            break;
        if (!start)
            gclk.rem = (uint8_t)div_rem_next(2u, gclk.rem);
        gclk.pos = start ? (CLK_FOLLOWS() ? gclk.pos - 0x7FFFFFFFu : 0) : gclk.pos - l16;   /* (as seq_tick) */
        gclk.cnt++;
        gclk.half = 0;
        gclk.at = 1;
        if (!(gclk.cnt & 3u)) {                     /* METRO (fx.c metro_block): a quarter, the bar's first accented */
            metro.due = gclk.pos + 1u;
            metro.adv = n;
            metro.bar = !(gclk.cnt & 15u);
        }
        if (rp.on)
            rep_grid(gclk.cnt, 0);
    }
}

/* perform.c: 1 when a 1/16 of the global clock started in this block (read once a block, then cleared) */
static uint32_t seq_16th(void)
{
    uint32_t a = gclk.at;
    gclk.at = 0;
    return a;
}

/* PROB of step s coming up on track t (LEN len): 100 % plays; a percentage plays when the track's next random
 * number is below it; A/B when loop mod B = A - 1 and 1-SHOT on loop 0, loop = steps since PLAY / LEN; FILL while a
 * fill is held, !FILL while none is */
static int step_plays(track_t *t, const step_t *s, uint32_t len)
{
    uint32_t c = s->cond, loop = t->seq_cnt / (len ? len : 1u), a, b;
    if (!c)
        return 1;
    if (c < COND_1SHOT) {
        t->rng = t->rng * 1664525u + 1013904223u;
        return ((t->rng >> 16) * 100u >> 16) < (c - 1u) * 5u;
    }
    if (c == COND_1SHOT)
        return loop == 0u;
    if (c == COND_FILL || c == COND_NFILL)            /* (spec 2026-10-26) */
        return (c == COND_FILL) == (fill_on != 0u);
    cond_ab(c, &a, &b);
    return loop % b == a - 1u;
}


/* ACID's GATE knob: 10..100 % of len (samples) */
static uint32_t acid_gate_len(const track_t *t, uint32_t len)
{
    return len / 100u * (10u + (uint32_t)clamp(t->p[P_E0 + 7], 0, 127) * 90u / 127u);
}

/* drum_core.c drum_hit: a hit no step drives (MIDI, the keys) of a gated model closes its gate after GATE of
 * the track's step at the tempo now, as a step's note does (ACID_LIFE stays the backstop) */
static uint32_t hit_gate_len(const track_t *t)
{
    return acid_gate_len(t, trk_period(t, 0));
}

static uint32_t ar_glen;   /* ARP / RTRG: a roll's hit being played, its gate (samples): smpl_gate_len, ACID; 0 none */
/* dm_sample.c: a SAMPLE hit's gate, one step of the track at the tempo now (a block more: a TIE step at the step's end
 * finds it open) */
static uint32_t smpl_gate_len(const track_t *t) { return ar_glen ? ar_glen : trk_period(t, 0) + CTL; }   /* (a roll's
                                                                                * hit: GATE of its repeat) */

/* the gate of the voice the track's model started closes now (its release); gate_n 0 */
static void acid_gate_off(track_t *t)
{
    const dmodel_t *m = &DMODELS[t->model % NMODELS];
    t->gate_n = 0;
    if (m->gate && t->v[0].active)
        m->gate(t, &t->v[0], 0);
}

/* ---- NLEN (P_NLEN; Model:Cycles' LEN): a step's hit on a gated model (nlen_model: ACID, SAMPL with SUS, CHORD) holds
 * its gate NLEN steps of the track, counted on the track's own steps (DIV, FIT, swing, the tempo as it plays: no
 * drift): held (NL_HOLD) until the last step starts, then closed as a one-step note's is (ACID: GATE of that step;
 * SAMPL, CHORD: that step and a block). INF: held to the track's next hit (or STOP). The next hit on the track ends it
 * (nlen_end), a roll (ARP / RTRG) or a RATCH step plays as before, a SLIDE or a TIE after it (ACID) holds as before.
 * 1 step (0, the default) touches nothing: as before, bit for bit */
#define NL_INF 0xFFu                                /* track_t.nl_left: INF */
#define NL_HOLD 0x7FFFFFF0u                          /* a gate NLEN holds: counted as any (gate_n, a voice's x[1]) */
static const uint8_t NLEN_STEPS[12] = {1, 2, 3, 4, 6, 8, 12, 16, 24, 32, 48, 64};
static uint32_t nlen_steps(const track_t *t)        /* the hit's note length in steps (NL_INF); 1: as before */
{
    uint32_t v = (uint32_t)t->p[P_NLEN];
    if (!v || !nlen_model(voice_model(t)))
        return 1u;
    return v < 12u ? NLEN_STEPS[v] : NL_INF;
}
static void mon_nlen(uint32_t k, uint32_t len);     /* midi_out.c: MIDI OUT, the note's Off len samples on */
static int32_t nl_at;                               /* MICRO: the hit step_fire plays, samples into its step */
static uint8_t nl_pre;                              /* .. 1: an early hit (in the step before its own) */
/* the hit step_fire just played (its voices younger than age a): its gate held n steps */
static void nlen_start(track_t *t, uint32_t n, uint32_t a)
{
    uint32_t i, k = trk_index(t);
    if (n <= 1u)
        return;
    if (DMODELS[t->model % NMODELS].gate) {
        if (t->gate_n == GATE_HELD)
            return;                                 /* (ACID: a SLIDE or the next step's TIE holds it, as before) */
        t->gate_n = NL_HOLD;
    } else {
        for (i = 0; i < NDV; i++)
            if (t->v[i].age > a && smpl_gated(t, &t->v[i])) {
                t->v[i].x[1] = (int32_t)NL_HOLD;
                t->v[i].inc[1] = SH_NLEN | k;
            }
    }
    mon_nlen(k, NL_HOLD);
    t->nl_left = (uint8_t)(n == NL_INF ? NL_INF : n - 1u + nl_pre);
    t->nl_off = nl_at;
}
/* the track's next hit (drum_play), PLAY, STOP: the long note ends (its gate closes: the release) */
static void nlen_end(track_t *t)
{
    if (!t->nl_left)
        return;
    t->nl_left = 0;
    smpl_release(SH_NLEN | trk_index(t));
    mon_nlen(trk_index(t), 0);
    if (t->gate_n != GATE_HELD && t->gate_n > NL_HOLD / 2u)
        t->gate_n = 1;                              /* (ACID: a new hit sets its own) */
}
/* a step of the track starts (cur_len long): the long note's last one closes its gate at its end (MICRO: as far past
 * it as the hit was past its own step's start) */
static __attribute__((noinline)) void nlen_step(track_t *t, uint32_t cur_len)
{
    uint32_t i, k = trk_index(t);
    int32_t e;
    if (t->nl_left == NL_INF || --t->nl_left)
        return;
    if (DMODELS[t->model % NMODELS].gate) {
        if (t->gate_n == GATE_HELD || t->gate_n <= NL_HOLD / 2u)
            return;
        e = (int32_t)acid_gate_len(t, cur_len) + t->nl_off;
        t->gate_n = e > 1 ? (uint32_t)e : 1u;       /* (MIDI OUT's Off follows the gate) */
        return;
    }
    e = (int32_t)cur_len + t->nl_off;
    if (e < 0)
        e = 0;
    for (i = 0; i < NDV; i++)
        if (t->v[i].inc[1] == (SH_NLEN | k) && t->v[i].active) {
            t->v[i].x[1] = e + (int32_t)CTL;        /* (a block more, as a step's gate: a TIE then holds it on) */
            t->v[i].inc[1] = 0;
        }
    mon_nlen(k, (uint32_t)e);
}

/* REPEAT STEP: track k's hit (as drum_hit, at its note and velocity; a gated model's gate closes after GATE) */
static void rep_hit(uint32_t k)
{
    track_t *t = &trk[k];
    drum_play(t, rp.vel[k], rp.nt[k]);
    if (trk_model(t)->gate) {
        t->gate_n = hit_gate_len(t);
        t->slide_in = 0;
    }
}

/* REPEAT STEP, the press: the sound of the step under the playhead (its note, 127 with an accent else 96; PROB and
 * RATCH not looked at); a step off, a TIE: the last note it played at 96. Its roll stops, a
 * gate its steps held closes (they are paused) */
static __attribute__((noinline)) void rep_take(track_t *t, uint32_t k)
{
    uint32_t len = t->p[P_SLEN] > 0 ? (uint32_t)t->p[P_SLEN] : 1u;
    const step_t *s = &t->step[t->seq_idx % len];
    int on = s->on && !s->tie;
    rp.nt[k] = (int8_t)(on ? clamp(s->nt, NT_MIN, NT_MAX) : t->nt);
    rp.vel[k] = (uint8_t)(on && s->acc ? 127u : 96u);
    t->rat_n = 0;
    t->ar.on = 0;
    if (t->gate_n == GATE_HELD)
        acid_gate_off(t);
}

/* REPEAT STEP, each block after the keys and MIDI, before the steps (events_block): the tracks whose key (or learned
 * button) is held, PERFORM on (perf_kill: none). Stopped: free-running at the tempo, the first hit at once (a track
 * held over STOP: a period after it); playing, the grid's (rep_grid). n: the block */
static __attribute__((noinline)) void rep_keys(uint32_t n)
{
    uint32_t want = perf_kill ? 0u : (perf_held >> PF_T1) & ((1u << NTRK) - 1u), nw = want & ~(uint32_t)rp.on, k, per;
    rp.on = (uint8_t)want;
    for (k = 0; k < NTRK; k++)
        if ((nw >> k) & 1u)
            rep_take(&trk[k], k);
    if (song.playing) {
        rp.free = 0;
        return;
    }
    per = beat_samples() >> perf_rate;              /* 1/4 1/8 1/16 1/32 of the beat */
    for (k = 0; k < NTRK; k++) {
        if (!((want >> k) & 1u))
            continue;
        if ((nw >> k) & 1u) {
            rep_hit(k);
            rp.fpos[k] = 0;
        } else if (!((rp.free >> k) & 1u)) {
            rp.fpos[k] = 0;
        }
        rp.fpos[k] += n;                            /* (as seq_tick: the block's end) */
        if (rp.fpos[k] >= per) {
            rp.fpos[k] = rp.fpos[k] - per < per ? rp.fpos[k] - per : 0u;   /* (a shorter rate: from now) */
            rep_hit(k);
        }
    }
    rp.free = (uint8_t)want;
}

/* REPEAT STEP while playing (gclk_tick): the global clock's 1/16 number cnt started (half 0) or its half (1); 1/4 on
 * every 4th 1/16 from PLAY, 1/8 every 2nd, 1/16 each, 1/32 each and each half */
static __attribute__((noinline)) void rep_grid(uint32_t cnt, uint32_t half)
{
    uint32_t r = perf_rate, k;
    if (half ? r != PR_32 : (cnt & (r >= PR_16 ? 0u : (4u >> r) - 1u)) != 0u)
        return;
    for (k = 0; k < NTRK; k++)
        if ((rp.on >> k) & 1u)
            rep_hit(k);
}

/* STOP, PLAY again, a cue's restart: every gated track's note ends, nothing slides into the next step */
static __attribute__((noinline)) void acid_gates_close(void)
{
    uint32_t i;
    for (i = 0; i < NTRK; i++) {
        nlen_end(&trk[i]);                          /* (NLEN: a long note too) */
        acid_gate_off(&trk[i]);
        trk[i].slide_in = 0;
    }
}

/* ARP / RTRG (spec 2026-11-20 "Arp / Retrig"): a track's MODE (P_AMODE; a step's lock too, MODE included) turns a step's
 * hit into a roll: RTRG repeats it, ARP1 plays the step's note spread by CHORD over RANGE octaves in DIR's order (ARP2
 * too: a step has one note; ARP2 the held KEYS: keys_on), a
 * repeat every RATE (a whole note / ARATE_D) of the step as it plays: its swing's long / short steps stretch and squeeze
 * the repeats with them (FIT, any division: RATE's share of the step's own num / den beats), so they stay on the step's
 * grid at any tempo and clock. It runs from the hit until the step ends, through the TIE steps after it, or until the
 * next hit (a rest, a skipped step, REPEAT STEP, a restart: over). FADE ramps each repeat's velocity (- down to
 * silence, + up from quiet to the hit's), GATE a repeat's length for the gated models (ACID's gate, a SAMPL note with
 * SUS). Its knobs as they were at the hit (a locked step's own). The track's voices, as RATCH (which a roll replaces:
 * its RATCH plays one hit). ARP1 / ARP2: a pitched model's only (arp_model; a drum's plays RTRG) */
static const uint8_t ARATE_D[7] = {4, 6, 8, 12, 16, 24, 32};   /* N_ARATE: RATE's repeats a whole note */
static const uint8_t ARP_CHORD[8][4] = {{0}, {0, 7}, {0, 4, 7}, {0, 3, 7}, {0, 5, 7}, {0, 4, 7, 11}, {0, 3, 7, 10},
                                        {0, 4, 7, 10}};   /* N_ACHORD: OCT 5TH MAJ MIN SUS4 MAJ7 MIN7 DOM7 */
static const uint8_t ARP_CN[8] = {1, 2, 3, 3, 3, 4, 4, 4};   /* .. their notes */

/* MODE of the hit to play (its step's locks applied): 0 OFF, 1 RTRG, 2 ARP1, 3 ARP2 (the hit's model a drum: RTRG) */
static uint32_t roll_mode(const track_t *t)
{
    uint32_t m = (uint32_t)clamp(t->p[P_AMODE], 0, 3);
    return m >= 2u && !arp_model(voice_model(t)) ? 1u : m;
}
/* KEYS' roll (live: keys_on, keys_roll): the track whose key holds it, ARP2's held keys (by pitch: key, note), the
 * step clock it is spaced by while stopped (from the press at the tempo; playing: the track's) */
#define KR_N 8u
static struct {
    roll_t r;
    uint8_t trk, n;
    uint8_t key[KR_N];
    int8_t nt[KR_N];
    uint8_t vrem, live;                              /* live: ARP held with the KEYS (keys_live): every key's roll RTRG */
    uint32_t vpos, vcnt;
} kr;
/* the next repeat's place: RATE's share of the playing step (cur_len samples, swung), its remainder carried (fr) */
static void roll_next(roll_t *r, const track_t *t, uint32_t cur_len)
{
    uint32_t den, num = trk_num_den(t, &den), b = (uint32_t)ARATE_D[r->rate % 7u] * num, q, iv;
    if (r->fr >= b)
        r->fr = 0;                                   /* (DIV or LEN changed meanwhile) */
    q = cur_len * 4u * den + r->fr;
    iv = q / b;
    r->fr = q % b;
    r->at += (int32_t)(iv ? iv : 1u);
}
/* the roll's next note: RTRG the hit's; ARP1 the note by CHORD, ARP2 the held keys (kr), over RANGE octaves at its
 * place i (UP, DOWN, UPDN: up and down, the ends once; RND: any), i moved on */
static int32_t roll_note(roll_t *r)
{
    uint32_t c = r->chord, cn, n, per, p, i;
    int32_t o[4];
    if (r->arp == 2u) {
        cn = kr.n;
    } else if (c & 0x80u) {
        cn = chord_notes((int32_t)(c >> 2) & 31, (int32_t)c & 3, o);   /* (a CHORD voice: its own CHORD and INV) */
    } else {
        for (cn = ARP_CN[c & 7u], i = 0; i < cn; i++)
            o[i] = ARP_CHORD[c & 7u][i];
    }
    n = cn * r->range;
    if (!r->arp || !n)
        return r->nt;
    per = r->dir == 2u && n > 1u ? 2u * n - 2u : n;
    p = r->i % per;
    r->i = (uint8_t)((p + 1u) % per);
    if (r->dir == 3u) {
        r->rng = r->rng * 1664525u + 1013904223u;
        i = ((r->rng >> 16) * n) >> 16;
    } else {
        i = r->dir == 1u ? n - 1u - p : p < n ? p : per - p;
    }
    return (r->arp == 2u ? kr.nt[i % cn] : r->nt + o[i % cn]) + 12 * (int32_t)(i / cn);
}
/* FADE: the velocity of the roll's hit k (0: the first), below 1 not played */
static int32_t roll_vel(const roll_t *r)
{
    int32_t v = r->vel, f = r->fade, k = r->k, u;
    if (f >= 0) {
        u = v - v * f / 64 + k * f / 4;
        return u < v ? u : v;
    }
    return v + k * f / 4;
}
/* GATE: a hit's length for the gated models, of the time to the next (iv samples), a block at least */
static uint32_t roll_gate(const roll_t *r, uint32_t iv)
{
    uint32_t g = iv / 100u * r->gate;
    return g > CTL ? g : CTL;
}
/* RATE GATE FADE DIR CHORD RANGE: t's knobs now */
static void roll_knobs(roll_t *r, const track_t *t)
{
    r->fade = (int8_t)clamp(t->p[P_AFADE], -64, 63);
    r->rate = (uint8_t)clamp(t->p[P_ARATE], 0, 6);
    r->gate = (uint8_t)clamp(t->p[P_AGATE], 1, 100);
    r->dir = (uint8_t)clamp(t->p[P_ADIR], 0, 3);
    r->chord = (uint8_t)clamp(t->p[P_ACHORD], 0, 7);
    if (voice_model(t) == DM_CHORD)                  /* CHORD: ARP1 plays its own chord's notes, one by one (0x80 |
                                                      * CHORD << 2 | INV) */
        r->chord = (uint8_t)(0x80u | (uint32_t)clamp(t->p[P_E1], 0, CHORD_NS - 1) << 2 |
                             (uint32_t)clamp(t->p[P_E2], 0, 3));
    r->range = (uint8_t)clamp(t->p[P_ARANGE], 1, 4);
}
/* a roll starts: arp 0 RTRG, 1 ARP1, 2 ARP2; note nt, velocity vel; t's knobs; its first hit next */
static void roll_set(roll_t *r, const track_t *t, uint32_t arp, int32_t nt, uint32_t vel)
{
    r->on = 1;
    r->arp = (uint8_t)arp;
    r->nt = (int8_t)clamp(nt, NT_MIN, NT_MAX);
    r->vel = (uint8_t)vel;
    roll_knobs(r, t);
    r->k = 0;
    r->i = 0;
    r->at = 0;
    r->fr = 0;
}
/* the step's hit is about to play (note nt, velocity *vel): its MODE starts its roll, or none (ARP2: one note, ARP1's);
 * returns the hit's note (ARP's first), *vel FADE's first; ar_glen its gate (the caller clears it) */
static int32_t roll_begin(track_t *t, int32_t nt, uint32_t *vel)
{
    uint32_t m = roll_mode(t);
    int32_t v;
    t->ar.on = 0;
    if (!m)
        return nt;
    roll_set(&t->ar, t, m >= 2u, nt, *vel);
    v = roll_vel(&t->ar);
    *vel = (uint32_t)(v < 1 ? 1 : v);
    t->ar.k = 1;
    {                                                /* NLEN (ACID SAMPL CHORD): the roll goes on that many steps */
        uint32_t nl = nlen_steps(t);
        t->ar.left = (uint8_t)(nl == NL_INF ? 255u : nl - 1u);
    }
    roll_next(&t->ar, t, step_samples(t, trk_period(t, t->seq_rem), t->seq_cnt));
    ar_glen = roll_gate(&t->ar, (uint32_t)t->ar.at);
    chord_one = (uint8_t)(t->ar.arp == 1u && voice_model(t) == DM_CHORD);   /* (ARP1 on CHORD: one note a hit) */
    return roll_note(&t->ar);
}
/* a roll's hit: the next note at FADE's velocity (faded out: none; down: the roll over), the repeat after it placed
 * in the step playing (cur_len), GATE its gate */
static void roll_hit(track_t *t, roll_t *r, uint32_t cur_len)
{
    int32_t at = r->at, v = roll_vel(r), nt = roll_note(r);
    roll_next(r, t, cur_len);
    if (r->k < 255u)
        r->k++;
    if (v < 1) {                                     /* FADE: faded out (down: for good) */
        r->on = (uint8_t)(r->fade > 0);
        return;
    }
    ar_glen = roll_gate(r, (uint32_t)(r->at - at));
    chord_one = (uint8_t)(r->arp == 1u && voice_model(t) == DM_CHORD);   /* (ARP1 on CHORD: one note a hit) */
    drum_play(t, (uint32_t)v, nt);
    if (trk_model(t)->gate) {
        t->gate_n = ar_glen;                         /* ACID: each its gate */
        t->slide_in = 0;
    }
    ar_glen = 0;
}
/* the roll's hits whose time has come (cur_len: the playing step's length); one due past the step's end waits for the
 * next step (a TIE goes on with it) */
static __attribute__((noinline)) void roll_due(track_t *t, uint32_t cur_len)
{
    while (t->ar.on && t->seq_pos < 0x7FFFFFFFu && t->ar.at <= (int32_t)t->seq_pos && t->ar.at < (int32_t)cur_len)
        roll_hit(t, &t->ar, cur_len);
}

/* the step after the playing one (LEN wraps) */
static const step_t *seq_next(const track_t *t)
{
    uint32_t len = t->p[P_SLEN] > 0 ? (uint32_t)t->p[P_SLEN] : 1u;
    return &t->step[(t->seq_idx + 1u) % len];
}

/* the gate of the ACID note just started (hit rat_k of the step's rat_n): GATE of a hit's length, held into the next
 * step (GATE_HELD) by the step's last hit when the step slides or the next is a TIE */
static __attribute__((noinline)) void acid_gate_set(track_t *t, const step_t *next)
{
    if (t->rat_k >= t->rat_n && (t->slide_in || next->tie))
        t->gate_n = GATE_HELD;
    else
        t->gate_n = acid_gate_len(t, t->rat_len / t->rat_n);
}

static void mon_note(track_t *t, uint32_t vel, int legato);   /* midi_out.c: MIDI OUT */

/* a gated model's step (spec §3): TIE holds the sounding note, its gate open through the whole step (the next step
 * decides: a rest closes it, an ON step restarts or glides, a TIE goes on); a slid-into ON step glides, any other ON
 * step restarts; the gate stays open into the next step when this one slides or the next is a TIE. */
static __attribute__((noinline)) void acid_step(track_t *t, const step_t *s, const step_t *next, uint32_t len_s)
{
    const dmodel_t *m = trk_model(t);
    dvoice_t *v = &t->v[0];
    uint32_t len = t->p[P_SLEN] > 0 ? (uint32_t)t->p[P_SLEN] : 1u, held, vel;
    int32_t nt;
    int plays;
    model_follow(t);                                   /* a model changed this block: not its old voice's gate */
    held = v->active && (v->x[2] & 1);
    t->rat_n = 0;
    plays = s->on && !s->tie && step_plays(t, s, len);
    if (s->tie) {                                      /* PROB, RATCH, ACC ignored; after a rest: nothing; a live
                                                        * hit's gate (drum_hit) is not the sequencer's: not extended */
        if (!held || t->gate_n != GATE_HELD)
            return;
        t->slide_in = s->slide;                        /* a TIE with SLIDE glides into the next ON step */
        t->gate_n = GATE_HELD;
        return;
    }
    if (!plays) {                                      /* a rest, or PROB skipped it: a gate the sequencer holds
                                                        * closes; a counting one (a live hit's) ends by itself */
        if (t->gate_n == GATE_HELD)
            acid_gate_off(t);
        t->slide_in = 0;
        return;
    }
    vel = s->acc ? 127u : 96u;
    nt = roll_begin(t, s->nt, &vel);                   /* ARP / RTRG: its roll (ARP's first note, FADE's velocity) */
    t->rat_vel = (uint8_t)vel;
    if (held && t->slide_in) {
        t->nt = (int8_t)clamp(nt, NT_MIN, NT_MAX);
        v->vel = t->rat_vel;                           /* glide reads it: the slid-to step's accent */
        m->glide(t, v);
        mon_note(t, t->rat_vel, 1);                    /* MIDI OUT: legato */
    } else {
        drum_play(t, t->rat_vel, nt);
    }
    t->rat_nt = t->nt;                                 /* the roll's note (rat_due) */
    t->slide_in = s->slide;
    t->rat_n = (uint8_t)(t->ar.on ? 1u : s->rat < 3u ? s->rat + 1u : 4u);   /* (a roll: no RATCH) */
    t->rat_k = 1;
    t->rat_len = len_s;
    acid_gate_set(t, next);
    if (t->ar.on)
        t->gate_n = ar_glen;                           /* a roll's hit: GATE of its repeat, never held */
    else if (t->rat_n == 1u)
        nlen_start(t, nlen_steps(t), 0);               /* NLEN: a long note (a SLIDE, the next TIE: held as before) */
    ar_glen = 0;
}

/* the step that came up: decided once (step_plays), then RATCH hits spread over its length len_s, the first
 * now (rat_due plays the others). A drum's TIE step plays nothing. */
static void step_fire(track_t *t, uint32_t len_s)
{
    const step_t *s = &t->step[t->seq_idx];
    uint32_t len = t->p[P_SLEN] > 0 ? (uint32_t)t->p[P_SLEN] : 1u;
    uint32_t vel, a;
    int32_t nt;
    t->rat_off = 0;                                 /* (a nudged hit's roll: its callers set where it began) */
    if (!s->tie && s->on)
        t->ar.on = 0;                               /* ARP / RTRG: a roll goes on through TIE steps and its NLEN's
                                                     * empty steps (the step change counted them) */
    if ((rp.on >> trk_index(t)) & 1u) {             /* REPEAT STEP holds the track: its steps paused */
        t->rat_n = 0;
        t->ar.on = 0;
        return;
    }
    if (trk_model(t)->gate) {
        acid_step(t, s, seq_next(t), len_s);
        return;
    }
    t->rat_n = 0;
    if (s->tie && !t->ar.on)
        smpl_tie(t, len_s);                         /* (a SAMPLE note with SUS: held through it; a roll's not) */
    if (!s->on || s->tie || !step_plays(t, s, len))
        return;
    vel = s->acc ? 127u : 96u;
    nt = roll_begin(t, s->nt, &vel);                /* ARP / RTRG: its roll (ARP's first note, FADE's velocity) */
    t->rat_vel = (uint8_t)vel;
    a = dvage;
    drum_play(t, vel, nt);
    if (!t->ar.on && !s->rat)
        nlen_start(t, nlen_steps(t), a);            /* NLEN: a long note (not a roll's, nor RATCH's) */
    ar_glen = 0;
    t->rat_nt = t->nt;
    t->rat_n = (uint8_t)(t->ar.on ? 1u : s->rat < 3u ? s->rat + 1u : 4u);   /* (a roll: no RATCH) */
    t->rat_k = 1;
    t->rat_len = len_s;
}

/* the roll's hits whose time has come; one not played before the step ends (the tempo changed) is dropped. MICRO: the
 * roll began rat_off into the playing step (an early hit's: before it, < 0) */
static void rat_due(track_t *t, uint32_t cur_len)
{
    while (t->rat_k < t->rat_n) {
        int32_t at = t->rat_off + (int32_t)(t->rat_k * t->rat_len / t->rat_n);
        if (at > (int32_t)t->seq_pos || at >= (int32_t)cur_len)
            break;
        drum_play(t, t->rat_vel, t->rat_nt);
        t->rat_k++;
        if (trk_model(t)->gate)
            acid_gate_set(t, seq_next(t));          /* ACID: each hit its gate, the last one held when it slides */
    }
}

/* MICRO (spec 2026-10-31 §1): a step's micro, -50..+50 */
static int32_t step_micro(const step_t *s) { return clamp(s->micro, -MICRO_MAX, MICRO_MAX); }

/* live recording: into a step of the track's own grid, as swung, by QUANT (spec 2026-10-31 §2): 1/16 the nearest step
 * (the playing one, or the next one past its middle), micro 0; 1/8 the nearest even step (an odd one's neighbours),
 * micro 0; 1/32 the nearest step, micro 0 or +-50 (the nearest half step); OFF the nearest step, the hit's own offset
 * as its micro (/ 100 of the playing step). The next step: it sounds now, so it must not hit again (rskip); the playing
 * one: its late hit still to come is this one (MIC_DUE off). Returns the step */
static uint32_t rec_hit(track_t *t, uint32_t vel)
{
    uint32_t len = t->p[P_SLEN] > 0 ? (uint32_t)t->p[P_SLEN] : 1u, idx = t->seq_idx % len, pos = t->seq_pos;
    uint32_t period = trk_period(t, t->seq_rem), cur = step_samples(t, period, t->seq_cnt);
    uint32_t q = rec_quant, ahead;
    int32_t off, m = 0;
    if (pos >= 0x7FFFFFFFu) {                       /* PLAY's block: step 0, on it */
        ahead = 1;
        off = 0;
    } else {
        ahead = pos > cur / 2u;
        if (q == QUANT_8 && (idx & 1u)) {           /* an odd step: the even one before, or after (nearer) */
            ahead = 2u * pos + step_samples(t, period, t->seq_cnt - 1u) > cur;
            if (!ahead) {
                idx = idx ? idx - 1u : len - 1u;    /* (past: nothing to skip) */
                pos = 0;
            }
        } else if (q == QUANT_8 && (((idx + 1u) % len) & 1u)) {
            ahead = 0;                              /* an even step, an odd one next: this one */
        }
        off = ahead ? (int32_t)pos - (int32_t)cur : (int32_t)pos;
    }
    if (q == QUANT_OFF)
        m = clamp((off * 100 + (off < 0 ? -(int32_t)cur / 2 : (int32_t)cur / 2)) / (int32_t)cur, -MICRO_MAX, MICRO_MAX);
    else if (q == QUANT_32 && 4 * (off < 0 ? -off : off) > (int32_t)cur)
        m = off < 0 ? -MICRO_MAX : MICRO_MAX;
    if (ahead) {
        idx = (idx + 1u) % len;
        t->rskip = 1;                               /* it sounds now: that step must not hit again */
        t->rskip_idx = (uint8_t)idx;
    } else if (idx == t->seq_idx % len) {
        t->mic &= (uint8_t)~MIC_DUE;
    }
    t->step[idx].micro = (int8_t)m;
    t->step[idx].on = 1;
    t->step[idx].tie = 0;                           /* (a TIE is read first: the hit would never play) */
    t->step[idx].cond = 0;                          /* a recorded step always plays, once */
    t->step[idx].rat = 0;
    if (!trk_model(t)->gate)
        t->step[idx].nt = 0;                        /* a drum's hit sounds at C4 (drum_hit): no NOTE left on the step
                                                     * (KEYS record writes its own after, keys_rec) */
    if (vel > 110u)
        t->step[idx].acc = 1;
    return idx;
}

static void input_hit(track_t *t, uint32_t vel)
{
    if (((song.rec >> trk_index(t)) & 1u) && song.playing && !REC_LOCKED())
        rec_hit(t, vel);
    drum_hit(t, vel);
}

/* KEYS (spec §5; ui.c keys_mode, song.seq_mode 3): the 27 keys a chromatic keyboard of the selected track, F3 = NOTE 53
 * at octave 0 (song.octave -2..+2). kz: the key sounding + 1 (0 none) and its track; live record (Task 2): rec 1 while
 * the key's note is being written, last the step it wrote last, first the step its phrase started on (the TIEs stop
 * there: a note held longer than LEN does not erase itself) */
static struct { uint8_t key, trk, rec, last, first; } kz;
/* KEYS live record of a SAMPL / CHORD note (NLEN, not TIEs: ACID's): the step it went to, where the press was (the
 * track's steps since PLAY, 1/256 into the step); let go, the held length goes to the step as an NLEN lock, handed to
 * the main loop (nlen_rec_poll: the lock bank is the main loop's to write) */
static struct { uint8_t on, trk, idx; uint32_t at; } kn;
static volatile struct { uint8_t on, trk, idx, v; } kn_out;
static uint32_t keys_steps_now(const track_t *t)    /* the track's position: steps since PLAY x 256 */
{
    uint32_t cur, f = 0;
    if (t->seq_pos < 0x7FFFFFFFu) {
        cur = step_samples(t, trk_period(t, t->seq_rem), t->seq_cnt);
        f = t->seq_pos < (1u << 23) ? (t->seq_pos << 8) / (cur ? cur : 1u) : 255u;   /* (a step is < 3 min) */
        if (f > 255u)
            f = 255u;
    }
    return (t->seq_cnt << 8) + f;
}
/* the held note let go (or another took over): its NLEN, the nearest to the steps it was held (1 at least) */
static void keys_nlen_done(void)
{
    const track_t *t = &trk[kn.trk % NTRK];
    uint32_t h = keys_steps_now(t) - kn.at, i, b = 0, d, bd = 0xFFFFFFFFu;
    if (!kn.on)
        return;
    kn.on = 0;
    if (!song.playing || !((song.rec >> kn.trk) & 1u) || h > 0x7FFFFFFFu)
        return;
    for (i = 0; i < 12u; i++) {
        uint32_t s8 = (uint32_t)NLEN_STEPS[i] << 8;
        d = s8 > h ? s8 - h : h - s8;
        if (d < bd) {
            bd = d;
            b = i;
        }
    }
    kn_out.trk = kn.trk;
    kn_out.idx = kn.idx;
    kn_out.v = (uint8_t)b;
    kn_out.on = 1;
}

static int32_t keys_nt(uint32_t key) { return (int32_t)key - 7 + 12 * song.octave; }   /* NOTE - 60 */
/* the note key plays on t (NOTE - 60) into *nt: keys_nt's; a SAMPLE track on PLAY CHOP (dm_sample.c smpl_chop): the 16
 * white keys (STEP_KEY) chops 1..16 = notes C4 + 0..15 on any octave, a black key nothing (0) */
static int keys_note(const track_t *t, uint32_t key, int32_t *nt)
{
    uint32_t i;
    if (voice_model(t) != DM_SMPL || t->p[P_SPLAY] != 1) {   /* (a machine lock's step: the model its hit plays) */
        *nt = clamp(keys_nt(key), NT_MIN, NT_MAX);
        return 1;
    }
    for (i = 0; i < 16u && STEP_KEY[i] != key; i++)
        ;
    *nt = (int32_t)i;
    return i < 16u;
}
static volatile uint8_t keys_chop;                  /* KEYS: the chop a key played last + 1 (the UI says it: ui.c) */
static volatile uint8_t keys_chop_n;                /* .. a count of them (a new press, the same chop again) */

/* the sounding key let go (or a key on another track took over): the note it holds on a gated model ends; a gate the
 * sequencer took over since (counting, or held) is the sequencer's: left alone */
static __attribute__((noinline)) void keys_off(void)
{
    track_t *t = &trk[kz.trk % NTRK];
    if (DMODELS[t->model % NMODELS].gate && t->gate_n == 0u)
        acid_gate_off(t);
    smpl_release(SH_KEYS);                             /* (a SAMPLE note the key held) */
    keys_nlen_done();                                  /* (live record: its NLEN) */
    kz.key = 0;
    kz.rec = 0;
    kr.r.on = 0;                                       /* KEYS' roll: over (its last hit's gate ends as it counts) */
    kr.n = 0;
}

/* KEYS' roll (live ARP / RTRG: keys_on): the step clock it is spaced by, as a step's roll (RATE's share of the step,
 * swung): playing, the track's playing step; stopped, its own from the press (vpos samples into step vcnt) at the
 * tempo. sync: playing, the track's */
static void keys_clock(const track_t *t, int sync)
{
    if (song.playing && t->seq_pos < 0x7FFFFFFFu) {
        kr.vpos = t->seq_pos;
        kr.vcnt = t->seq_cnt;
        kr.vrem = t->seq_rem;
    } else if (sync) {
        kr.vpos = 0;
        kr.vcnt = 0;
        kr.vrem = 0;
    }
}
/* KEYS' roll, each block after the steps (n samples): KEYS off or another track selected: over (the key's note ends);
 * else the hits due in the block play (the knobs as they are now), the next ones counted from the block's end */
static __attribute__((noinline)) void keys_roll(uint32_t n)
{
    track_t *t = &trk[kr.trk % NTRK];
    uint32_t len;
    if (song.seq_mode != 3u || song.sel != kr.trk) {
        keys_off();
        return;
    }
    if (song.playing && t->seq_pos < 0x7FFFFFFFu) {
        keys_clock(t, 0);
    } else {
        kr.vpos += n;
        while (kr.vpos >= (len = step_samples(t, trk_period(t, kr.vrem), kr.vcnt))) {
            kr.vpos -= len;
            kr.vcnt++;
            kr.vrem = (uint8_t)trk_rem_next(t, kr.vrem);
        }
    }
    while (kr.r.on && kr.r.at < (int32_t)n) {
        roll_knobs(&kr.r, t);
        roll_hit(t, &kr.r, step_samples(t, trk_period(t, kr.vrem), kr.vcnt));
    }
    kr.r.at -= (int32_t)n;
}
/* ARP2: a held key into the set (by pitch; KR_N at most: more not heard) / out of it */
static void keys_add(uint32_t key, int32_t nt)
{
    uint32_t i = kr.n;
    if (i >= KR_N)
        return;
    for (; i > 0u && kr.nt[i - 1u] > nt; i--) {
        kr.nt[i] = kr.nt[i - 1u];
        kr.key[i] = kr.key[i - 1u];
    }
    kr.nt[i] = (int8_t)nt;
    kr.key[i] = (uint8_t)key;
    kr.n++;
}
static void keys_del(uint32_t up)
{
    uint32_t i, j = 0;
    for (i = 0; i < kr.n; i++)
        if (!((up >> kr.key[i]) & 1u)) {
            kr.nt[j] = kr.nt[i];
            kr.key[j++] = kr.key[i];
        }
    kr.n = (uint8_t)j;
}

/* KEYS live record (spec §6): the key's note into the nearest step (rec_hit): ON + NOTE; a gated model's key goes on
 * recording while held (TIE, keys_tie), and a key pressed over it (legato) puts SLIDE on its last step. A drum: ON +
 * NOTE only */
static __attribute__((noinline)) void keys_rec(track_t *t, int32_t nt, int legato)
{
    uint32_t idx = rec_hit(t, 100u);
    step_t *s = &t->step[idx];
    int gated = DMODELS[(uint32_t)t->p[P_MODEL] % NMODELS].gate != 0;
    s->nt = (int8_t)clamp(nt, NT_MIN, NT_MAX);
    s->tie = 0;
    s->slide = 0;
    if (gated && legato && kz.rec && kz.last != idx)
        t->step[kz.last % NSTEP].slide = 1;
    if (!legato || !kz.rec)
        kz.first = (uint8_t)idx;                       /* a phrase starts here (a legato note goes on with it) */
    kz.rec = (uint8_t)gated;
    kz.last = (uint8_t)idx;
    keys_nlen_done();                                  /* (a legato key: the note before it ends here) */
    if (!gated && nlen_model((uint32_t)t->p[P_MODEL] % NMODELS)) {
        kn.on = 1;                                     /* SAMPL, CHORD: held, the step's NLEN (keys_nlen_done) */
        kn.trk = (uint8_t)trk_index(t);
        kn.idx = (uint8_t)idx;
        kn.at = keys_steps_now(t);
    }
}

/* KEYS live record, every block while a gated model's key records: held past the middle of the step after the one it
 * wrote last: TIE there (the note goes on through it), a plain one (no PROB, RATCH, ACC, SLIDE). Disarmed, stopped,
 * round the loop to the phrase's start (LEN 1 too), or LEN cut under that start (its note out of the loop: a TIE would
 * hold another note): the recording ends */
static __attribute__((noinline)) void keys_tie(void)
{
    track_t *t = &trk[kz.trk % NTRK];
    uint32_t len = t->p[P_SLEN] > 0 ? (uint32_t)t->p[P_SLEN] : 1u, nx = (kz.last + 1u) % len;
    step_t *s;
    if (!song.playing || !((song.rec >> kz.trk) & 1u) || nx == kz.first || kz.first >= len) {
        kz.rec = 0;
        return;
    }
    if (t->seq_idx % len != nx || t->seq_pos >= 0x7FFFFFFFu ||
        t->seq_pos <= step_samples(t, trk_period(t, t->seq_rem), t->seq_cnt) / 2u)
        return;
    s = &t->step[nx];
    s->on = 0;
    s->tie = 1;
    s->slide = 0;
    s->acc = 0;
    s->cond = 0;
    s->rat = 0;
    s->nt = t->step[kz.last % NSTEP].nt;
    kz.last = (uint8_t)nx;
}

/* key pressed: the selected track plays its note at 100 (as the drum keys), no MIDI out. A gated model (ACID) is mono:
 * a key pressed while the last one still sounds slides to it (no restart), and the key holds the gate (gate_n 0: no
 * countdown; the sequencer's rests and TIEs leave it; keys_off closes it; ACID_LIFE stays the backstop). A drum: a hit
 * transposed by the note (drum_play, as a step's) */
static __attribute__((noinline)) void keys_on(uint32_t key)
{
    track_t *t = TSEL;
    const dmodel_t *m = trk_model(t);
    int32_t nt;
    int legato = kz.key && kz.trk == song.sel;
    uint32_t am = kr.live ? 1u : roll_mode(t);       /* (ARP held: RTRG, whatever the MODE) */
    if (!keys_note(t, key, &nt))
        return;                                        /* (a black key on a CHOP track: nothing) */
    if (t->p[P_SPLAY] == 1 && voice_model(t) == DM_SMPL) {
        keys_chop = (uint8_t)(nt + 1);
        keys_chop_n++;
    }
    if (kz.key && !legato)
        keys_off();                                    /* mono over the keys: another track's held note ends */
    if (((song.rec >> song.sel) & 1u) && song.playing && !REC_LOCKED() && !mkb_kbd)
        keys_rec(t, nt, legato);                       /* live record (spec §6; not as the MIDI KEYBOARD): the key's
                                                        * note, not its roll's */
    else
        kz.rec = 0;
    kz.key = (uint8_t)(key + 1u);
    kz.trk = song.sel;
    if (am == 3u && legato && kr.n) {
        keys_add(key, nt);                             /* ARP2: one more held key, the roll goes on */
        return;
    }
    kr.r.on = 0;
    kr.n = 0;
    if (am) {                                          /* ARP / RTRG: the key's roll (keys_roll), its first hit now */
        if (m->gate)
            model_follow(t);
        if (am == 3u)
            keys_add(key, nt);
        kr.trk = song.sel;
        keys_clock(t, 1);
        roll_set(&kr.r, t, am - 1u, nt, 100u);
        roll_hit(t, &kr.r, step_samples(t, trk_period(t, kr.vrem), kr.vcnt));
        t->key_nt = (int8_t)nt;
        return;
    }
    if (m->gate) {
        dvoice_t *v = &t->v[0];
        model_follow(t);
        if (legato && v->active && (v->x[2] & 1) && t->gate_n == 0u) {
            t->nt = (int8_t)nt;
            v->vel = 100;                              /* glide reads it: no accent */
            m->glide(t, v);
        } else {
            drum_play(t, 100u, nt);
        }
        t->gate_n = 0;
        t->slide_in = 0;
    } else {
        uint32_t a = dvage;
        drum_play(t, 100u, nt);
        smpl_hold(t, SH_KEYS, a);                      /* a SAMPLE note with SUS: held while the key is */
    }
    t->key_nt = (int8_t)nt;
}

/* ARP pressed / let go with the KEYS (kr.live; spec 2026-11-24, live retrigger): the keys roll as RTRG whatever the
 * MODE. Pressed over a held key: its roll from here (RTRG, a roll already going keeps its time), the first repeat a
 * RATE step on; let go: the roll over, the key's note on as a plain held key's (a gated model's gate held again,
 * keys_off closes it) */
static __attribute__((noinline)) void keys_live(uint32_t live)
{
    track_t *t = TSEL;
    int32_t nt;
    kr.live = (uint8_t)live;
    if (!kz.key || kz.trk != song.sel)
        return;
    if (!live) {
        if (kr.r.on | kr.n) {
            kr.r.on = 0;
            kr.n = 0;
            if (trk_model(t)->gate && t->gate_n != GATE_HELD)
                t->gate_n = 0;
        }
        return;
    }
    if (!keys_note(t, kz.key - 1u, &nt))
        return;
    kr.n = 0;
    kr.trk = song.sel;
    if (kr.r.on) {
        kr.r.arp = 0;
        kr.r.nt = (int8_t)clamp(nt, NT_MIN, NT_MAX);
        return;
    }
    keys_clock(t, 1);
    roll_set(&kr.r, t, 0u, nt, 100u);
    kr.r.k = 1;                                        /* (the key's note was the first hit) */
    roll_next(&kr.r, t, step_samples(t, trk_period(t, kr.vrem), kr.vcnt));
}

static void keyboard_block(void)
{
    uint32_t cur = fm1_in.notes, ch = cur ^ kb_prev, i, key;
    uint32_t live = song.seq_mode == 3u && (fm1_in.buttons & keys_arp_btn);
    kb_prev = cur;
    if (live != kr.live)
        keys_live(live);
    for (key = 0; key < 27u; key++) {                     /* PERFORM (perform.c): a key pressed with FX held is the layer's
                                                     * until let go: its effect, no note, no MIDI, nothing recorded */
        uint32_t bit = 1u << key;
        if (!(ch & bit))
            continue;
        if (cur & bit) {
            if ((fm1_in.buttons & perf_mask) || (perf_mask & PERF_PAGE)) {
                kb_layer |= bit;
                if (ml_keys)
                    ml_kb_hit |= bit;                   /* MIDI LEARN: the key picks its effect (ui_learn.c), plays
                                                         * none (its release: perf_press of an effect not held) */
                else
                    perf_key_down(key);                 /* (a rate key: REPEAT STEP's rate) */
                ch &= ~bit;
            } else if ((fm1_in.buttons & mute_mask) &&
                       !(live && !((BLACK_MASK >> key) & 1u) && !(fm1_in.buttons & mute_mask & ~keys_arp_btn))) {
                /* a combo button held: its own until let go (ui_input.c mod_input takes kb_mute_hit): no note, no
                 * MIDI. ARP alone with the KEYS: a white key plays (its roll RTRG: keys_live) */
                kb_mute |= bit;
                kb_mute_hit |= bit;
                ch &= ~bit;
            }
        } else if (kb_layer & bit) {
            kb_layer &= ~bit;
            perf_press(perf_key(key), 0);
            ch &= ~bit;
        } else if (kb_mute & bit) {
            kb_mute &= ~bit;
            kb_mute_up |= bit;
            ch &= ~bit;
        }
    }
    if (kr.n) {                                     /* KEYS ARP2: the keys let go leave its set, the last one ends it */
        keys_del(ch & ~cur);
        if (!kr.n)
            keys_off();
    } else if (kz.key && ((ch >> (kz.key - 1u)) & 1u) && !((cur >> (kz.key - 1u)) & 1u)) {
        keys_off();                                 /* KEYS: the sounding key let go, whoever has the keys now */
    }
    if (kz.rec)
        keys_tie();                                 /* KEYS live record: the held note's TIEs (before this block's
                                                     * presses: a legato key in the block that passes a middle finds
                                                     * its TIE, the SLIDE goes there) */
    ch &= ~mkb_keys(ch & cur, ch & ~cur, song.seq_mode == 3u && mkb_kbd);   /* the MIDI KEYBOARD (KEYS, KBD not OFF):
                                                     * each key's Note On / Off (its releases its own) */
    if (song.seq_mode == 3u) {                      /* KEYS: the presses play the selected track (LOCL OFF: not as the
                                                     * MIDI KEYBOARD) */
        if (!(mkb_kbd && mkb_local_off))
            for (key = 0; key < 27u; key++)
                if (((ch & cur) >> key) & 1u)
                    keys_on(key);
        ch &= ~cur;                                 /* (releases still send their note-off, as on the grid) */
    } else if (song.seq_mode == 1u) {
        ch &= ~cur;                                 /* the STEP grid / TRACKS / COMP ducks (ui_input.c) own presses; releases
                                                     * still send their note-off (no hung notes). TRACKS while armed
                                                     * (seq_mode 2): the keys play and record */
    }
    for (i = 0; ch && i < NTRK; i++) {
        uint32_t k = KEY_TRK_KEY[i], note = (uint32_t)trk[i].p[P_NOTE] & 127u, mc = drum_ch();
        if (!((ch >> k) & 1u))
            continue;
        if (song.g[G_ROUTE] == RT_TRACK) {          /* ROUT TRACK: the track's channel, C4 (as it plays back) */
            mc = i;
            note = 60u;
        }
        if ((cur >> k) & 1u) {
            uint32_t a = dvage;
            input_hit(&trk[i], 100u);
            smpl_hold(&trk[i], SH_PAD | i, a);          /* a SAMPLE note with SUS: held while the pad is */
            midi_out_event(0x09u | (0x90u | mc) << 8 | note << 16 | 100u << 24);
#if FELUCCA_BLE
            bt_midi_out_isr(0x09u | (0x90u | mc) << 8 | note << 16 | 100u << 24);   /* (bt_midi.c: the BLE device, MIDI
                                                     * mode) */
#endif
        } else {
            smpl_release(SH_PAD | i);
            midi_out_event(0x08u | (0x80u | mc) << 8 | note << 16);
#if FELUCCA_BLE
            bt_midi_out_isr(0x08u | (0x80u | mc) << 8 | note << 16);
#endif
        }
    }
}

/* the MIDI ring emptied and open again (usb_app.c's overflow flag cleared) */
static void midi_drop(void)
{
    mi_r = mi_w;
    midi_in_overflow = 0;
}

static void midi_clock_pulse(uint32_t ms);                   /* midi_clock.c */
static void midi_clock_transport(uint32_t status, uint32_t ms);
static void learn_cc(uint32_t cc, uint32_t v);                /* midi_learn.c: MIDI LEARN */
static int learn_note(uint32_t n, uint32_t on);
static void learn_block(void);

/* ROUT SEL / TRACK: a hit of t at velocity vel, note nt from C4 (as the KEYS play a drum); an armed track keeps the
 * note on the step it records. A gated model's (ACID) gate closes after GATE, as drum_hit's */
static __attribute__((noinline)) void midi_play(track_t *t, uint32_t vel, int32_t nt)
{
    nt = clamp(nt, NT_MIN, NT_MAX);
    if (((song.rec >> trk_index(t)) & 1u) && song.playing && !REC_LOCKED())
        t->step[rec_hit(t, vel) % NSTEP].nt = (int8_t)nt;
    drum_play(t, vel, nt);
    if (trk_model(t)->gate) {
        t->gate_n = hit_gate_len(t);
        t->slide_in = 0;
    }
}

static void midi_block(void)
{
    learn_block();                                  /* (MIDI LEARN: PERFORM off ends the effects MIDI holds) */
    if (midi_in_overflow) {                         /* (upstream 1.0, usb_app.c) the ring overflowed: the stream is
                                                     * broken, drop the backlog */
        midi_drop();
        return;
    }
    while (mi_r != mi_w) {
        uint32_t at = mi_r % MQ, pkt = midi_in_q[at], st = (pkt >> 8) & 0xF0u, ch = (pkt >> 8) & 0x0Fu;
        uint32_t d1 = (pkt >> 16) & 0x7Fu, d2 = (pkt >> 24) & 0x7Fu, i, status = (pkt >> 8) & 0xFFu;
        mi_r++;
        if (status >= 0xF8u) {                      /* realtime: the chosen clock source's (CLK USB / TRS) */
            uint32_t src = midi_in_source[at] ? midi_in_source[at] : 1u;
            if (song.g[G_CLOCK] && (uint32_t)song.g[G_CLOCK] == src) {
                if (status == 0xF8u)
                    midi_clock_pulse(midi_in_ms[at]);
                else
                    midi_clock_transport(status, midi_in_ms[at]);
            }
            continue;
        }
        if (st == 0xB0u) {                          /* a CC, any channel: MIDI LEARN's (midi_learn.c) */
            learn_cc(d1, d2);
            continue;
        }
        if ((st == 0x90u || st == 0x80u) && learn_note(d1, st == 0x90u && d2))
            continue;                               /* a learned note (any channel): its action, no drum */
        if (st != 0x90u || !d2) {                   /* note-offs: one-shots ignore them; a SAMPLE note with SUS */
            if (st == 0x80u || st == 0x90u)         /* the note held ends */
                smpl_release(SH_MIDI | ch << 8 | d1);
            continue;
        }
        if (song.g[G_ROUTE] == RT_TRACK) {          /* channel 1..6: track 1..6, pitched (7..16: nothing) */
            if (ch < NTRK) {
                uint32_t a = dvage;
                midi_play(&trk[ch], d2, (int32_t)d1 - 60);
                smpl_hold(&trk[ch], SH_MIDI | ch << 8 | d1, a);
            }
            continue;
        }
        if (ch != drum_ch())
            continue;
        if (song.g[G_ROUTE] == RT_SEL) {            /* the selected track, pitched */
            uint32_t a = dvage;
            midi_play(TSEL, d2, (int32_t)d1 - 60);
            smpl_hold(TSEL, SH_MIDI | ch << 8 | d1, a);
            continue;
        }
        for (i = 0; i < NTRK; i++)
            if ((uint32_t)trk[i].p[P_NOTE] == d1) {
                uint32_t a = dvage;
                input_hit(&trk[i], d2);
                smpl_hold(&trk[i], SH_MIDI | ch << 8 | d1, a);
            }
    }
}

#include "lockbank.c"               /* the lock bank: motion events and parameter locks, sorted (spec 2026-10-24) */
#include "varpack.c"                /* the variations 2..8 of a slot, packed (spec 2026-10-26 cue / variations) */
#include "motion.c"                 /* knob moves per step (upstream 1.0's motion recording) */

/* the main loop (ui_input): a KEYS live-recorded SAMPL / CHORD note's NLEN (keys_nlen_done) onto its step: a lock,
 * none when it is the track's own NLEN */
static void nlen_rec_poll(void)
{
    uint32_t k, st, ids[MO_W] = {0};
    int32_t v;
    if (!kn_out.on)
        return;
    fm1_irq_off();
    k = kn_out.trk % NTRK;
    st = kn_out.idx % NSTEP;
    v = kn_out.v;
    kn_out.on = 0;
    fm1_irq_on();
    if (v == motion_rest(k, P_NLEN)) {
        ids[P_NLEN >> 5] = 1u << (P_NLEN & 31u);
        (void)lock_clear_step(k, st, ids);
    } else {
        lock_set(k, st, P_NLEN, v);
    }
}
static void seq_stop(void);
/* the project's name (project.c, ui_name.c) and the slot loaded or saved last */
#define NAME_LEN 12u
static const char NAME_SET[] = " ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._/#+";
static struct {
    char name[NAME_LEN + 1u];              /* the project's name, "" = none */
    uint8_t from;                          /* the slot loaded or saved last + 1, 0 = none (its rename renames this) */
} pname;
static int name_char_ok(char c)
{
    uint32_t i;
    for (i = 0; NAME_SET[i]; i++)
        if (NAME_SET[i] == c)
            return 1;
    return 0;
}
static void name_set(char *d, const char *s)      /* d: NAME_LEN + 1 bytes, 0-padded */
{
    uint32_t i;
    for (i = 0; i <= NAME_LEN; i++)
        d[i] = 0;
    for (i = 0; i < NAME_LEN && s[i]; i++)
        d[i] = s[i];
}
#include "cue.c"                    /* the live cue of slots and variations (spec 2026-10-26) */
#include "midi_learn.c"             /* MIDI LEARN: a learned CC sets its parameter, a CC / note its action (upstream
                                     * 1.5's, adapted) */
#include "midi_out.c"               /* GLO SYNC (MIDI clock out) and THRU */

static void seq_start(void)
{
    uint32_t i;
    acid_gates_close();                             /* (PLAY while playing: nothing slides into step 0) */
    for (i = 0; i < NTRK; i++) {                    /* every track from its step 0, together */
        track_t *t = &trk[i];
        t->mic = 0;
        t->seq_idx = (uint16_t)(t->p[P_SLEN] - 1);
        t->seq_pos = 0x7FFFFFFF;                    /* step 0 fires on the first block */
        t->seq_cnt = 0xFFFFFFFFu;                   /* step 0 is count 0 */
        t->seq_rem = 0;
        t->seq_par = 0;
        t->rskip = 0;
        t->rat_n = 0;
        t->ar.on = 0;
        t->rng = 0x9E3779B9u * (i + 1u);           /* PROB: the same variations after every PLAY */
        t->ar.rng = 0x2545F491u * (i + 1u);        /* ARP RND: the same notes after every PLAY */
    }
    gclk.pos = 0x7FFFFFFF;                          /* the first 1/16 on the first block too */
    gclk.cnt = 0xFFFFFFFFu;
    gclk.rem = 0;
    lfo_start();
    song.tick = 0;
    song.playing = 1;
    motion_begin();
    cue_start();                                    /* cue.c: the grid's time from PLAY */
    mout_start();                                   /* midi_out.c: SYNC's Start */
}

static void seq_stop(void)
{
    uint32_t i, j;
    song.playing = 0;
    for (i = 0; i < NTRK; i++)                      /* SAMPLE's LOOPI voices end (nothing drones on after STOP) */
        for (j = 0; j < NDV; j++)
            if (trk[i].v[j].active && trk[i].model == DM_SMPL && (trk[i].v[j].k[2] & SE_INF))
                dv_cut(&trk[i], &trk[i].v[j]);
    acid_gates_close();                             /* ACID: no note drones on */
    motion_end();                                   /* motion.c: the patch back */
    cue_stop();                                     /* cue.c: a queued cue dropped */
    mout_stop();                                    /* midi_out.c: SYNC's Stop */
}

/* MICRO (spec 2026-10-31 §1): a queued cue (a chain, MASTER LENGTH: cue.c cue_tick) restarts every track within
 * rem samples (no early hit across it: the new step 0 plays at the restart) */
static __attribute__((noinline)) int seq_cut_ahead(uint32_t rem)
{
    const track_t *r;
    uint32_t len, cur, mlen = cue_mlen(), q = cue.q_slot || cue.q_var;
    if (q && cue.now)
        return 1;                                   /* (at the soonest next step) */
    if (mlen) {
        if (ml.pos >= 0x7FFFFFFFu || ml.cnt + 1u < mlen)
            return 0;
        return div_period(2u, ml.rem) <= ml.pos + rem;
    }
    if (!q && !cue.chain)
        return 0;
    r = &trk[cue_longest()];
    len = (uint32_t)clamp(r->p[P_SLEN], 1, NSTEP);
    if (r->seq_pos >= 0x7FFFFFFFu || r->seq_idx + 1u != len)
        return 0;
    cur = step_samples(r, trk_period(r, r->seq_rem), r->seq_cnt);
    return cur <= r->seq_pos + rem;
}

/* MICRO: the playing step's late hit (MIC_DUE), micro / 100 of its length cur in (or the step ending: now): its locks,
 * then the hit (PROB decided then), its roll over the rest of the step */
static __attribute__((noinline)) void mic_due(track_t *t, uint32_t cur)
{
    int32_t m = step_micro(&t->step[t->seq_idx]);
    uint32_t at = m > 0 ? cur * (uint32_t)m / 100u : 0u;
    if (t->seq_pos < at)
        return;
    t->mic &= (uint8_t)~MIC_DUE;
    motion_step(t, t->seq_idx, MS_LOCK);
    nl_at = (int32_t)at;
    step_fire(t, cur - at);
    nl_at = 0;
    t->rat_off = (int32_t)at;
    t->ar.at += (int32_t)at;                        /* (its roll from the hit) */
}

/* MICRO: the next step nudged early: its hit (100 + micro) / 100 into the playing step (cur long; -50 halfway), played
 * as that step (its count: PROB's loop; its next step: ACID's), the playing step's locks let go for its own, its roll
 * to its own end. Not a step live recording just put there (rskip: it sounded), nor across a restart */
static __attribute__((noinline)) void mic_early(track_t *t, uint32_t cur)
{
    uint32_t len = t->p[P_SLEN] > 0 ? (uint32_t)t->p[P_SLEN] : 1u;
    uint32_t cnt = t->seq_cnt + 1u, nx = cnt % len, idx = t->seq_idx, at, nl;
    int32_t m = step_micro(&t->step[nx]);
    if (m >= 0)
        return;
    at = cur * (uint32_t)(100 + m) / 100u;
    if (t->seq_pos < at || (t->rskip && t->rskip_idx == nx) || seq_cut_ahead(cur - t->seq_pos))
        return;
    nl = step_samples(t, trk_period(t, trk_rem_next(t, t->seq_rem)), cnt);
    t->mic |= MIC_EARLY;
    t->mic_idx = (uint8_t)nx;
    t->seq_idx = (uint16_t)nx;
    t->seq_cnt = cnt;
    motion_step(t, nx, MS_REL | MS_LOCK);
    nl_at = (int32_t)at - (int32_t)cur;             /* (NLEN: its steps counted from its own) */
    nl_pre = 1;
    step_fire(t, cur - at + nl);
    nl_at = 0;
    nl_pre = 0;
    t->seq_idx = (uint16_t)idx;
    t->seq_cnt = cnt - 1u;
    t->rat_off = (int32_t)at;
    t->ar.at += (int32_t)at;                        /* (its roll from the hit, in the playing step's samples) */
}

/* MICRO: t entered the step whose early hit played (prev: the step before's length): its motion (its locks hold since
 * the hit), its roll goes on in this step's samples; a live hit put into it since (rskip) is spent */
static __attribute__((noinline)) void mic_enter(track_t *t, uint32_t prev)
{
    t->mic = 0;
    motion_step(t, t->seq_idx, MS_MOT);
    t->rat_off -= (int32_t)prev;
    if (t->rskip && t->rskip_idx == t->seq_idx)
        t->rskip = 0;
}

static void seq_tick(track_t *t, uint32_t n)
{
    uint32_t len = (uint32_t)t->p[P_SLEN];
    if (t->gate_n && t->gate_n != GATE_HELD) {        /* ACID: the gate closes this block (stopped too: a hit's) */
        if (t->gate_n <= n)
            acid_gate_off(t);
        else
            t->gate_n -= n;
    }
    if (!song.playing)
        return;
    t->seq_pos += n;
    for (;;) {
        uint32_t cur_len = step_samples(t, trk_period(t, t->seq_rem), t->seq_cnt);
        int late;
        if (t->mic & MIC_DUE)
            mic_due(t, cur_len);                    /* MICRO: the step's late hit */
        rat_due(t, cur_len);
        if (t->ar.on)
            roll_due(t, cur_len);                   /* ARP / RTRG: the roll's repeats */
        if (t->seq_pos < cur_len && t->seq_pos != 0x7FFFFFFFu + n) {
            if (t->seq_pos >= cur_len / 2u && !(t->mic & MIC_EARLY))
                mic_early(t, cur_len);              /* MICRO: the next step's early hit (-50: halfway) */
            if ((psl[t - trk].n || psl[t - trk].dn) && !(t->mic & MIC_EARLY))
                motion_slide(t, t->seq_pos, cur_len);   /* SLIDE: the step's locks on their way (motion.c) */
            break;
        }
        if (t->seq_pos >= 0x7FFFFFFFu) {            /* PLAY: step 0 (its remainder 0); following a clock, the advance
                                                     * into it counts (it began on the pulse), else the steps sit that
                                                     * far behind the clock's grid for good */
            t->seq_pos = CLK_FOLLOWS() || cue.cut ? t->seq_pos - 0x7FFFFFFFu : 0;   /* (a cue's restart: the
                                                     * block's rest after it, as the clock's) */
        } else {
            t->seq_pos -= cur_len;
            t->ar.at -= (int32_t)cur_len;           /* (the roll's next repeat: in the next step's samples) */
            t->seq_rem = (uint8_t)trk_rem_next(t, t->seq_rem);
        }
        t->seq_cnt++;                               /* the step: steps since PLAY mod LEN, so a LEN change keeps
                                                     * the track on the shared clock (and LEN back = in sync) */
        t->seq_idx = (uint16_t)(t->seq_cnt % (len ? len : 1u));
        if (t->nl_left)
            nlen_step(t, step_samples(t, trk_period(t, t->seq_rem), t->seq_cnt));   /* NLEN: its last step? */
        if ((t->mic & MIC_EARLY) && t->mic_idx == t->seq_idx) {
            mic_enter(t, cur_len);                  /* MICRO: its hit played early */
            continue;
        }
        t->mic = 0;
        if (t->ar.on && !t->step[t->seq_idx].tie) {   /* ARP / RTRG: the roll's step ended (a TIE: it goes on; */
            if (!t->step[t->seq_idx].on && t->ar.left) {   /* an empty step within NLEN: on, counted) */
                if (t->ar.left != 255u)
                    t->ar.left--;
            } else {
                t->ar.on = 0;
            }
        }
        late = t->step[t->seq_idx].micro > 0 && !(t->rskip && t->rskip_idx == t->seq_idx);
        motion_step(t, t->seq_idx, late ? MS_REL | MS_MOT : MS_ALL);   /* motion.c: its knobs at this step (before
                                                     * the hit; a late hit's locks at the hit) */
        if (t->rskip && t->rskip_idx == t->seq_idx) {
            t->rskip = 0;
            t->rat_n = 0;
        } else if (late) {
            t->mic = MIC_DUE;                       /* MICRO: later in the step (mic_due) */
            t->rat_n = 0;
        } else {
            step_fire(t, step_samples(t, trk_period(t, t->seq_rem), t->seq_cnt));
        }
    }
}

#include "midi_clock.c"

/* TRACKS' waiting mutes (song.mute_q), before the bar's first steps: flipped in the block whose sequencer advance adv
 * crosses the bar line (the 1/16 gclk_tick counts as the bar's first), at once when stopped; returns the tracks to
 * cut. The COMP source plays on muted (ghost key): it changes lead samples ahead of the bar (its 5 ms fade ends before
 * the bar's first hit). Own clock: adv = the block (known before the block's input), lead MUTE_LEAD. Following a clock
 * the advance is midi_clock_advance's, known only after the block's Clock packets are read: it stalls 1/8 pulse short
 * of each pulse and jumps over the bar line when the bar's pulse arrives, so the block's length predicts nothing (the
 * bar was never seen: the mutes waited forever); lead = a pulse: the source mutes on the bar's last pulse before it */
static __attribute__((noinline)) uint32_t mute_bar(uint32_t adv, uint32_t lead)
{
    uint32_t i, pr = 0, src = comp_src(), gs = comp_ghost_src(), sb = gs < NTRK ? 1u << gs : 0u, l16;
    int bar;
    if (!song.mute_q)
        return 0;
    l16 = gclk_l16(gclk.cnt);
    bar = song.playing && ((gclk.cnt + 1u) & 15u) == 0u;
    if (bar && (song.mute_q & sb) && gclk.pos + adv + lead >= l16) {
        if (!trk[src].p[P_MUTE]) {
            trk[src].p[P_MUTE] = 1;                 /* mute: its 5 ms fade (fx.c) ends before the bar's first hit */
            song.mute_q &= (uint8_t)~sb;
        } else {
            pr |= sb;                               /* unmute: its silent voices end (declick) before the bar */
        }
    }
    if (!song.playing || (bar && gclk.pos + adv >= l16)) {
        for (i = 0; i < NTRK; i++)
            if ((song.mute_q >> i) & 1u) {
                trk[i].p[P_MUTE] = (int16_t)!trk[i].p[P_MUTE];
                if (trk[i].p[P_MUTE])
                    pr |= 1u << i;
                else if (i == src && song.playing && (!song.solo || ((song.solo >> i) & 1u)))
                    trk[i].gfade = 0;               /* heard at once: the bar's first hit with its attack (unless
                                                     * another track's SOLO silences it: trk_silent, inline here) */
            }
        song.mute_q = 0;
    }
    return pr;
}

/* cue.c (spec 2026-10-26), every block before the steps: the mix gain of a slot switch's fade; playing (run):
 * a queued switch's boundary in this block -> the switch (its fade's lead: CUE_LEAD, following a clock a pulse at
 * least). noinline: the audio ISR's loops stay as they were (target_budget.py) */
static __attribute__((noinline)) void cue_block(uint32_t n, uint32_t adv, uint32_t run)
{
    cue_fade_tick(n);
    if (run) {
        cue_tick(n, adv, song.g[G_CLOCK] && midi_clock.pulse_samples > CUE_LEAD ? midi_clock.pulse_samples : CUE_LEAD);
        if (song.playing)
            ml_tick(adv);                            /* MASTER LENGTH's 1/16s (after a restart cue_tick made) */
    }
}

/* everything that happens between two rendered blocks */
static void events_block(uint32_t n)
{
    uint32_t i, pr, seq_n = n, run, clock_mode = (uint32_t)song.g[G_CLOCK];
    if (midi_clock.mode != clock_mode) {             /* CLK changed (knob or project): stop, a clean clock state */
        seq_stop();
        memset(&midi_clock, 0, sizeof midi_clock);
        midi_clock.mode = (uint8_t)clock_mode;
        midi_beat_samples = 0;
    }
#if FELUCCA_BLE
    if (clock_mode == CLK_LINK)
        clock_mode = 0;                               /* FM-Link's follower: its own clock, held on the leader's */
    bt_fml_block(n, &seq_n);                          /* (bt_fml.c: PLAY / STOP as the link wants, the advance) */
#endif
    if (transport_req == 1u) {
        if (clock_mode)
            midi_clock_transport(0xFAu, fm1_ms);     /* PLAY while following: a Start, the steps wait for pulses */
        else
            seq_start();
        transport_req = 0;
    } else if (transport_req == 2u) {
        seq_stop();
        transport_req = 0;
    }
    pr = panic_req;
    panic_req = 0;
    if (!clock_mode)                                /* TRACKS' waiting mutes: the own clock's advance is the block */
        pr |= mute_bar(n, MUTE_LEAD);
    for (i = 0; i < NTRK; i++)
        if ((pr >> i) & 1u)
            drum_cut(&trk[i]);
    keyboard_block();
    midi_block();
    if (clock_mode) {                                /* following: the steps move with the clock (after its packets */
        seq_n = song.playing ? 0u : n;               /* of this block are read, as upstream: a tempo change rescales */
        if (song.playing) {                          /* first, then this block's advance is in the new units) */
            uint32_t last = midi_clock.have_pulse ? midi_clock.last_ms : midi_clock.start_ms;
            if (fm1_ms - last > 500u) {
                seq_stop();                          /* the clock lost (a cable out): stop, nothing left running */
                midi_clock.tempo_valid = 0;
            } else {
                seq_n = midi_clock_advance(fm1_ms);
            }
        }
        pr = mute_bar(seq_n, midi_clock.pulse_samples > MUTE_LEAD ? midi_clock.pulse_samples : MUTE_LEAD);
        for (i = 0; pr && i < NTRK; i++)            /* (after the block's keys and MIDI: a live hit in the bar's block
                                                     * counts as one just before the bar) */
            if ((pr >> i) & 1u)
                drum_cut(&trk[i]);
#if FELUCCA_BLE
        bt_fml_adv();                                /* (bt_fml.c: FM-Link's leader moves with the clock) */
#endif
    }
    if (rp.on | ((perf_held >> PF_T1) & ((1u << NTRK) - 1u)))
        rep_keys(n);                                 /* REPEAT STEP: the held tracks (their steps paused below) */
    run = !clock_mode || midi_clock.have_pulse || !song.playing;   /* following: step 0 / the resumed step on the first
                                                     * pulse; stopped, seq_tick counts ACID's gates in real time */
    cue_block(n, seq_n, run);                        /* cue.c: this block's fade; a queued switch's boundary */
    if (run) {
        mon_seq = 1;                                 /* MIDI OUT: drum_play's hits are the steps' */
        for (i = 0; i < NTRK; i++)
            seq_tick(&trk[i], seq_n);
        mon_seq = 0;
        gclk_tick(seq_n);
        cue.cut = 0;
    }
    if (kr.r.on | kr.n)
        keys_roll(n);                                /* KEYS' roll (live ARP / RTRG; no MIDI OUT, as the keys) */
    if (mon.on)
        mon_post(n);                                 /* midi_out.c: MIDI OUT's Offs due */
    mout_block(n, run);                             /* midi_out.c: SYNC's Clocks on the own clock (after gclk_tick) */
    if (song.playing)
        song.tick++;
}
