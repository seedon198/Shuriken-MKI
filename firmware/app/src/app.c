/*
 * SHURIKEN Mk.I - placeholder home screen.
 *
 * Deliberately minimal: a title, the board name, and a live battery readout pulled through
 * board.h. Its only job is to prove the emulator pipeline end to end. The real UI system
 * (navigation, status bar, widget kit, 240x240 layout) is ticket #10.
 */
#include "app/app.h"

#include <stdio.h>
#include "lvgl.h"

#define COLOR_GOLD  lv_color_hex(0xE5BC4F)
#define COLOR_SILK  lv_color_hex(0xFFFFFF)
#define COLOR_DIM   lv_color_hex(0x8C8C8C)
#define COLOR_BG    lv_color_hex(0x000000)

static board_t     *s_board;
static lv_obj_t    *s_batt_label;
static uint32_t     s_last_update;

static void build_home(void)
{
    lv_obj_t *scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, COLOR_BG, 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);

    lv_obj_t *title = lv_label_create(scr);
    lv_label_set_text(title, "SHURIKEN");
    lv_obj_set_style_text_color(title, COLOR_GOLD, 0);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_28, 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 26);

    lv_obj_t *sub = lv_label_create(scr);
    lv_label_set_text(sub, "Mk.I  //  emulator");
    lv_obj_set_style_text_color(sub, COLOR_DIM, 0);
    lv_obj_set_style_text_font(sub, &lv_font_montserrat_14, 0);
    lv_obj_align(sub, LV_ALIGN_TOP_MID, 0, 62);

    s_batt_label = lv_label_create(scr);
    lv_obj_set_style_text_color(s_batt_label, COLOR_SILK, 0);
    lv_obj_set_style_text_font(s_batt_label, &lv_font_montserrat_20, 0);
    lv_obj_align(s_batt_label, LV_ALIGN_CENTER, 0, 10);

    lv_obj_t *hint = lv_label_create(scr);
    lv_label_set_text(hint, "board/HAL seam -> fixtures");
    lv_obj_set_style_text_color(hint, COLOR_DIM, 0);
    lv_obj_set_style_text_font(hint, &lv_font_montserrat_14, 0);
    lv_obj_align(hint, LV_ALIGN_BOTTOM_MID, 0, -20);
}

static void refresh_power(void)
{
    board_power_t p = board_power(s_board);
    char buf[48];
    snprintf(buf, sizeof(buf), "%s  %u%%  %.2fV%s",
             board_name(s_board), p.battery_pct, p.battery_volts,
             p.charging ? "  CHG" : "");
    lv_label_set_text(s_batt_label, buf);
}

void app_start(board_t *board)
{
    s_board = board;
    build_home();
    refresh_power();
    s_last_update = board_millis(s_board);
}

void app_tick(void)
{
    if (!s_board) return;
    uint32_t now = board_millis(s_board);
    if (now - s_last_update >= 500) {
        s_last_update = now;
        refresh_power();
    }
}
