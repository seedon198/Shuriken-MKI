#include "app/app_settings.h"
#include "app/settings.h"
#include "app/ui_theme.h"

#include <stdio.h>

enum { ROW_TX, ROW_BL, ROW_LED, ROW_REGION, ROW_COUNT };

static const char *ROW_LABEL[ROW_COUNT] = {
    "TX unlock", "Backlight", "LEDs", "Region",
};

static lv_obj_t *s_rows[ROW_COUNT];
static lv_obj_t *s_vals[ROW_COUNT];
static int       s_sel;

static void render_value(int row)
{
    settings_t *st = settings();
    char buf[16];
    lv_color_t col = UI_TEXT;
    switch (row) {
        case ROW_TX:
            lv_label_set_text(s_vals[row], st->tx_unlocked ? "ON" : "OFF");
            col = st->tx_unlocked ? UI_ARMED : UI_DIM;
            break;
        case ROW_BL:
            snprintf(buf, sizeof(buf), "%u%%", st->backlight_pct);
            lv_label_set_text(s_vals[row], buf);
            break;
        case ROW_LED:
            snprintf(buf, sizeof(buf), "%u%%", st->led_pct);
            lv_label_set_text(s_vals[row], buf);
            break;
        case ROW_REGION:
            lv_label_set_text(s_vals[row], settings_region_name(st->region));
            break;
    }
    lv_obj_set_style_text_color(s_vals[row], col, 0);
}

static void style_row(int row, bool sel)
{
    lv_obj_set_style_bg_opa(s_rows[row], sel ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
    lv_obj_set_style_bg_color(s_rows[row], lv_color_mix(UI_GOLD, UI_BLACK, 40), 0);
    lv_obj_t *lbl = lv_obj_get_child(s_rows[row], 0);
    lv_obj_set_style_text_color(lbl, sel ? UI_GOLD : UI_TEXT, 0);
}

static void select_row(int i)
{
    if (i < 0) i = 0;
    if (i >= ROW_COUNT) i = ROW_COUNT - 1;
    style_row(s_sel, false);
    s_sel = i;
    style_row(s_sel, true);
}

void app_settings_open(lv_obj_t *body)
{
    s_sel = 0;
    lv_obj_t *list = lv_obj_create(body);
    lv_obj_remove_style_all(list);
    lv_obj_set_size(list, UI_W - 20, UI_H - UI_STATUSBAR_H - UI_FOOTER_H - 56);
    lv_obj_align(list, LV_ALIGN_TOP_MID, 0, 44);
    lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(list, 2, 0);
    lv_obj_clear_flag(list, LV_OBJ_FLAG_SCROLLABLE);

    for (int i = 0; i < ROW_COUNT; i++) {
        lv_obj_t *row = lv_obj_create(list);
        s_rows[i] = row;
        lv_obj_remove_style_all(row);
        lv_obj_set_size(row, lv_pct(100), 30);
        lv_obj_set_style_radius(row, 4, 0);
        lv_obj_set_style_pad_hor(row, 6, 0);
        lv_obj_clear_flag(row, LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_t *lbl = lv_label_create(row);
        lv_label_set_text(lbl, ROW_LABEL[i]);
        lv_obj_set_style_text_font(lbl, ui_font_mono(), 0);
        lv_obj_align(lbl, LV_ALIGN_LEFT_MID, 0, 0);

        lv_obj_t *val = lv_label_create(row);
        s_vals[i] = val;
        lv_obj_set_style_text_font(val, ui_font_mono(), 0);
        lv_obj_align(val, LV_ALIGN_RIGHT_MID, 0, 0);
        render_value(i);
    }
    style_row(0, true);
}

static void adjust(int dir) /* dir = -1 (left) / +1 (right); OK treated as toggle/+1 */
{
    settings_t *st = settings();
    switch (s_sel) {
        case ROW_TX:
            st->tx_unlocked = !st->tx_unlocked;
            break;
        case ROW_BL: {
            int v = (int)st->backlight_pct + dir * 10;
            if (v < 10) v = 10; if (v > 60) v = 60;
            st->backlight_pct = (uint8_t)v;
            break; }
        case ROW_LED: {
            int v = (int)st->led_pct + dir * 10;
            if (v < 0) v = 0; if (v > 30) v = 30;
            st->led_pct = (uint8_t)v;
            break; }
        case ROW_REGION: {
            int v = ((int)st->region + dir + REGION_COUNT) % REGION_COUNT;
            st->region = (region_t)v;
            break; }
    }
    render_value(s_sel);
}

bool app_settings_handle_key(board_key_t k)
{
    switch (k) {
        case BOARD_KEY_UP:    select_row(s_sel - 1); return true;
        case BOARD_KEY_DOWN:  select_row(s_sel + 1); return true;
        case BOARD_KEY_LEFT:  adjust(-1); return true;
        case BOARD_KEY_RIGHT: adjust(+1); return true;
        case BOARD_KEY_OK:    adjust(+1); return true; /* toggle / step */
        case BOARD_KEY_BACK:  return false;            /* let ui return home */
        default:              return true;
    }
}

const char *app_settings_footer(void)
{
    return "[^v] row  [<>] change  [BACK] home";
}
