/*
 * SHURIKEN Mk.I - launcher icons (ticket #10).
 *
 * Thin line-art glyphs drawn with LVGL vector primitives, coloured by the app's accent, in the
 * same schematic/terminal spirit as the rest of the UI. Vector, so they stay crisp at any size.
 */
#ifndef SHURIKEN_UI_ICONS_H
#define SHURIKEN_UI_ICONS_H

#include "lvgl.h"

typedef enum {
    ICON_SUBGHZ,
    ICON_LORA,
    ICON_NFC,
    ICON_WIFI24,
    ICON_IR,
    ICON_SD,
    ICON_GPIO,
    ICON_DEAUTH,
    ICON_SETTINGS,
    ICON_ABOUT,
} ui_icon_t;

/* Create a ~28x28 icon object (parented, unaligned — caller aligns it). */
lv_obj_t *ui_icon_create(lv_obj_t *parent, ui_icon_t icon, lv_color_t color);

#endif /* SHURIKEN_UI_ICONS_H */
