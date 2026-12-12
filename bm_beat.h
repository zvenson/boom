/* BOOM 0.44 – the BEAT CREATOR (Sven 12.12.2026: "ein Beat creator, der verschiedene Stile erzeugen kann … mit einem
 * Variation-Mix-Regler … es soll einfach sein"). A DRUMS track's view BEAT (SEQ again from STEPS): four knobs write a
 * groove into the track as ordinary drum notes – STYLE (16), VARI (16 takes of the style), MIX (0 = the plain groove …
 * 100 = ghost notes, extra kicks, hat rolls, a fill) and BARS (1 2 4). The same four values give the same beat. The
 * track gets the style's note value and swing; the tempo stays the project's (the view names the style's range).
 * A style is lanes: a role (not a drum – each kit has its own eight) and up to three patterns, a bar or two long:
 *   X accent · x a stroke · m medium · g ghost · 1-9 comes in as MIX passes about that many tenths · . rest */
enum { BR_KICK, BR_SNARE, BR_CLAP, BR_HAT, BR_OPEN, BR_RIM, BR_PERC, BR_RIDE, BR_CRASH, BR_TOM, NBROLE };
static const int8_t BROLE_DRUM[4][NBROLE] = {   /* which of the kit's eight plays the role (-1: none) – SYNTH, ACOUSTIC, HIP HOP, JAZZ */
    {DR_KICK, DR_SNARE, DR_CLAP, DR_CH, DR_OH, DR_RIM, DR_PERC, DR_CH, -1, DR_PERC},
    {0, 1, 1, 3, 4, -1, 5, 6, 7, 2},
    {0, 1, 2, 3, 4, 5, 5, 3, 7, -1},
    {0, 1, 1, 3, 4, 2, 2, 6, 7, 5}};
#define BF_ROLL 1u                              /* hat rolls come with MIX */
#define BF_FILL 2u                              /* a fill ends the last bar (two bars or more) */
typedef struct { uint8_t role, n; const char *p[3]; } blane_t;
typedef struct { const char *name; uint8_t div, swing, spb, lo, hi, flags; blane_t lane[7]; } bstyle_t;
#define NBSTYLE 16u
static const bstyle_t BSTYLE[NBSTYLE] = {
    {"TRAP", D_16, 50, 16, 130, 150, BF_ROLL | BF_FILL, {
        {BR_KICK, 3, {"X......x..x.....", "X.....x...x..3..", "X..x......x...5."}},
        {BR_CLAP, 1, {"........X......."}}, {BR_SNARE, 1, {"........x.....6."}},
        {BR_HAT, 3, {"x.x.x.x.x.x.x.x.", "x.x.x.xxx.x.x.x.", "xxx.x.x.x.xxx.x."}},
        {BR_OPEN, 1, {"..............5."}}, {BR_PERC, 1, {"...7......6....."}}}},
    {"DRILL", D_16, 50, 16, 138, 146, BF_ROLL | BF_FILL, {
        {BR_KICK, 3, {"X.....x..x........x...x....x....", "X..x......x......x....x...x.....", "X.....x...x...x...x..x.....x...."}},
        {BR_CLAP, 1, {"........X...................X..."}}, {BR_SNARE, 1, {"........x...................x.6."}},
        {BR_HAT, 2, {"x..x..x.x..x..x.", "x.xx..x.x.xx..x."}},
        {BR_RIM, 1, {"....5.......7..."}}, {BR_OPEN, 1, {"......6........."}}}},
    {"BOOM BAP", D_16, 58, 16, 84, 96, BF_FILL, {
        {BR_KICK, 3, {"X.......x.x.....", "X..x....x.x.....", "X......x..x..4.."}},
        {BR_SNARE, 2, {"....X..5.4..X..6", "....X....5..X.5."}},
        {BR_HAT, 2, {"x.x.x.x.x.x.x.x.", "x.x.x.x.x.x.x.xm"}},
        {BR_OPEN, 1, {"..........6....."}}, {BR_RIM, 1, {"..7.......8....."}}}},
    {"LO-FI", D_16, 62, 16, 68, 86, 0, {
        {BR_KICK, 3, {"X.....x...x.....", "X.........xx....", "X..x......x....."}},
        {BR_SNARE, 2, {"....x.......x...", "....x..4....x..5"}},
        {BR_HAT, 2, {"m.m.m.m.m.m.m.m.", "m.mmm.m.m.mmm.m."}},
        {BR_RIM, 1, {"......6......7.."}}, {BR_OPEN, 1, {"..............7."}}}},
    {"PHONK", D_16, 50, 16, 130, 160, BF_ROLL | BF_FILL, {
        {BR_KICK, 3, {"X..x..x...x.x...", "X.....x.x.x.....", "X..x..x..xx.x..."}},
        {BR_CLAP, 1, {"....X.......X..."}}, {BR_SNARE, 1, {"....x.......x.6."}},
        {BR_HAT, 2, {"x.x.x.x.x.x.x.x.", "xmxmxmxmxmxmxmxm"}},
        {BR_PERC, 2, {"x..x..x.x..x.x..", "x.x..x.x..x.x.x."}}, {BR_OPEN, 1, {"..5...7...5...7."}}}},
    {"HOUSE", D_16, 54, 16, 120, 128, BF_FILL, {
        {BR_KICK, 2, {"X...X...X...X...", "X...X...X...X.5."}},
        {BR_CLAP, 1, {"....X.......X..."}}, {BR_OPEN, 1, {"..x...x...x...x."}},
        {BR_HAT, 3, {"4.m44.m44.m44.m4", "m.m.m.m.m.m.m.m.", "m.mmm.mmm.mmm.mm"}},
        {BR_RIM, 1, {"...6..6...6..7.."}}, {BR_SNARE, 1, {".......8.....7.8"}}}},
    {"TECHNO", D_16, 50, 16, 128, 140, BF_FILL, {
        {BR_KICK, 2, {"X...X...X...X...", "X...X...X...X..6"}},
        {BR_HAT, 3, {"..x...x...x...x.", "m.x.m.x.m.x.m.x.", "mmxmmmxmmmxmmmxm"}},
        {BR_CLAP, 2, {"....x.......x...", "....5.......x..."}},
        {BR_RIM, 1, {"..6..6....6..6.."}}, {BR_PERC, 1, {".7....7..7.....7"}}, {BR_OPEN, 1, {"..............5."}}}},
    {"2-STEP", D_16, 60, 16, 128, 136, BF_FILL, {
        {BR_KICK, 3, {"X.........x.....", "X......x..x.....", "X.........x..5.."}},
        {BR_CLAP, 1, {"....X.......X..."}}, {BR_SNARE, 1, {"....x.......x..."}},
        {BR_HAT, 2, {"..x...x...x...x.", "m.x.m.x.m.x.m.x."}},
        {BR_RIM, 1, {"...5...6.5.....6"}}, {BR_OPEN, 1, {"......6.......7."}}}},
    {"DNB", D_16, 50, 16, 168, 176, BF_FILL, {
        {BR_KICK, 3, {"X.........X.....", "X.....3...X.....", "X.........X..5.."}},
        {BR_SNARE, 2, {"....X..5.6..X..5", "....X....5..X.6."}},
        {BR_HAT, 2, {"x.x.x.x.x.x.x.x.", "x.xmx.x.x.xmx.x."}},
        {BR_OPEN, 1, {"......7.......6."}}, {BR_RIDE, 1, {"8.8.8.8.8.8.8.8."}}}},
    {"JERSEY", D_16, 50, 16, 130, 142, BF_ROLL | BF_FILL, {
        {BR_KICK, 3, {"X...X...X..X..X.", "X...X...X..x..x.", "X..xX...X..X..X."}},
        {BR_CLAP, 1, {"....X.......X..."}}, {BR_SNARE, 1, {"..........6....6"}},
        {BR_HAT, 2, {"x.x.x.x.x.x.x.x.", "x.xxx.x.x.xxx.x."}},
        {BR_PERC, 1, {"..5...5..5...5.."}}, {BR_OPEN, 1, {"......7.......7."}}}},
    {"DEMBOW", D_16, 50, 16, 88, 102, BF_FILL, {
        {BR_KICK, 2, {"X...X...X...X...", "X...X...X...X.5."}},
        {BR_SNARE, 2, {"...X..x....X..x.", "...X..x....X..xm"}},
        {BR_HAT, 2, {"m.m.m.m.m.m.m.m.", "..m...m...m...m."}},
        {BR_RIM, 1, {"5.....5.5.....5."}}, {BR_OPEN, 1, {"..7.......7....."}}}},
    {"AFRO", D_16, 54, 16, 98, 116, BF_FILL, {
        {BR_KICK, 3, {"X.....x...x.....", "X..x......x.....", "X.....x..x..x..."}},
        {BR_RIM, 2, {"...x..x....x..x.", "..x..x....x..x.."}},
        {BR_SNARE, 1, {"....5.......X..."}},
        {BR_HAT, 2, {"m.mmm.mmm.mmm.mm", "m.m.m.m.m.m.m.m."}},
        {BR_PERC, 1, {"..6..6....6..6.."}}, {BR_OPEN, 1, {"......5.......5."}}}},
    {"FUNK", D_16, 54, 16, 92, 112, BF_FILL, {
        {BR_KICK, 3, {"X.x.......xx....", "X..x..x...x.....", "X.x....x..x..x.."}},
        {BR_SNARE, 2, {"....X..g.g..X..g", "....X....g.gX.4."}},
        {BR_HAT, 2, {"x.x.x.x.x.x.x.x.", "xmxmxmxmxmxmxmxm"}},
        {BR_OPEN, 1, {"..............6."}}}},
    {"ROCK", D_16, 50, 16, 100, 140, BF_FILL, {
        {BR_KICK, 3, {"X.......X.x.....", "X.....x.X.......", "X...x...X.x....."}},
        {BR_SNARE, 1, {"....X.......X..."}},
        {BR_HAT, 2, {"x.x.x.x.x.x.x.x.", "X.m.X.m.X.m.X.m."}},
        {BR_OPEN, 1, {"..............6."}}, {BR_RIDE, 1, {"8.8.8.8.8.8.8.8."}}}},
    {"JAZZ", D_8, 67, 8, 110, 190, 0, {   /* eighths, swung to triplets: the ride's ding, ding-a-ding; the hat on 2 and 4 by the foot */
        {BR_RIDE, 3, {"m.Xmm.Xm", "m.Xmm.X.", "mmXmm.Xm"}},
        {BR_HAT, 1, {"..x...x."}},
        {BR_KICK, 3, {"g...g...", "g.g.g.g.", "g......5"}},
        {BR_SNARE, 3, {"...4.3.5", ".5...4..", "...3...4.6...5.3"}},
        {BR_RIM, 1, {"......7........."}}, {BR_TOM, 1, {".......8.....9.."}}}},
    {"BOSSA", D_16, 50, 16, 110, 150, 0, {   /* two bars: the kick's heartbeat, eighths on the hat, the cross stick's clave */
        {BR_KICK, 2, {"X.....x.X.....x.", "X.....m.X.....m."}},
        {BR_RIM, 2, {"X.....x.....x.......x.....x.....", "X.....x.....x.....x.....x......."}},
        {BR_HAT, 2, {"m.m.m.m.m.m.m.m.", "m.mgm.mgm.mgm.mg"}},
        {BR_OPEN, 1, {"..............7."}}, {BR_RIDE, 1, {"8.8.8.8.8.8.8.8."}}}},
};
static uint8_t beat_style[NTRK], beat_var[NTRK], beat_mix[NTRK] = {40, 40, 40, 40, 40, 40, 40, 40}, beat_bars[NTRK] = {1, 1, 1, 1, 1, 1, 1, 1};   /* (bars: 1 2 4 8 16 = index 0 .. 4; 0.46, Sven: "warum nicht bis 16?") */
_Static_assert(NTRK == 8, "beat_mix / beat_bars are initialised for eight tracks");
static uint32_t bt_h(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    uint32_t x = (a + 1u) * 0x9E3779B1u ^ (b + 0x7F4Au) * 0x85EBCA6Bu ^ (c + 11u) * 0xC2B2AE35u ^ (d + 3u) * 0x27D4EB2Fu;
    x ^= x >> 15; x *= 0x2C1B3C6Du; x ^= x >> 12; x *= 0x297A2D39u; x ^= x >> 15;
    return x;
}
static void beat_make(uint32_t t)               /* the four values -> the track's steps (one undo for a knob's turn) */
{
    static const uint8_t OPT_VEL[NBROLE] = {88, 44, 80, 58, 80, 60, 72, 70, 96, 80};
    const bstyle_t *bs = &BSTYLE[beat_style[t % NTRK] % NBSTYLE];
    seqtrk_t *tk = &pat.trk[t];
    uint32_t src = live_p[t].v[P_KIT_SRC] % 4u, var = beat_var[t] % 16u, mix = beat_mix[t], spb = bs->spb, bars = 1u << (beat_bars[t] % 5u), len;
    while (bars > 1u && bars * spb > SEQ_STEPS) bars >>= 1;   /* (0.46: up to 16 bars – as many as the track holds) */
    len = bars * spb;
    undo_mark();
    tk->len = (uint16_t)len; tk->div = bs->div; tk->swing = bs->swing; tk->tm = 0; tk->ts = tk->te = 0;
    for (uint32_t i = 0; i < len; i++) step_clear(seq_step(t, i));
    for (uint32_t l = 0; l < 7u && bs->lane[l].n; l++) {
        const blane_t *ln = &bs->lane[l];
        int d = BROLE_DRUM[src][ln->role];
        uint32_t vi = var ? bt_h(var, l, 77u, 0) % ln->n : 0u;
        if (d < 0) continue;
        for (uint32_t bar = 0; bar < bars; bar++) {
            uint32_t pi = ln->role == BR_KICK && mix >= 35u && (bar & 1u) ? (vi + 1u) % ln->n : vi;   /* (the kick answers itself in every other bar) */
            if (bars >= 8u && mix >= 45u && (bar & 3u) == 3u && (ln->role == BR_KICK || ln->role == BR_SNARE)) pi = (vi + 2u + (bar >> 2)) % ln->n;   /* (0.46) eight bars and more: the fourth bar of a phrase turns */
            const char *p = ln->p[pi];
            uint32_t pl = slen(p);
            for (uint32_t s = 0; s < spb; s++) {
                char c = p[(bar * spb + s) % pl];
                uint32_t h = bt_h(var, l, bar, s);
                int32_t vel = 0;
                if (c == 'X') vel = 118; else if (c == 'x') vel = ln->role == BR_HAT && (s & 1u) ? 74 : 100; else if (c == 'm') vel = 78; else if (c == 'g') vel = 40;
                else if (c >= '1' && c <= '9' && (int32_t)mix + (int32_t)(h % 21u) - 10 >= (c - '0') * 10) vel = OPT_VEL[ln->role];
                if (!vel) continue;
                vel += (int32_t)(h >> 8 & 15u) - 7;   /* a hand, not a machine */
                drum_set(seq_step(t, bar * spb + s), (uint32_t)d, (uint32_t)clampi(vel, 12, 127));
            }
        }
    }
    if ((bs->flags & BF_ROLL) && mix >= 10u) {  /* (0.45, Sven: "bei Trap vermisse ich diese Hi-Hat-Fill-Dinger … 32tel") hat RUNS:
                                                 * two to four steps in a row, each hit twice (32nds), three times (triplets) or –
                                                 * high MIX – four times, getting louder or softer; one, two, three a pair of bars */
        static const uint8_t RUN[6][2] = {{14, 2}, {6, 2}, {12, 4}, {10, 2}, {4, 4}, {13, 3}};   /* where in the bar, how many steps */
        uint32_t per = 1u + (mix >= 40u) + (mix >= 70u), hd = (uint32_t)BROLE_DRUM[src][BR_HAT], pairs = bars > 1u ? bars / 2u : 1u, span = bars > 1u ? 2u : 1u;
        for (uint32_t pr = 0; pr < pairs; pr++) for (uint32_t r = 0; r < per; r++) {
            uint32_t h = bt_h(var, 900u + r, pr, mix / 35u), k = (h + r * 2u) % 6u, bar = pr * span + (r == 0u ? span - 1u : (h >> 5) % span);   /* (the first one ends the phrase) */
            uint32_t at = bar * spb + RUN[k][0], n = RUN[k][1], kind = (h >> 9) % 8u, up = h >> 13 & 1u;
            uint32_t nr = kind < 5u ? 1u : kind < 7u || mix < 60u ? 2u : 3u;   /* 32nds mostly, triplets, 64ths */
            for (uint32_t q = 0; q < n && at + q < len; q++) {
                step_t *st = seq_step(t, at + q);
                int sl = drum_set(st, hd, 58u + (up ? q : n - 1u - q) * (48u / n));
                if (sl >= 0) st->nr[sl] = (uint8_t)nr;
            }
        }
    }
    if ((bs->flags & BF_FILL) && mix >= 55u && bars > 1u && spb == 16u) {   /* the last bar ends in a fill; (0.46) eight bars and more: every four bars one, each its own */
        static const char *const FILL[4] = {"x.xx", "..xx", "xxxx", "x.x."};
        uint32_t ph = bars >= 8u ? 4u : bars;
        for (uint32_t e = ph; e <= bars; e += ph) {
            uint32_t h = bt_h(var, 500u + (e < bars ? e : 0u), mix / 15u, 0);
            int d = (h >> 6 & 1u) && BROLE_DRUM[src][BR_TOM] >= 0 ? BROLE_DRUM[src][BR_TOM] : BROLE_DRUM[src][BR_SNARE];
            const char *f = FILL[h % 4u];
            if (e < bars && mix < 70u && (e & 4u)) continue;   /* (under 70 %: only the eighth and the last bar) */
            for (uint32_t q = 0; q < 4u; q++) if (f[q] == 'x') drum_set(seq_step(t, e * spb - 4u + q), (uint32_t)d, 72u + q * 13u);
        }
    }
    if (mix >= 70u && BROLE_DRUM[src][BR_CRASH] >= 0 && bs->div == D_16 && !(bs->flags & BF_ROLL) && bs->swing < 60u)
    {
        drum_set(seq_step(t, 0), (uint32_t)BROLE_DRUM[src][BR_CRASH], 96);
        if (bars >= 16u && mix >= 85u) drum_set(seq_step(t, 8u * spb), (uint32_t)BROLE_DRUM[src][BR_CRASH], 88);   /* (0.46) sixteen bars: the second half too */
    }
    if (seq_cur[t] >= len) seq_cursor_set(t, 0);
    edited();
}
static void beat_turn(uint32_t knob, int32_t e)
{
    uint32_t t = sel % NTRK;
    int32_t sg = e > 0 ? 1 : -1;
    if (!drum_grid()) { say("BEAT: A DRUMS TRACK ONLY"); return; }
    if (knob == 0) beat_style[t] = (uint8_t)clampi((int32_t)beat_style[t] + sg, 0, (int32_t)NBSTYLE - 1);
    else if (knob == 1) beat_var[t] = (uint8_t)clampi((int32_t)beat_var[t] + sg, 0, 15);
    else if (knob == 2) beat_mix[t] = (uint8_t)clampi((int32_t)beat_mix[t] + e * 2, 0, 100);
    else beat_bars[t] = (uint8_t)clampi((int32_t)beat_bars[t] + sg, 0, 4);
    beat_make(t);
}
static void beat_knobs(knob_t *k)
{
    static const char *const L[4] = {"STYLE", "VARI", "MIX", "BARS"};
    uint32_t t = sel % NTRK;
    for (uint32_t i = 0; i < 4u; i++) {
        char *v = k[i].value;
        v[0] = 0; k[i].bip = 0; k[i].label = drum_grid() ? L[i] : 0;
        if (i == 0) { fmt_u(v, beat_style[t] + 1u); k[i].v = (float)beat_style[t] / (float)(NBSTYLE - 1u); }
        else if (i == 1) { fmt_u(v, beat_var[t] + 1u); k[i].v = (float)beat_var[t] / 15.0f; }
        else if (i == 2) { fmt_u(v, beat_mix[t]); scat(v, "%"); k[i].v = (float)beat_mix[t] / 100.0f; }
        else { fmt_u(v, 1u << beat_bars[t]); k[i].v = (float)beat_bars[t] / 4.0f; }
    }
}
static void beat_hint(char *b)                  /* "BOOM BAP · 84-96 BPM" */
{
    const bstyle_t *bs = &BSTYLE[beat_style[sel % NTRK] % NBSTYLE];
    b[0] = 0; scat(b, bs->name); scat(b, " \xc2\xb7 "); fmt_u(b + slen(b), bs->lo); scat(b, "-"); fmt_u(b + slen(b), bs->hi); scat(b, " BPM");
}
