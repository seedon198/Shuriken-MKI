/*
 * SHURIKEN Mk.I - shared UI system (ticket #10).
 *
 * Navigation model: a persistent status bar (top) + footer key-legend (bottom) frame every
 * screen. Home is a grid "launcher" of app tiles (not a Flipper-style single-column list);
 * the D-pad moves the selection, OK enters an app, BACK returns home. Every app is built from
 * this scaffold so they look like one product.
 */
#ifndef SHURIKEN_UI_H
#define SHURIKEN_UI_H

#include "board.h"
#include "app/ui_theme.h"
#include "app/ui_icons.h"

/* An entry in the launcher. `accent` colours the icon by family (radio = cyan, etc.). */
typedef struct {
    const char *name;
    ui_icon_t   icon;
    uint32_t    accent;   /* 0xRRGGBB; use lv_color_hex() at draw time */
} ui_app_t;

void ui_init(board_t *board);     /* build the home launcher on the active screen */
void ui_handle_key(board_key_t k);/* feed a single key-press edge (from input.c) */
void ui_refresh_status(void);     /* update the status bar (battery etc.); call periodically */
void ui_tick(void);               /* drive the active app's periodic update (live views) */

#endif /* SHURIKEN_UI_H */
