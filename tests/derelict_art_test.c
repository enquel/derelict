/* SPDX-License-Identifier: GPL-3.0-only */
/* DERELICT's pictures (firmware/src/derelict_art.c) on tests/ui_test.c's host screen, built with DERELICT_SCENE=1:
 * the splash and filler frames in each DERELICT palette, as PPMs in OUTDIR; and the filler's lifecycle: it shows
 * after SAVER_MS without input, a press brings the page back and is swallowed, SCREEN OFF still darkens it.
 *   derelict_art_test OUTDIR */
#undef DERELICT_SCENE                                  /* (run_tests.sh builds with 0) */
#define DERELICT_SCENE 1
#define UI_TEST_NO_MAIN 1
#include "ui_test.c"

static int art_dump(const char *dir, const char *name)
{
    char path[512];
    FILE *f;
    uint32_t k;
    snprintf(path, sizeof path, "%s/%s.ppm", dir, name);
    f = fopen(path, "wb");
    if (!f)
        return 1;
    fprintf(f, "P6\n240 240\n255\n");
    for (k = 0; k < 240u * 240u; k++) {
        uint16_t c = swap16(host_screen[k]);
        uint8_t rgb[3] = {(uint8_t)((c >> 11) * 255 / 31), (uint8_t)(((c >> 5) & 63) * 255 / 63), (uint8_t)((c & 31) * 255 / 31)};
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
    return 0;
}
static uint32_t art_colours(void)                        /* distinct colours on the screen (a blank one has 1) */
{
    static uint16_t seen[64];
    uint32_t n = 0, k, j;
    for (k = 0; k < 240u * 240u && n < 64u; k++) {
        for (j = 0; j < n && seen[j] != host_screen[k]; j++) ;
        if (j == n)
            seen[n++] = host_screen[k];
    }
    return n;
}

int main(int argc, char **argv)
{
    const char *out = argc > 1 ? argv[1] : "build/derelict_art";
    static const char *const NAME[] = {"SLAB", "VOID", "SODIUM", "RUST"};
    uint32_t p, f, fail = 0;
    char nm[64];
    for (p = 0; p < 4u; p++) {
        ui_power_on();
        settings.palette = UI_DEFAULT_INDEX + p;
        palette_set(UI_DEFAULT_INDEX + p);
        memset(host_screen, 0, sizeof host_screen);
        draw_splash();
        if (art_colours() < 6u) { printf("FAIL: %s splash nearly blank\n", NAME[p]); fail++; }
        snprintf(nm, sizeof nm, "splash_%s", NAME[p]);
        fail += (uint32_t)art_dump(out, nm);
        for (f = 0; f < 3u; f++) {
            fm1_ms = 3723000u + f * 61000u;              /* T+01:02:03, then a minute on each (the structure moves) */
            song.playing = f == 1u;
            ui.force = 1;
            derelict_saver();
            if (art_colours() < 6u) { printf("FAIL: %s filler frame %u nearly blank\n", NAME[p], (unsigned)f); fail++; }
            snprintf(nm, sizeof nm, "filler_%s_%u", NAME[p], (unsigned)f);
            fail += (uint32_t)art_dump(out, nm);
        }
    }
    {   /* the lifecycle on SLAB: idle, the filler, a press, the page back */
        uint32_t t;
        ui_power_on();
        song.playing = 0;
        scr_put(0);                                      /* SCREEN OFF NEVER */
        ui_draw();
        for (t = 0; t < SAVER_MS / 16u + 10u; t++) frame();
        if (scrn.st != SCR_SAVER) { printf("FAIL: no filler after %u ms idle (state %u)\n", (unsigned)SAVER_MS, scrn.st); fail++; }
        fm1_in.buttons = 1u;                             /* a press: swallowed, the page back */
        frame();
        fm1_in.buttons = 0u;
        for (t = 0; t < 40u; t++) frame();
        if (scrn.st != SCR_ON) { printf("FAIL: the page not back after a press (state %u)\n", scrn.st); fail++; }
        scr_put(1);                                      /* SCREEN OFF 5 MIN: the filler, then dark */
        for (t = 0; t < 5u * 60000u / 16u + 10u; t++) frame();
        if (scrn.st != SCR_OFF) { printf("FAIL: SCREEN OFF does not darken the filler (state %u)\n", scrn.st); fail++; }
    }
    printf("derelict_art: splash and filler in 4 palettes, the filler's lifecycle: %s\n", fail ? "FAILED" : "ok");
    return fail != 0;
}
