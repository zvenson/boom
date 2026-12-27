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
#define NBSTYLE 17u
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
    {"HATS ONLY", D_16, 50, 16, 60, 180, 0, {{0}}},   /* (0.49) no groove: the hats alone, for a second drums track */
};
/* (0.49, Sven 18.12.2026: "die Beats aufteilen in Beat und Hihats, so dass man das noch besser kombinieren kann") the HATS,
 * SHIFT held in BEAT: HATS (AUTO: the style's own, or one of these) · H-VARI · ROLLS · SWING. Chosen, they take the place of
 * the style's hat, open hat and ride lanes. res: the steps a bar the patterns are written in (16, or 8: a ride's eighths),
 * laid on the style's grid, whatever it is. BF_ROLL: hat runs come with MIX (ROLLS on AUTO). */
typedef struct { const char *name; uint8_t res, flags; blane_t lane[3]; } bhats_t;
#define NBHATS 17u
static const bhats_t BHATS[NBHATS] = {
    {"8THS", 16, 0, {{BR_HAT, 2, {"x.x.x.x.x.x.x.x.", "x.x.x.x.x.x.x.xm"}}, {BR_OPEN, 1, {"..............6."}}}},
    {"16THS", 16, 0, {{BR_HAT, 3, {"xmxmxmxmxmxmxmxm", "xgmgxgmgxgmgxgmg", "Xmxmxmxmxmxmxmxm"}}, {BR_OPEN, 1, {"......7.......6."}}}},
    {"QUARTERS", 16, 0, {{BR_HAT, 2, {"x...x...x...x...", "X...x...X...x..."}}, {BR_OPEN, 1, {"..............6."}}}},
    {"OFFBEAT", 16, 0, {{BR_OPEN, 2, {"..x...x...x...x.", "..x...x...x...xm"}}, {BR_HAT, 2, {"5...5...5...5...", "m...m...m...m..."}}}},
    {"TECHNO", 16, 0, {{BR_HAT, 3, {"..x...x...x...x.", "m.x.m.x.m.x.m.x.", "mmxmmmxmmmxmmmxm"}}, {BR_OPEN, 1, {"..............5."}}}},
    {"SKIPPY", 16, 0, {{BR_HAT, 3, {"..x...x...x...x.", "m.x.m.x.m.x.m.x.", "m.xm..x.m.xm..xm"}}, {BR_OPEN, 1, {"......6.......7."}}}},
    {"GALLOP", 16, 0, {{BR_HAT, 2, {"x.xxx.xxx.xxx.xx", "xxx.xxx.xxx.xxx."}}, {BR_OPEN, 1, {"..............6."}}}},
    {"SHAKER", 16, 0, {{BR_HAT, 2, {"m.mmm.mmm.mmm.mm", "gmXmgmXmgmXmgmXm"}}, {BR_OPEN, 1, {"......5.......5."}}}},
    {"FUNK", 16, 0, {{BR_HAT, 3, {"Xgxgxgxgxgxgxg.g", "xgxgXgxgxgxgXg.g", "xgxgxgxgxgxgxg.."}}, {BR_OPEN, 1, {"..............6."}}}},
    {"TRAP", 16, BF_ROLL, {{BR_HAT, 3, {"x.x.x.x.x.x.x.x.", "x.x.x.xxx.x.x.x.", "xxx.x.x.x.xxx.x."}}, {BR_OPEN, 1, {"..............5."}}}},
    {"DRILL", 16, BF_ROLL, {{BR_HAT, 2, {"x..x..x.x..x..x.", "x.xx..x.x.xx..x."}}, {BR_OPEN, 1, {"......6........."}}}},
    {"POLY", 16, 0, {{BR_HAT, 2, {"x..x..x..x..x.x.", "x.xx.xx.xx.xx.x."}}, {BR_OPEN, 1, {"..............7."}}}},   /* (threes over the four) */
    {"SPARSE", 16, 0, {{BR_HAT, 3, {"m...m.m...m...m.", "m.m...m.m.m...m.", "..m...m...m.m.m."}}, {BR_OPEN, 1, {"..............7."}}}},
    {"BOSSA", 16, 0, {{BR_HAT, 2, {"m.m.m.m.m.m.m.m.", "m.mgm.mgm.mgm.mg"}}, {BR_OPEN, 1, {"..............7."}}}},
    {"RIDE", 16, 0, {{BR_RIDE, 3, {"x.x.x.x.x.x.x.x.", "X.x.X.x.X.x.X.x.", "x.xmx.x.x.xmx.x."}}, {BR_HAT, 1, {"....m.......m..."}}}},
    {"JAZZ RIDE", 8, 0, {{BR_RIDE, 3, {"m.Xmm.Xm", "m.Xmm.X.", "mmXmm.Xm"}}, {BR_HAT, 1, {"..x...x."}}}},
    {"NONE", 16, 0, {{0}}},                     /* (the groove alone: the hats on another track) */
};
static int beat_hatpg;                          /* (0.49, Sven: "das findet man nicht") the HATS a page of their own: SEQ in BEAT,
                                                 * the tab reads HATS – SHIFT held in BEAT shows it too */
#define BEAT_HATS (beat_hatpg || seq_shift)
/* (0.50, Sven: "8 machen") the eight values are the track's, saved with the pattern (seqtrk_t.beat): a pattern loaded shows
 * the beat it holds, and UNDO takes the knobs back with the steps. BARS' bit 7: made once (else the defaults) */
enum { BV_STYLE, BV_VAR, BV_MIX, BV_BARS, BV_HATS, BV_HVAR, BV_ROLL, BV_SWING };   /* hats 0 AUTO, 1 .. NBHATS · H-VARI 0 AUTO, 1 .. 16 ·
                                                 * ROLLS 0 AUTO, 1 OFF, 2 .. 11 = 10 .. 100 % · SWING 0 AUTO, 50 .. 75 · bars: index 0 .. 4 = 1 .. 16 */
static uint8_t *beat_v(uint32_t t)
{
    uint8_t *b = pat.trk[t % NTRK].beat;
    if (!(b[BV_BARS] & 0x80u)) { memset(b, 0, 8); b[BV_MIX] = 40; b[BV_BARS] = 0x80u | 1u; }
    return b;
}
#define BEAT_BARS(t) (beat_v(t)[BV_BARS] & 7u)
static uint32_t bt_h(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    uint32_t x = (a + 1u) * 0x9E3779B1u ^ (b + 0x7F4Au) * 0x85EBCA6Bu ^ (c + 11u) * 0xC2B2AE35u ^ (d + 3u) * 0x27D4EB2Fu;
    x ^= x >> 15; x *= 0x2C1B3C6Du; x ^= x >> 12; x *= 0x297A2D39u; x ^= x >> 15;
    return x;
}
static int beat_hatrole(uint32_t r) { return r == BR_HAT || r == BR_OPEN || r == BR_RIDE; }
static void beat_lane(uint32_t t, const blane_t *ln, uint32_t l, uint32_t var, uint32_t res, uint32_t src, uint32_t mix, uint32_t spb, uint32_t bars)
{                                               /* one lane into the track; res: its pattern's steps a bar (0.49: the HATS' may differ) */
    static const uint8_t OPT_VEL[NBROLE] = {88, 44, 80, 58, 80, 60, 72, 70, 96, 80};
    int d = BROLE_DRUM[src][ln->role];
    uint32_t vi = var ? bt_h(var, l, 77u, 0) % ln->n : 0u;
    if (d < 0) return;
    for (uint32_t bar = 0; bar < bars; bar++) {
        uint32_t pi = ln->role == BR_KICK && mix >= 35u && (bar & 1u) ? (vi + 1u) % ln->n : vi;   /* (the kick answers itself in every other bar) */
        if (bars >= 8u && mix >= 45u && (bar & 3u) == 3u && (ln->role == BR_KICK || ln->role == BR_SNARE)) pi = (vi + 2u + (bar >> 2)) % ln->n;   /* (0.46) eight bars and more: the fourth bar of a phrase turns */
        const char *p = ln->p[pi];
        uint32_t pl = slen(p);
        for (uint32_t s = 0; s < spb; s++) {
            uint32_t g = bar * spb + s;
            if (g * res % spb) continue;        /* (eighths on a grid of sixteenths: every other step) */
            char c = p[g * res / spb % pl];
            uint32_t h = bt_h(var, l, bar, s);
            int32_t vel = 0;
            if (c == 'X') vel = 118; else if (c == 'x') vel = ln->role == BR_HAT && (s & 1u) ? 74 : 100; else if (c == 'm') vel = 78; else if (c == 'g') vel = 40;
            else if (c >= '1' && c <= '9' && (int32_t)mix + (int32_t)(h % 21u) - 10 >= (c - '0') * 10) vel = OPT_VEL[ln->role];
            if (!vel) continue;
            vel += (int32_t)(h >> 8 & 15u) - 7;   /* a hand, not a machine */
            drum_set(seq_step(t, g), (uint32_t)d, (uint32_t)clampi(vel, 12, 127));
        }
    }
}
static uint32_t beat_hs(uint32_t t)             /* (0.49) the hats in use: 0 the style's own, else BHATS[n - 1] (HATS ONLY on AUTO: eighths) */
{
    return beat_v(t)[BV_HATS] ? beat_v(t)[BV_HATS] : BSTYLE[beat_v(t)[BV_STYLE] % NBSTYLE].lane[0].n ? 0u : 1u;
}
static void beat_make(uint32_t t)               /* the eight values -> the track's steps (one undo for a knob's turn) */
{
    const bstyle_t *bs = &BSTYLE[beat_v(t)[BV_STYLE] % NBSTYLE];
    seqtrk_t *tk = &pat.trk[t];
    uint32_t src = live_p[t].v[P_KIT_SRC] % 4u, var = beat_v(t)[BV_VAR] % 16u, mix = beat_v(t)[BV_MIX], spb = bs->spb, bars = 1u << (BEAT_BARS(t) % 5u), len;
    uint32_t hs = beat_hs(t), hv = beat_v(t)[BV_HVAR] ? beat_v(t)[BV_HVAR] - 1u : var, rm;   /* (0.49: all on AUTO, the beat of 0.48) */
    while (bars > 1u && bars * spb > SEQ_STEPS) bars >>= 1;   /* (0.46: up to 16 bars – as many as the track holds) */
    len = bars * spb;
    undo_mark();
    tk->len = (uint16_t)len; tk->div = bs->div; tk->swing = beat_v(t)[BV_SWING] ? beat_v(t)[BV_SWING] : bs->swing; tk->tm = 0; tk->ts = tk->te = 0;
    for (uint32_t i = 0; i < len; i++) step_clear(seq_step(t, i));
    for (uint32_t l = 0; l < 7u && bs->lane[l].n; l++) {
        const blane_t *ln = &bs->lane[l];
        if (hs && beat_hatrole(ln->role)) continue;   /* (0.49) the HATS chosen take their place */
        beat_lane(t, ln, l, beat_hatrole(ln->role) ? hv : var, spb, src, mix, spb, bars);
    }
    if (hs) for (uint32_t l = 0; l < 3u && BHATS[hs - 1u].lane[l].n; l++) beat_lane(t, &BHATS[hs - 1u].lane[l], 20u + l, hv, BHATS[hs - 1u].res, src, mix, spb, bars);
    rm = beat_v(t)[BV_ROLL] ? (beat_v(t)[BV_ROLL] - 1u) * 10u : ((hs ? BHATS[hs - 1u].flags : bs->flags) & BF_ROLL) ? mix : 0u;   /* (0.49) ROLLS: AUTO goes with MIX */
    if (rm >= 10u && spb == 16u) {              /* (0.45, Sven: "bei Trap vermisse ich diese Hi-Hat-Fill-Dinger … 32tel") hat RUNS:
                                                 * two to four steps in a row, each hit twice (32nds), three times (triplets) or –
                                                 * high ROLLS – four times, getting louder or softer; one, two, three a pair of bars */
        static const uint8_t RUN[6][2] = {{14, 2}, {6, 2}, {12, 4}, {10, 2}, {4, 4}, {13, 3}};   /* where in the bar, how many steps */
        uint32_t per = 1u + (rm >= 40u) + (rm >= 70u), hd = (uint32_t)BROLE_DRUM[src][BR_HAT], pairs = bars > 1u ? bars / 2u : 1u, span = bars > 1u ? 2u : 1u;
        for (uint32_t pr = 0; pr < pairs; pr++) for (uint32_t r = 0; r < per; r++) {
            uint32_t h = bt_h(hv, 900u + r, pr, rm / 35u), k = (h + r * 2u) % 6u, bar = pr * span + (r == 0u ? span - 1u : (h >> 5) % span);   /* (the first one ends the phrase) */
            uint32_t at = bar * spb + RUN[k][0], n = RUN[k][1], kind = (h >> 9) % 8u, up = h >> 13 & 1u;
            uint32_t nr = kind < 5u ? 1u : kind < 7u || rm < 60u ? 2u : 3u;   /* 32nds mostly, triplets, 64ths */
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
    undo_mark();                                /* (0.50: before the values change – UNDO takes them back too) */
    if (BEAT_HATS) {                            /* (0.49) the HATS page (or SHIFT) */
        if (knob == 0) beat_v(t)[BV_HATS] = (uint8_t)clampi((int32_t)beat_v(t)[BV_HATS] + sg, 0, (int32_t)NBHATS);
        else if (knob == 1) beat_v(t)[BV_HVAR] = (uint8_t)clampi((int32_t)beat_v(t)[BV_HVAR] + sg, 0, 16);
        else if (knob == 2) beat_v(t)[BV_ROLL] = (uint8_t)clampi((int32_t)beat_v(t)[BV_ROLL] + sg, 0, 11);
        else {                                  /* AUTO, 50 .. 75 % */
            int32_t w = beat_v(t)[BV_SWING] ? (int32_t)beat_v(t)[BV_SWING] + sg : sg > 0 ? 50 : 0;
            beat_v(t)[BV_SWING] = (uint8_t)(w < 50 ? 0 : clampi(w, 50, 75));
        }
    }
    else if (knob == 0) beat_v(t)[BV_STYLE] = (uint8_t)clampi((int32_t)beat_v(t)[BV_STYLE] + sg, 0, (int32_t)NBSTYLE - 1);
    else if (knob == 1) beat_v(t)[BV_VAR] = (uint8_t)clampi((int32_t)beat_v(t)[BV_VAR] + sg, 0, 15);
    else if (knob == 2) beat_v(t)[BV_MIX] = (uint8_t)clampi((int32_t)beat_v(t)[BV_MIX] + e * 2, 0, 100);
    else beat_v(t)[BV_BARS] = (uint8_t)(0x80 | clampi((int32_t)BEAT_BARS(t) + sg, 0, 4));
    beat_make(t);
}
static void beat_knobs(knob_t *k)
{
    static const char *const L[4] = {"STYLE", "VARI", "MIX", "BARS"}, *const H[4] = {"HATS", "H-VARI", "ROLLS", "SWING"};
    uint32_t t = sel % NTRK;
    for (uint32_t i = 0; i < 4u; i++) {
        char *v = k[i].value;
        v[0] = 0; k[i].bip = 0; k[i].label = drum_grid() ? (BEAT_HATS ? H : L)[i] : 0;
        if (BEAT_HATS) {                        /* (0.49) */
            if (i == 0) { scat(v, beat_v(t)[BV_HATS] ? BHATS[beat_v(t)[BV_HATS] - 1u].name : "AUTO"); k[i].v = (float)beat_v(t)[BV_HATS] / (float)NBHATS; }
            else if (i == 1) { if (beat_v(t)[BV_HVAR]) fmt_u(v, beat_v(t)[BV_HVAR]); else scat(v, "AUTO"); k[i].v = (float)beat_v(t)[BV_HVAR] / 16.0f; }
            else if (i == 2) { if (beat_v(t)[BV_ROLL] > 1u) { fmt_u(v, (beat_v(t)[BV_ROLL] - 1u) * 10u); scat(v, "%"); } else scat(v, beat_v(t)[BV_ROLL] ? "OFF" : "AUTO"); k[i].v = (float)beat_v(t)[BV_ROLL] / 11.0f; }
            else { if (beat_v(t)[BV_SWING]) { fmt_u(v, beat_v(t)[BV_SWING]); scat(v, "%"); } else scat(v, "AUTO"); k[i].v = beat_v(t)[BV_SWING] ? (float)(beat_v(t)[BV_SWING] - 49u) / 26.0f : 0.0f; }
        }
        else if (i == 0) { fmt_u(v, beat_v(t)[BV_STYLE] + 1u); k[i].v = (float)beat_v(t)[BV_STYLE] / (float)(NBSTYLE - 1u); }
        else if (i == 1) { fmt_u(v, beat_v(t)[BV_VAR] + 1u); k[i].v = (float)beat_v(t)[BV_VAR] / 15.0f; }
        else if (i == 2) { fmt_u(v, beat_v(t)[BV_MIX]); scat(v, "%"); k[i].v = (float)beat_v(t)[BV_MIX] / 100.0f; }
        else { fmt_u(v, 1u << BEAT_BARS(t)); k[i].v = (float)BEAT_BARS(t) / 4.0f; }
    }
}
static void beat_hint(char *b)                  /* "BOOM BAP + TRAP HATS · 84-96 BPM" */
{
    uint32_t t = sel % NTRK, hs = beat_hs(t);
    const bstyle_t *bs = &BSTYLE[beat_v(t)[BV_STYLE] % NBSTYLE];
    b[0] = 0;
    if (BEAT_HATS) { scat(b, "HATS: "); if (hs) scat(b, BHATS[hs - 1u].name); else { scat(b, "AUTO ("); scat(b, bs->name); scat(b, ")"); } scat(b, " \xc2\xb7 ENTER: NEW HATS"); return; }   /* (0.49) */
    scat(b, bs->name);
    if (hs && bs->lane[0].n) { scat(b, " + "); scat(b, BHATS[hs - 1u].name); scat(b, " HATS"); }
    else if (hs) { scat(b, ": "); scat(b, BHATS[hs - 1u].name); }
    scat(b, " \xc2\xb7 "); fmt_u(b + slen(b), bs->lo); scat(b, "-"); fmt_u(b + slen(b), bs->hi); scat(b, " BPM");
    scat(b, slen(b) < 24u ? " \xc2\xb7 SEQ: HATS \xc2\xb7 ENTER: DICE" : slen(b) < 38u ? " \xc2\xb7 SEQ: HATS" : "");
}
static void beat_dice(int hats_only)            /* (0.49) ENTER in BEAT: a style, its take and hats at random – SHIFT + ENTER: only the
                                                 * hats; MIX, BARS, ROLLS and SWING stay */
{
    static uint32_t n;
    static char m[48];
    uint32_t t = sel % NTRK, h = bt_h(o3_ms, n++, 4242u, t), hs;
    if (!drum_grid()) { say("BEAT: A DRUMS TRACK ONLY"); return; }
    undo_mark();
    if (!hats_only) { beat_v(t)[BV_STYLE] = (uint8_t)(h % (NBSTYLE - 1u)); beat_v(t)[BV_VAR] = (uint8_t)(h >> 8 & 15u); }   /* (not HATS ONLY) */
    beat_v(t)[BV_HATS] = (uint8_t)((h >> 24 & 3u) || hats_only ? 1u + (h >> 12) % (NBHATS - 1u) : 0u);   /* (a quarter of the time the style's own; never NONE) */
    beat_v(t)[BV_HVAR] = (uint8_t)(1u + (h >> 20 & 15u));
    beat_make(t);
    hs = beat_hs(t);
    m[0] = 0; scat(m, BSTYLE[beat_v(t)[BV_STYLE] % NBSTYLE].name); scat(m, " + "); scat(m, hs ? BHATS[hs - 1u].name : "ITS OWN"); scat(m, " HATS");
    say(m);
}
