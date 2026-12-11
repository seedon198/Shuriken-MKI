/*
 * Minimal lv_conf.h for the SHURIKEN desktop emulator (LVGL 9).
 * Only non-default overrides are set here; lv_conf_internal.h fills in the rest.
 */
#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

/* Match the ST7789 panel's native colour depth (RGB565). */
#define LV_COLOR_DEPTH 16

/* Desktop: use the C standard-library allocator so large buffers (e.g. a 240x240 ARGB
 * snapshot, ~230 KB) aren't capped by LVGL's fixed heap. */
#define LV_USE_STDLIB_MALLOC  LV_STDLIB_CLIB
#define LV_USE_STDLIB_STRING  LV_STDLIB_CLIB
#define LV_USE_STDLIB_SPRINTF LV_STDLIB_CLIB

/* No CPU-specific blend assembly: the ARM Helium (Cortex-M) path must not build on x86/ARM64. */
#define LV_USE_DRAW_SW_ASM LV_DRAW_SW_ASM_NONE

/* Desktop backend: SDL window + mouse + keyboard. */
#define LV_USE_SDL 1
#define LV_SDL_INCLUDE_PATH <SDL2/SDL.h>

/* Needed to grab a PNG/BMP of the active screen from the CLI. */
#define LV_USE_SNAPSHOT 1

/* Tick is provided by the app via a custom callback (SDL time). */
#define LV_USE_LOG 1
#define LV_LOG_LEVEL LV_LOG_LEVEL_WARN

/* Fonts: Montserrat for titles, UNSCII (pixel mono) for the terminal-style data/labels. */
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_28 1
#define LV_FONT_UNSCII_8  1
#define LV_FONT_UNSCII_16 1

#endif /* LV_CONF_H */
