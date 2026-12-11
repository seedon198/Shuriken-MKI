/*
 * SHURIKEN Mk.I - UI theme (ticket #10).
 *
 * One shared visual language for every app, including ported ones (which get re-skinned to it).
 * Identity: gold-on-black, from the board's own silkscreen; a pixel-mono "terminal" face for
 * data; colour encodes STATE, not decoration (gold = brand/selection, red = armed/transmit,
 * green = ok/connected, cyan = radio/data activity).
 */
#ifndef SHURIKEN_UI_THEME_H
#define SHURIKEN_UI_THEME_H

#include "lvgl.h"

/* Palette */
#define UI_BLACK    lv_color_hex(0x000000)
#define UI_PANEL    lv_color_hex(0x141414)
#define UI_HAIRLINE lv_color_hex(0x2A2A2A)
#define UI_GOLD     lv_color_hex(0xE5BC4F)
#define UI_TEXT     lv_color_hex(0xF2F2F2)
#define UI_DIM      lv_color_hex(0x6E6E6E)
#define UI_ARMED    lv_color_hex(0xE5484D)  /* transmit / armed / danger */
#define UI_OK       lv_color_hex(0x3FB950)  /* connected / success */
#define UI_CYAN     lv_color_hex(0x39C0C8)  /* radio / data activity */

/* Screen metrics (240x240 panel) */
#define UI_W            240
#define UI_H            240
#define UI_STATUSBAR_H  20
#define UI_FOOTER_H     18

/* Fonts: titles vs the mono terminal face. */
const lv_font_t *ui_font_title(void);   /* Montserrat 20 */
const lv_font_t *ui_font_big(void);     /* Montserrat 28 */
const lv_font_t *ui_font_mono(void);    /* UNSCII 16 */
const lv_font_t *ui_font_mono_sm(void); /* UNSCII 8  */

/* Apply base screen styling (black bg, default text). Call on each new screen. */
void ui_theme_apply_screen(lv_obj_t *scr);

#endif /* SHURIKEN_UI_THEME_H */
