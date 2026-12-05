/* SPDX-License-Identifier: GPL-3.0-only */
static int drums_sel(void); static int smp_chop_sel(void);   /* (BOOM, main.c) */
/* OberVave 3 – KEY and SCALE (12.11.2026, Sven: "wenn man SHIFT hält, werden die K-Tasten zu Tasten auf dem Keyboard"):
 * playing without a keyboard. SHIFT held, K1-K6 play the scale's first six degrees from the key; pads 9-16 its first
 * eight (PADS: WHITE = the white keys G4..G5 as before; ENTER on the page). The settings' sc_*, the page SCALE under F6
 * (GLOBAL → OUTPUT → SCALE): KEY, SCALE, CHORD, TUNING.
 * CHORD (3.12.2026, Sven: "dass es dann immer gleich einen Dreiklang spielt"; was PLAY NOTES / CHORDS for the K keys):
 * every note – a MIDI keyboard, K1-K6, the pads – plays a chord: SCALE / SCALE 7 the triad / seventh chord of the
 * key's scale on it (a note off the scale: the scale's note below; on K1-K6 I ii iii IV V vi in a major key), or a
 * fixed shape. It goes in as notes struck together: the arp, REC and a held step take all of it. TUNING (a user's
 * wish: microtonal): just, Pythagorean, meantone, Werckmeister III, maqam Rast relative to KEY, or 19 / 24 / 31 equal
 * steps an octave (each key one step, KEY's note by middle C stays) – the engine's tun16[], the sequencer too. */
enum { SC_MAJOR, SC_MINOR, SC_DORIAN, SC_PHRYG, SC_MIXO, SC_HARM, SC_PMAJ, SC_PMIN, SC_BLUES, NSCALE };
static const char *const SC_NAME[NSCALE] = {"MAJOR", "MINOR", "DORIAN", "PHRYGIAN", "MIXOLYD", "HARM MIN", "PENTA MAJ", "PENTA MIN", "BLUES"};
static const uint8_t SC_N[NSCALE] = {7, 7, 7, 7, 7, 7, 5, 5, 6};
static const uint8_t SC_IV[NSCALE][7] = {
    {0, 2, 4, 5, 7, 9, 11}, {0, 2, 3, 5, 7, 8, 10}, {0, 2, 3, 5, 7, 9, 10}, {0, 1, 3, 5, 7, 8, 10},
    {0, 2, 4, 5, 7, 9, 10}, {0, 2, 3, 5, 7, 8, 11}, {0, 2, 4, 7, 9}, {0, 3, 5, 7, 10}, {0, 3, 5, 6, 7, 10},
};
static const char *const SC_NOTE[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
#define SC_OK 0x5Cu

enum { CH_OFF, CH_SCALE, CH_SCALE7, CH_MAJOR, CH_MINOR, CH_SUS4, CH_POWER, NCHORD };
static const char *const CH_NAME[NCHORD] = {"OFF", "SCALE", "SCALE 7", "MAJOR", "MINOR", "SUS4", "POWER"};
static const int8_t CH_IV[NCHORD][3] = {{0}, {0}, {0}, {4, 7, -1}, {3, 7, -1}, {5, 7, -1}, {7, 12, -1}};   /* above the root */

enum { TU_EQUAL, TU_JUST, TU_PYTH, TU_MEAN, TU_WERCK, TU_RAST, TU_EDO19, TU_EDO24, TU_EDO31, NTUNING };
static const char *const TU_NAME[NTUNING] = {"EQUAL", "JUST", "PYTHAG", "MEANTONE", "WERCKM III", "RAST", "19-EDO", "24-EDO", "31-EDO"};
static const int32_t TU_OFF[TU_RAST + 1][12] = {   /* each degree above KEY: the cents off 12-TET, Q16 semitones */
    {0},
    {0, 7688, 2562, 10251, -8969, -1281, -6407, 1281, 8969, -10251, 11532, -7688},   /* 5-limit just: 16/15 9/8 6/5 5/4 .. */
    {0, 8969, 2562, -3844, 5125, -1281, 7687, 1281, -5125, 3844, -2562, 6406},       /* Pythagorean: pure fifths */
    {0, -15697, -4485, 6727, -8969, 2242, -13454, -2242, -17939, -6727, 4485, -11212},   /* 1/4-comma meantone: pure thirds */
    {0, -6406, -5125, -3844, -6406, -1281, -7687, -2562, -5125, -7687, -2562, -5125},  /* Werckmeister III */
    {0, 0, 0, 0, -32768, 0, 0, 0, 0, 0, 0, -32768},   /* maqam Rast: the third and the seventh a quarter tone flat */
};
static const uint8_t TU_EDO[NTUNING] = {0, 0, 0, 0, 0, 0, 19, 24, 31};

static void tun_apply(void)                     /* the settings' TUNING and KEY into the engine's table */
{
    uint32_t t = set.sc_tun % NTUNING, key = set.sc_key % 12u, n;
    int32_t ref = 60 + (int32_t)key;
    for (n = 0; n < 128u; n++) {
        int32_t off = 0;
        if (TU_EDO[t]) {                        /* each key one step of 12/N semitones, KEY's note by middle C stays */
            int32_t d = (int32_t)n - ref;
            off = ref * 65536 + d * (12 * 65536 / (int32_t)TU_EDO[t]) - (int32_t)n * 65536;
        } else off = TU_OFF[t][(n + 12u - key) % 12u];
        tun16[n] = off;
    }
}

/* ---- CHORD: what each key down plays (+1), and how many keys hold each note (two chords can share one) */
static uint8_t ch_of[128][4], ch_cnt[128];

static uint32_t chord_notes(uint32_t note, uint8_t *out)   /* the chord on note (its root first); returns how many */
{
    uint32_t c = set.sc_chord % NCHORD, k = 0, j;
    if (c == CH_SCALE || c == CH_SCALE7) {      /* stacked thirds of the scale */
        uint32_t s = set.sc_scale % NSCALE, n = SC_N[s], rel = (note + 12u - set.sc_key % 12u) % 12u, d = 0;
        int32_t base = (int32_t)note - (int32_t)rel;   /* KEY in this note's octave */
        while (d + 1u < n && SC_IV[s][d + 1u] <= rel) d++;
        for (j = 0; j < (c == CH_SCALE7 ? 4u : 3u); j++) {
            uint32_t g = d + 2u * j;
            int32_t m = base + 12 * (int32_t)(g / n) + SC_IV[s][g % n];
            if (m >= 0 && m <= 127) out[k++] = (uint8_t)m;
        }
        return k;
    }
    out[k++] = (uint8_t)note;
    for (j = 0; j < 3u && CH_IV[c][j] > 0; j++)
        if (note + (uint32_t)CH_IV[c][j] <= 127u) out[k++] = (uint8_t)(note + (uint32_t)CH_IV[c][j]);
    return k;
}
static void note_in(uint32_t on, uint32_t note, uint32_t vel)   /* a note from the keys or MIDI: alone, or its chord */
{
    uint32_t j;
    note &= 127u;
    if (ch_of[note][0]) {                       /* its chord (as it was struck) lets go – also a new strike of it */
        for (j = 0; j < 4u && ch_of[note][j]; j++) {
            uint32_t m = ch_of[note][j] - 1u;
            if (ch_cnt[m] && !--ch_cnt[m]) note_in1(0, m, 0);
            ch_of[note][j] = 0;
        }
        if (!on) return;
    }
    if (!(set.sc_chord % NCHORD) || drums_sel() || smp_chop_sel()) { note_in1(on, note, vel); return; }   /* (BOOM: a kit, the sampler's slices – one note one hit) */
    if (on) {
        uint8_t m[4];
        uint32_t n = chord_notes(note, m);
        for (j = 0; j < n; j++) {
            ch_of[note][j] = (uint8_t)(m[j] + 1u);
            if (!ch_cnt[m[j]]++) note_in1(1, m[j], vel);
        }
    } else note_in1(0, note, 0);
}
static void chord_clear(void)                   /* all notes off came: forget the chords (their notes are gone) */
{
    uint32_t n, j;
    for (n = 0; n < 128u; n++) { ch_cnt[n] = 0; for (j = 0; j < 4u; j++) ch_of[n][j] = 0; }
}
static void chord_off(void)                     /* CHORD changed or a panic: nothing stays held */
{
    uint32_t n;
    for (n = 0; n < 128u; n++) if (ch_of[n][0]) note_in(0, n, 0);
}

static uint8_t k_sent[6][3], pad_ch[VIBE_PADS][3];   /* the note a held K key / pad plays + 1 (its chord: note_in's) */

static int sc_note(int base, uint32_t deg)      /* degree deg (0 = the key) above base, up through the octaves */
{
    uint32_t s = set.sc_scale % NSCALE, n = SC_N[s];
    return base + (int)set.sc_key % 12 + 12 * (int)(deg / n) + SC_IV[s][deg % n];
}
static int sc_base(int octave) { return (set.sc_chord % NCHORD ? 48 : 60) + 12 * octave; }   /* (chords a little lower: they sound fuller) */

static void sc_name(char *b, uint32_t deg)      /* what degree deg plays: "D" or its chord "Dm", "B°", "G7", "Csus4" */
{
    int r = sc_note(60, deg);
    uint8_t m[4];
    uint32_t n;
    b[0] = 0; scat(b, SC_NOTE[r % 12]);
    if (!(set.sc_chord % NCHORD)) return;
    n = chord_notes((uint32_t)r, m);
    {
        int t = n > 1u ? m[1] - r : 0, f = n > 2u ? m[2] - r : 0, s = n > 3u ? m[3] - r : 0;
        const char *q = t == 7 && f == 12 ? "5" : t == 5 && f == 7 ? "sus4" : t == 4 && f == 7 ? "" : t == 3 && f == 7 ? "m"
                      : t == 3 && f == 6 ? "\xC2\xB0" : t == 4 && f == 8 ? "+" : "?";
        if (s) q = t == 4 && f == 7 && s == 11 ? "maj7" : t == 4 && f == 7 && s == 10 ? "7" : t == 3 && f == 7 && s == 10 ? "m7"
                 : t == 3 && f == 6 && s == 10 ? "\xC3\xB8" : t == 3 && f == 6 && s == 9 ? "\xC2\xB0" "7" : t == 3 && f == 7 && s == 11 ? "mM7"
                 : t == 4 && f == 8 && s == 11 ? "+M7" : "?";
        scat(b, q);
    }
}
static void sc_play(uint32_t deg, int octave, uint32_t vel, uint8_t *sent)   /* the degree's note (note_in makes the chord) */
{
    int n = sc_note(sc_base(octave), deg);
    if (n < 0 || n > 127) return;
    sent[0] = (uint8_t)(n + 1);
    note_in(1, (uint32_t)n, vel);
}
static void sc_stop(uint8_t *sent)
{
    for (uint32_t j = 0; j < 3u; j++) if (sent[j]) { note_in(0, sent[j] - 1u, 0); sent[j] = 0; }
}
static void sc_say(uint32_t deg)                /* the toast: "Dm · D DORIAN" */
{
    static char msg[40];
    sc_name(msg, deg); scat(msg, " \xC2\xB7 "); scat(msg, SC_NOTE[set.sc_key % 12]); scat(msg, " "); scat(msg, SC_NAME[set.sc_scale % NSCALE]);
    if (set.sc_tun % NTUNING) { scat(msg, " \xC2\xB7 "); scat(msg, TU_NAME[set.sc_tun % NTUNING]); }
    say(msg);
}

/* the page SCALE: KEY, SCALE, CHORD, TUNING (PADS: ENTER) */
static const char *const SC_LABEL[4] = {"KEY", "SCALE", "CHORD", "TUNING"};
static void scale_knobs(knob_t *k)
{
    for (int i = 0; i < 4; i++) {
        k[i].label = SC_LABEL[i]; k[i].value[0] = 0; k[i].bip = 0;
        if (i == 0) { scat(k[i].value, SC_NOTE[set.sc_key % 12]); k[i].v = (float)(set.sc_key % 12) / 11.0f; }
        else if (i == 1) { scat(k[i].value, SC_NAME[set.sc_scale % NSCALE]); k[i].v = (float)(set.sc_scale % NSCALE) / (NSCALE - 1); }
        else if (i == 2) { scat(k[i].value, CH_NAME[set.sc_chord % NCHORD]); k[i].v = (float)(set.sc_chord % NCHORD) / (NCHORD - 1); }
        else { scat(k[i].value, TU_NAME[set.sc_tun % NTUNING]); k[i].v = (float)(set.sc_tun % NTUNING) / (NTUNING - 1); }
    }
}
static void scale_turn(int i, int e)
{
    int d = e > 0 ? 1 : -1;
    if (i == 0) { set.sc_key = (uint8_t)((set.sc_key % 12 + 12 + d) % 12); tun_apply(); }
    else if (i == 1) set.sc_scale = (uint8_t)clampi((int32_t)(set.sc_scale % NSCALE) + d, 0, NSCALE - 1);
    else if (i == 2) { chord_off(); set.sc_chord = (uint8_t)clampi((int32_t)(set.sc_chord % NCHORD) + d, 0, NCHORD - 1); }
    else { set.sc_tun = (uint8_t)clampi((int32_t)(set.sc_tun % NTUNING) + d, 0, NTUNING - 1); tun_apply(); }
    set_touch();
}
static void scale_view(void)                    /* under the knobs: an octave of keys, the scale's dotted (the key orange), and what K1-K6 play */
{
    const int x0 = CX0 + 8, kw = 26, y = 202;
    uint32_t s = set.sc_scale % NSCALE, in = 0, root = set.sc_key % 12u;
    for (uint32_t j = 0; j < SC_N[s]; j++) in |= 1u << ((SC_IV[s][j] + root) % 12u);
    static const uint8_t WH[7] = {0, 2, 4, 5, 7, 9, 11}, BK[5] = {1, 3, 6, 8, 10}, BW[5] = {1, 2, 4, 5, 6};   /* BW: the white key a black one sits left of */
    for (int w = 0; w < 7; w++) {
        uint32_t n = WH[w];
        vg_round(x0 + w * kw, y, kw - 2, 62, 3, 0xD8DCE4);
        if (in >> n & 1u) vg_circle(x0 + w * kw + (kw - 2) / 2, y + 50, 6, n == root ? ACCENT : TRK_RGB[sel]);
    }
    for (int b = 0; b < 5; b++) {
        uint32_t n = BK[b]; int bx = x0 + BW[b] * kw - 9;
        vg_round(bx, y, 16, 36, 2, 0x16181D);
        if (in >> n & 1u) vg_circle(bx + 8, y + 26, 5, n == root ? ACCENT : TRK_RGB[sel]);
    }
    int x1 = x0 + 7 * kw + 12;
    vg_text("SHIFT + K1-K6", x1, y - 2, VG_MED, DIM, VG_LEFT);
    for (uint32_t d = 0; d < 6u; d++) {
        char b[8]; sc_name(b, d);
        int cx = x1 + 21 + (int)d * 43;
        vg_round(cx - 20, y + 22, 40, 26, 4, k_sent[d][0] ? TRK_RGB[sel] : CELL2);
        vg_text(b, cx, y + 27, VG_MED, k_sent[d][0] ? 0x000000 : FG, VG_CENTER);
    }
    vg_text(set.sc_pads ? "PADS 9-16: WHITE KEYS \xC2\xB7 ENTER" : "PADS 9-16: THE SCALE \xC2\xB7 ENTER", x1, y + 56, VG_MED, MUTED, VG_LEFT);
}
