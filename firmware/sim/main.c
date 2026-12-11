/*
 * SHURIKEN Mk.I - desktop emulator entry point (SDL + LVGL).
 *
 * Creates a 240x240 SDL window, wires the sim board into the portable app, and runs the
 * LVGL loop. With --screenshot <path> it renders a few frames headlessly-ish, writes a BMP
 * of the active screen, and exits (used by scripts/shot.sh and local CI).
 *
 * Usage:
 *   shuriken_sim                      interactive window (arrows + enter + backspace)
 *   shuriken_sim --screenshot out.bmp [--frames N]
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL2/SDL.h>
#include "lvgl.h"

#include "app/app.h"
#include "board.h"

/* Defined in board/sim/board_sim.c, not part of the board.h seam. */
void board_sim_push_key(board_t *b, board_key_t key);

#define DISP_W 240
#define DISP_H 240

/* Inject a comma-separated key sequence through the sim board (for scripted screenshots). */
static void inject_keys(board_t *board, const char *csv)
{
    char tmp[128];
    strncpy(tmp, csv, sizeof(tmp) - 1);
    tmp[sizeof(tmp) - 1] = 0;
    for (char *tok = strtok(tmp, ","); tok; tok = strtok(NULL, ",")) {
        board_key_t k = BOARD_KEY_NONE;
        if      (!strcmp(tok, "up"))    k = BOARD_KEY_UP;
        else if (!strcmp(tok, "down"))  k = BOARD_KEY_DOWN;
        else if (!strcmp(tok, "left"))  k = BOARD_KEY_LEFT;
        else if (!strcmp(tok, "right")) k = BOARD_KEY_RIGHT;
        else if (!strcmp(tok, "ok"))    k = BOARD_KEY_OK;
        else if (!strcmp(tok, "back"))  k = BOARD_KEY_BACK;
        board_sim_push_key(board, k);
        for (int i = 0; i < 4; i++) { app_tick(); lv_timer_handler(); }
        board_sim_push_key(board, BOARD_KEY_NONE);
        for (int i = 0; i < 2; i++) { app_tick(); lv_timer_handler(); }
    }
}

static board_key_t key_from_sdl(void)
{
    const Uint8 *s = SDL_GetKeyboardState(NULL);
    if (s[SDL_SCANCODE_UP])        return BOARD_KEY_UP;
    if (s[SDL_SCANCODE_DOWN])      return BOARD_KEY_DOWN;
    if (s[SDL_SCANCODE_LEFT])      return BOARD_KEY_LEFT;
    if (s[SDL_SCANCODE_RIGHT])     return BOARD_KEY_RIGHT;
    if (s[SDL_SCANCODE_RETURN])    return BOARD_KEY_OK;
    if (s[SDL_SCANCODE_BACKSPACE]) return BOARD_KEY_BACK;
    return BOARD_KEY_NONE;
}

/* Write an LVGL ARGB8888 snapshot to a 24-bit BMP (no external deps). Convert to PNG
 * downstream with `sips -s format png`. */
static int write_bmp_argb8888(const char *path, const uint8_t *data,
                              uint32_t w, uint32_t h, uint32_t stride)
{
    FILE *f = fopen(path, "wb");
    if (!f) return -1;

    const uint32_t row_bytes = w * 3;
    const uint32_t pad = (4 - (row_bytes % 4)) % 4;
    const uint32_t img_bytes = (row_bytes + pad) * h;
    const uint32_t off = 14 + 40;
    const uint32_t file_bytes = off + img_bytes;

    uint8_t hdr[54] = {0};
    hdr[0] = 'B'; hdr[1] = 'M';
    memcpy(hdr + 2, &file_bytes, 4);
    memcpy(hdr + 10, &off, 4);
    uint32_t dib = 40;      memcpy(hdr + 14, &dib, 4);
    memcpy(hdr + 18, &w, 4);
    memcpy(hdr + 22, &h, 4);
    uint16_t planes = 1;    memcpy(hdr + 26, &planes, 2);
    uint16_t bpp = 24;      memcpy(hdr + 28, &bpp, 2);
    memcpy(hdr + 34, &img_bytes, 4);
    fwrite(hdr, 1, 54, f);

    uint8_t padbuf[3] = {0};
    /* BMP rows are bottom-up. ARGB8888 in memory is little-endian: [B,G,R,A]. */
    for (int32_t y = (int32_t)h - 1; y >= 0; y--) {
        const uint8_t *row = data + (uint32_t)y * stride;
        for (uint32_t x = 0; x < w; x++) {
            const uint8_t *px = row + x * 4; /* B,G,R,A */
            fwrite(px, 1, 3, f);             /* BMP wants B,G,R */
        }
        if (pad) fwrite(padbuf, 1, pad, f);
    }
    fclose(f);
    return 0;
}

/* Offscreen LVGL display for headless screenshots (no SDL window needed). */
static lv_color_t s_offscreen_buf[DISP_W * DISP_H];
static void flush_noop(lv_display_t *d, const lv_area_t *a, uint8_t *px)
{
    (void)a; (void)px;
    lv_display_flush_ready(d);
}

static int take_screenshot(const char *path)
{
    lv_obj_t *scr = lv_screen_active();
    lv_obj_update_layout(scr);
    lv_draw_buf_t *snap = lv_snapshot_take(scr, LV_COLOR_FORMAT_ARGB8888);
    if (!snap) {
        fprintf(stderr, "FAIL screenshot: lv_snapshot_take returned NULL\n");
        return -1;
    }
    int rc = write_bmp_argb8888(path, snap->data, snap->header.w, snap->header.h,
                                snap->header.stride);
    lv_draw_buf_destroy(snap);
    if (rc) { fprintf(stderr, "FAIL screenshot: cannot write %s\n", path); return -1; }
    printf("PASS screenshot: %ux%u -> %s\n", (unsigned)DISP_W, (unsigned)DISP_H, path);
    return 0;
}

int main(int argc, char **argv)
{
    const char *shot_path = NULL;
    const char *keys = NULL;   /* comma list: up,down,left,right,ok,back - injected before a shot */
    int frames = 60;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--screenshot") && i + 1 < argc) shot_path = argv[++i];
        else if (!strcmp(argv[i], "--frames") && i + 1 < argc) frames = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--keys") && i + 1 < argc) keys = argv[++i];
    }

    lv_init();
    lv_tick_set_cb((lv_tick_get_cb_t)SDL_GetTicks);

    board_t *board = board_init();
    if (!board) { fprintf(stderr, "FAIL: board_init\n"); return 1; }

    int rc = 0;
    if (shot_path) {
        /* Headless: offscreen display, no SDL window. */
        lv_display_t *disp = lv_display_create(DISP_W, DISP_H);
        lv_display_set_buffers(disp, s_offscreen_buf, NULL, sizeof(s_offscreen_buf),
                               LV_DISPLAY_RENDER_MODE_PARTIAL);
        lv_display_set_flush_cb(disp, flush_noop);
        app_start(board);
        for (int i = 0; i < frames; i++) { app_tick(); lv_timer_handler(); }
        if (keys) inject_keys(board, keys);
        for (int i = 0; i < 10; i++) { app_tick(); lv_timer_handler(); }
        lv_refr_now(disp);
        rc = take_screenshot(shot_path);
    } else {
        lv_display_t *disp = lv_sdl_window_create(DISP_W, DISP_H);
        if (!disp) { fprintf(stderr, "FAIL: lv_sdl_window_create\n"); return 1; }
        lv_sdl_mouse_create();
        lv_sdl_keyboard_create();
        app_start(board);
        bool running = true;
        while (running) {
            SDL_Event e;
            while (SDL_PollEvent(&e)) {
                if (e.type == SDL_QUIT) running = false;
            }
            board_sim_push_key(board, key_from_sdl());
            app_tick();
            lv_timer_handler();
            SDL_Delay(5);
        }
    }

    board_deinit(board);
    return rc;
}
