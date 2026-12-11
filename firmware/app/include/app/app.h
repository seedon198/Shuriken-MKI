/*
 * SHURIKEN Mk.I - portable app entry point.
 *
 * Built once, runs on both targets: the caller (SDL sim or the ESP32 display task) sets up
 * LVGL + a display, then hands us the board. We build the UI and read state only through board.h.
 * The real navigation model and screens are designed in ticket #10; this is a placeholder home
 * screen that proves the pipeline (app logic above the HAL, rendered by LVGL).
 */
#ifndef SHURIKEN_APP_H
#define SHURIKEN_APP_H

#include "board.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Build the UI on the active LVGL display. Call once after lv_init() and display setup. */
void app_start(board_t *board);

/* Advance app state (polls input, updates widgets). Call every LVGL tick. */
void app_tick(void);

#ifdef __cplusplus
}
#endif
#endif /* SHURIKEN_APP_H */
