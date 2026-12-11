#include "app/app_gpio.h"
#include "app/ui_theme.h"

#include <stdio.h>
#include <string.h>

enum { N_PINS = 4, ROW_5V = 4, ROW_I2C = 5, ROW_COUNT = 6 };

static board_t  *s_board;
static lv_obj_t *s_rows[ROW_COUNT];
static lv_obj_t *s_vals[ROW_COUNT];
static int       s_sel;
static char      s_i2c[24] = "press OK";

static void render(int i)
{
    char buf[24];
    lv_color_t col = UI_TEXT;
    if (i < N_PINS) {
        if (board_gpio_mode(s_board, i) == BOARD_PIN_IN) {
            snprintf(buf, sizeof(buf), "IN  %s", board_gpio_level(s_board, i) ? "HI" : "LO");
            col = UI_DIM;
        } else {
            bool hi = board_gpio_level(s_board, i);
            snprintf(buf, sizeof(buf), "OUT %s", hi ? "HI" : "LO");
            col = hi ? UI_OK : UI_TEXT;
        }
    } else if (i == ROW_5V) {
        bool on = board_5v_enabled(s_board);
        snprintf(buf, sizeof(buf), "%s", on ? "ON" : "OFF");
        col = on ? UI_OK : UI_DIM;
    } else { /* I2C */
        snprintf(buf, sizeof(buf), "%s", s_i2c);
        col = UI_CYAN;
    }
    lv_label_set_text(s_vals[i], buf);
    lv_obj_set_style_text_color(s_vals[i], col, 0);
}

static void style_row(int i, bool sel)
{
    lv_obj_set_style_bg_opa(s_rows[i], sel ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
    lv_obj_set_style_bg_color(s_rows[i], lv_color_mix(UI_GOLD, UI_BLACK, 40), 0);
    lv_obj_t *lbl = lv_obj_get_child(s_rows[i], 0);
    lv_obj_set_style_text_color(lbl, sel ? UI_GOLD : UI_TEXT, 0);
}

static const char *ROW_LABEL[ROW_COUNT] = { "H1", "H2", "H3", "H4", "5V pad", "I2C scan" };

void app_gpio_open(lv_obj_t *body, board_t *board)
{
    s_board = board;
    s_sel = 0;
    lv_obj_t *list = lv_obj_create(body);
    lv_obj_remove_style_all(list);
    lv_obj_set_size(list, UI_W - 20, UI_H - UI_STATUSBAR_H - UI_FOOTER_H - 50);
    lv_obj_align(list, LV_ALIGN_TOP_MID, 0, 42);
    lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(list, 2, 0);
    lv_obj_clear_flag(list, LV_OBJ_FLAG_SCROLLABLE);

    for (int i = 0; i < ROW_COUNT; i++) {
        lv_obj_t *row = lv_obj_create(list);
        s_rows[i] = row;
        lv_obj_remove_style_all(row);
        lv_obj_set_size(row, lv_pct(100), 22);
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
        render(i);
    }
    style_row(0, true);
}

static void act(int i)
{
    if (i < N_PINS) {
        /* cycle: IN -> OUT LOW -> OUT HIGH -> IN */
        if (board_gpio_mode(s_board, i) == BOARD_PIN_IN) {
            board_gpio_set_mode(s_board, i, BOARD_PIN_OUT);
            board_gpio_set_level(s_board, i, false);
        } else if (!board_gpio_level(s_board, i)) {
            board_gpio_set_level(s_board, i, true);
        } else {
            board_gpio_set_mode(s_board, i, BOARD_PIN_IN);
        }
    } else if (i == ROW_5V) {
        board_5v_set(s_board, !board_5v_enabled(s_board));
    } else { /* I2C scan */
        uint8_t a[8];
        int n = board_i2c_scan(s_board, a, 8);
        int off = 0;
        for (int j = 0; j < n && off < (int)sizeof(s_i2c) - 5; j++)
            off += snprintf(s_i2c + off, sizeof(s_i2c) - off, "%s0x%02X", j ? " " : "", a[j]);
        if (n == 0) snprintf(s_i2c, sizeof(s_i2c), "none");
    }
    render(i);
}

static void select_row(int i)
{
    if (i < 0) i = 0;
    if (i >= ROW_COUNT) i = ROW_COUNT - 1;
    style_row(s_sel, false);
    s_sel = i;
    style_row(s_sel, true);
}

bool app_gpio_handle_key(board_key_t k)
{
    switch (k) {
        case BOARD_KEY_UP:   select_row(s_sel - 1); return true;
        case BOARD_KEY_DOWN: select_row(s_sel + 1); return true;
        case BOARD_KEY_OK:   act(s_sel); return true;
        case BOARD_KEY_BACK: return false;
        default:             return true;
    }
}

const char *app_gpio_footer(void) { return "[^v] row  [OK] change  [BACK] home"; }
