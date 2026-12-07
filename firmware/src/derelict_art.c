/* SPDX-License-Identifier: GPL-3.0-only */
/* DERELICT (felucca.c DERELICT_SCENE): its pictures, in the palette's own colours, so all of them work in every palette.
 *   derelict_splash  the power-on title (main.c, before the UI; replaces Felucca's square): a brutalist megastructure
 *                    under a mast and its beacon, a hazard band, DERELICT in a stencilled block face, the subtitle,
 *                    the version and the credit
 *   derelict_saver   the filler (ui.c SCR_SAVER): after SAVER_MS with no panel input the page gives way to a slow
 *                    scene: dust drifting in two layers past a ringed planet, a scan line falling, the structure's
 *                    windows going on and off, the beacon on the beat while playing, a ticker (uptime, BPM). Any
 *                    input brings the page back (that press is swallowed, as SCREEN OFF's); SCREEN OFF still darkens
 *                    the screen after its time. The structure moves a pixel or two every minute (no burn-in)
 * The screen is drawn as two 240 x 120 canvases (CV_MAX), everything placed in screen rows: art_* clip to the band */
#define ART_BAND 120
static int32_t art_oy;                                  /* the screen row of the band being drawn */

static void art_rect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t c) { cv_rect(x, y - art_oy, w, h, c); }
static void art_px(int32_t x, int32_t y, uint16_t c) { cv_pset(x, y - art_oy, c); }
static void art_text(int32_t x, int32_t y, const aafont_t *f, const char *s, uint16_t fg, uint16_t bg)
{
    if (y >= art_oy && y + f->h <= art_oy + ART_BAND)    /* a text lies in one band */
        cv_text_on(x, y - art_oy, f, s, fg, bg);
}
static uint32_t art_hash(uint32_t a)
{
    a ^= a >> 16; a *= 0x7FEB352Du; a ^= a >> 15; a *= 0x846CA68Bu; a ^= a >> 16;
    return a;
}

/* the block face: 5 x 7 cells, a row per byte (bit 4 the left column); D E R L I C T only */
static const uint8_t ART_GLYPH[7][7] = {
    {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E},        /* D */
    {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F},        /* E */
    {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11},        /* R */
    {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F},        /* L */
    {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x1F},        /* I */
    {0x0F, 0x10, 0x10, 0x10, 0x10, 0x10, 0x0F},        /* C */
    {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04},        /* T */
};
static int32_t art_glyph_of(char c)
{
    static const char K[] = "DERLICT";
    int32_t i;
    for (i = 0; K[i]; i++)
        if (K[i] == c)
            return i;
    return -1;
}
/* s in the block face, cells of z px, a z px gap: its width; a stencil cut (a BG row) through the middle row */
static int32_t art_block_text(int32_t x, int32_t y, int32_t z, const char *s, uint16_t fg, uint16_t shade, uint16_t bg)
{
    int32_t x0 = x, r, k, pass;
    for (pass = 0; pass < 2; pass++) {                 /* the shade 2 px down right, then the face */
        const char *p;
        x = x0;
        for (p = s; *p; p++, x += 6 * z) {
            int32_t g = art_glyph_of(*p);
            if (g < 0)
                continue;
            for (r = 0; r < 7; r++)
                for (k = 0; k < 5; k++)
                    if (ART_GLYPH[g][r] >> (4 - k) & 1u)
                        art_rect(x + k * z + (pass ? 0 : 2), y + r * z + (pass ? 0 : 2), z, z, pass ? fg : shade);
        }
    }
    art_rect(x0, y + 3 * z + z / 2, x - x0, 1, bg);     /* the stencil cut */
    return x - x0 - z;
}

/* the megastructure, its ground at gy, moved dx: a tower, the main slab with its window grid, a cantilevered block
 * on two piers over it, an annex, a mast with the beacon. lit(i): window i on */
static void art_structure(int32_t dx, int32_t gy, uint32_t seed, uint32_t lit_div, int beacon)
{
    int32_t top = gy - 129, r, c, i = 0;
    art_rect(dx + 28, top + 35, 30, gy - top - 35, T_SURF);            /* tower */
    art_rect(dx + 58, top + 59, 124, gy - top - 59, T_RAISE);          /* main slab */
    art_rect(dx + 182, top + 77, 30, gy - top - 77, T_SURF);           /* annex */
    art_rect(dx + 70, top + 47, 6, 12, T_RAISE);                       /* piers */
    art_rect(dx + 160, top + 47, 6, 12, T_RAISE);
    art_rect(dx + 44, top + 23, 152, 24, T_SURF);                      /* the cantilever */
    art_rect(dx + 44, top + 47, 152, 2, T_LINE);                       /* its underside */
    art_rect(dx + 50, top + 32, 140, 4, T_BG);                         /* its ribbon window */
    for (c = 0; c < 7; c++)
        art_rect(dx + 50 + c * 20, top + 32, 1, 4, T_SURF);
    art_rect(dx + 120, top + 59, 1, gy - top - 59, T_LINE);            /* the slab's seam */
    for (r = 0; top + 65 + r * 10 + 3 < gy - 4; r++)                   /* window slits */
        for (c = 0; c < 12; c++, i++) {
            uint32_t h = art_hash(seed * 977u + (uint32_t)i * 7919u + lit_div);
            art_rect(dx + 63 + c * 10, top + 65 + r * 10, 6, 3, h % 9u == 0u ? T_ACCENT : T_BG);
        }
    for (r = 0; top + 43 + r * 8 < gy - 4; r++)                        /* the tower's slots */
        art_rect(dx + 36, top + 43 + r * 8, 14, 2, T_BG);
    art_rect(dx + 150, top + 3, 1, 20, T_MID);                         /* the mast */
    art_rect(dx + 146, top + 9, 9, 1, T_MID);
    art_rect(dx + 149, top, 3, 3, beacon ? T_REC : T_DIM);             /* the beacon */
    art_rect(0, gy, 240, 1, T_LINE);                                   /* the ground */
}
static void art_hazard(int32_t y, int32_t h)                           /* a diagonal hazard band */
{
    int32_t x, j;
    for (j = 0; j < h; j++)
        for (x = 0; x < 240; x++)
            art_px(x, y + j, ((x + j) / 6) & 1 ? T_BG : T_ACCENT);
}

static void derelict_splash(void)
{
    static const char SUB[] = "small mandi machine", ID[] = "FM-1_2049", CR[] = "after Felucca";
    int32_t b;
    lcd_fill(0, 0, 240, 240, T_BG);
    for (b = 0; b < 2; b++) {
        int32_t x, y;
        art_oy = b * ART_BAND;
        cv_begin(240, ART_BAND, T_BG);
        for (y = 4; y < 240; y += 12)                                  /* the survey grid */
            for (x = 6; x < 240; x += 12)
                art_px(x, y, T_LINE);
        art_text(10, 6, &AF_S, ID, T_MID, T_BG);
        art_text(230 - text_w(&AF_S, "SECTOR 07"), 6, &AF_S, "SECTOR 07", T_MID, T_BG);
        art_structure(0, 152, 7u, 0u, 1);
        art_hazard(156, 6);
        art_block_text(27, 168, 4, "DERELICT", T_TEXT, T_RAISE, T_BG);
        art_text((240 - text_w(&AF_M, SUB)) / 2, 198, &AF_M, SUB, T_THEME, T_BG);
        art_rect(10, 220, 220, 1, T_LINE);
        art_text(10, 222, &AF_S, FELUCCA_VERSION, T_MID, T_BG);
        art_text(230 - text_w(&AF_S, CR), 222, &AF_S, CR, T_MID, T_BG);
        cv_blit(0, (uint32_t)art_oy);
    }
    lcd_sync();
}

/* the filler's frame, at most every SAVER_FRAME_MS */
#define SAVER_FRAME_MS 80u
static char *art_num(char *p, uint32_t v, uint32_t digits)
{
    uint32_t k;
    for (k = digits; k--;) {
        p[k] = (char)('0' + v % 10u);
        v /= 10u;
    }
    return p + digits;
}
/* a ringed planet: its disc (SURF), lit rim (MID), a ring tilted across it, the half behind the disc hidden */
static void art_planet(int32_t cx, int32_t cy, int32_t r)
{
    int32_t y, x, k;
    for (y = -r; y <= r; y++)
        for (x = -r; x <= r; x++)
            if (x * x + y * y <= r * r)
                art_px(cx + x, cy + y, x * x + y * y >= (r - 1) * (r - 1) && x + y < 0 ? T_MID : T_SURF);
    for (k = 0; k < 360; k++) {                        /* the ring: an ellipse 2.2 r by 0.45 r, sheared ~ -14 deg */
        static const int16_t S[16] = {0, 98, 181, 236, 255, 236, 181, 98, 0, -98, -181, -236, -255, -236, -181, -98};
        int32_t a = k * 16 / 360, f = k * 16 % 360, s0 = S[a & 15], s1 = S[(a + 1) & 15];
        int32_t c0 = S[(a + 4) & 15], c1 = S[(a + 5) & 15];
        int32_t sn = s0 + (s1 - s0) * f / 360, cs = c0 + (c1 - c0) * f / 360;
        int32_t ex = cs * r * 22 / 10 / 255, ey = sn * r * 45 / 100 / 255;
        int32_t rx = ex, ry = ey - ex / 4;              /* (the tilt: a shear) */
        if (sn < 0 && rx * rx + ry * ry < r * r)       /* behind the disc */
            continue;
        art_px(cx + rx, cy + ry, T_THEME);
    }
}
static void derelict_saver(void)
{
    static uint32_t last;
    uint32_t t = fm1_ms, i, beat = song.g[G_BPM] > 0 ? 60000u / (uint32_t)song.g[G_BPM] : 1000u;
    int32_t b, dx = (int32_t)((t / 60000u) % 5u) - 2, scan = (int32_t)((t / 45u) % 200u);
    int beacon = song.playing ? t % beat < 110u : t % 2400u < 140u;
    char tick[40], *p = tick;
    if (!ui.force && t - last < SAVER_FRAME_MS)
        return;
    ui.force = 0;
    last = t;
    {   /* the ticker: DERELICT  T+HH:MM:SS  076 BPM */
        uint32_t s = t / 1000u;
        static const char A[] = "T+", B[] = " BPM";
        for (i = 0; A[i]; i++) *p++ = A[i];
        p = art_num(p, s / 3600u % 100u, 2); *p++ = ':';
        p = art_num(p, s / 60u % 60u, 2); *p++ = ':';
        p = art_num(p, s % 60u, 2); *p++ = ' '; *p++ = ' ';
        p = art_num(p, (uint32_t)song.g[G_BPM] % 1000u, 3);
        for (i = 0; B[i]; i++) *p++ = B[i];
        *p = 0;
    }
    for (b = 0; b < 2; b++) {
        art_oy = b * ART_BAND;
        cv_begin(240, ART_BAND, T_BG);
        art_planet(176, 42, 22);
        for (i = 0; i < 56u; i++) {                                   /* dust: far (slow, dim), near (faster) */
            uint32_t h = art_hash(i + 101u), near = i >= 40u;
            int32_t x = (int32_t)((h % 240u + 240u * 64u - (t / (near ? 60u : 180u)) % 240u) % 240u);
            int32_t y = (int32_t)((h >> 8) % 196u);
            art_px(x, y, near ? T_TEXT : T_DIM);
            if (near)
                art_px(x + 1, y, T_MID);
        }
        art_rect(0, scan, 240, 1, T_THEME);                          /* the scan line, its trail */
        art_rect(0, scan - 3, 240, 2, T_TINT);
        for (i = 0; i < 16u; i++) {                                   /* the far skyline */
            uint32_t h = art_hash(i * 31u + 5u);
            int32_t w = 10 + (int32_t)(h % 14u), hh = 8 + (int32_t)((h >> 5) % 34u);
            art_rect((int32_t)(i * 15u) - 4 + dx, 200 - hh, w, hh, T_TINT);
            if ((h >> 12) % 3u == 0u)
                art_px((int32_t)(i * 15u) + w / 2 + dx, 200 - hh - 1, (t / 1700u + i) % 5u ? T_DIM : T_REC);
        }
        art_structure(dx, 200, 3u, t / 3500u, beacon);
        art_hazard(203, 3);
        art_text(10, 214, &AF_S, "DERELICT", T_THEME, T_BG);
        art_text(230 - text_w(&AF_S, tick), 214, &AF_S, tick, T_MID, T_BG);
        cv_blit(0, (uint32_t)art_oy);
    }
}
