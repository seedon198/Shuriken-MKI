/*
 * SHURIKEN Mk.I - app entry + input edge detection.
 *
 * Builds the shared UI (ticket #10) and drives it. Input: board_poll_key() reports the key
 * currently held; we turn that into single press edges (NONE -> key) and feed the UI. Real
 * debounce/long-press on hardware lives in the ESP32 board layer; this is the portable edge model.
 */
#include "app/app.h"
#include "app/ui.h"

#include "lvgl.h"

static board_t     *s_board;
static board_key_t  s_last_key;
static uint32_t     s_last_status_ms;
static uint32_t     s_last_tick_ms;

void app_start(board_t *board)
{
    s_board = board;
    s_last_key = BOARD_KEY_NONE;
    s_last_status_ms = board_millis(board);
    ui_init(board);
}

void app_tick(void)
{
    if (!s_board) return;

    board_key_t k = board_poll_key(s_board);
    if (k != s_last_key) {
        if (k != BOARD_KEY_NONE) ui_handle_key(k); /* rising edge = one press */
        s_last_key = k;
    }

    uint32_t now = board_millis(s_board);
    if (now - s_last_status_ms >= 1000) {
        s_last_status_ms = now;
        ui_refresh_status();
    }
    if (now - s_last_tick_ms >= 120) {
        s_last_tick_ms = now;
        ui_tick();
    }
}
