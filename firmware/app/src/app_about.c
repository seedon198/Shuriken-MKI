#include "app/app_about.h"
#include "app/version.h"
#include "app/ui_theme.h"

#include <stdio.h>

static void info_row(lv_obj_t *parent, const char *key, const char *val)
{
    lv_obj_t *row = lv_obj_create(parent);
    lv_obj_remove_style_all(row);
    lv_obj_set_size(row, lv_pct(100), 16);
    lv_obj_clear_flag(row, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *k = lv_label_create(row);
    lv_label_set_text(k, key);
    lv_obj_set_style_text_font(k, ui_font_mono_sm(), 0);
    lv_obj_set_style_text_color(k, UI_DIM, 0);
    lv_obj_align(k, LV_ALIGN_LEFT_MID, 0, 0);

    lv_obj_t *v = lv_label_create(row);
    lv_label_set_text(v, val);
    lv_obj_set_style_text_font(v, ui_font_mono_sm(), 0);
    lv_obj_set_style_text_color(v, UI_TEXT, 0);
    lv_obj_align(v, LV_ALIGN_RIGHT_MID, 0, 0);
}

void app_about_open(lv_obj_t *body, board_t *board)
{
    lv_obj_t *list = lv_obj_create(body);
    lv_obj_remove_style_all(list);
    lv_obj_set_size(list, UI_W - 20, UI_H - UI_STATUSBAR_H - UI_FOOTER_H - 46);
    lv_obj_align(list, LV_ALIGN_TOP_MID, 0, 40);
    lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(list, 1, 0);
    lv_obj_clear_flag(list, LV_OBJ_FLAG_SCROLLABLE);

    char buf[32];
    board_power_t p = board_power(board);

    info_row(list, "Hardware", SHURIKEN_HW_REV);
    info_row(list, "Target", SHURIKEN_TARGET);
    info_row(list, "Firmware", SHURIKEN_FW_VERSION);
    info_row(list, "Flash", "8 MB, no PSRAM");
    info_row(list, "Build", board_name(board));
    snprintf(buf, sizeof(buf), "%u%% %s", p.battery_pct, p.charging ? "(charging)" : "");
    info_row(list, "Battery", buf);

    lv_obj_t *who = lv_label_create(list);
    lv_label_set_text(who, "Seedon D'Souza");
    lv_obj_set_style_text_font(who, ui_font_mono(), 0);
    lv_obj_set_style_text_color(who, UI_GOLD, 0);
    lv_obj_set_style_pad_top(who, 6, 0);

    lv_obj_t *link = lv_label_create(list);
    lv_label_set_text(link, "hwdojo.com");
    lv_obj_set_style_text_font(link, ui_font_mono_sm(), 0);
    lv_obj_set_style_text_color(link, UI_DIM, 0);
}
