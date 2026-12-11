#include "app/app_nrf24.h"
#include "app/ui_theme.h"
#include <stdio.h>

#define NBINS 28
#define BAR_W 5
#define BAR_GAP 2
#define CHART_H 116

static board_t  *s_board;
static lv_obj_t *s_bars[NBINS];
static lv_obj_t *s_peak_lbl;

static void resample(void)
{
    uint8_t occ[NBINS];
    board_nrf_scan(s_board, occ, NBINS);
    int peak = 0;
    for (int i = 1; i < NBINS; i++) if (occ[i] > occ[peak]) peak = i;
    for (int i = 0; i < NBINS; i++) {
        int h = occ[i] * CHART_H / 100;
        if (h < 1) h = 1;
        lv_obj_set_height(s_bars[i], h);
        lv_obj_set_style_bg_color(s_bars[i], i == peak ? UI_GOLD : UI_CYAN, 0);
    }
    int mhz = 2400 + peak * 125 / (NBINS - 1);
    char buf[28];
    snprintf(buf, sizeof(buf), "%d MHz  %u%%", mhz, occ[peak]);
    lv_label_set_text(s_peak_lbl, buf);
}

void app_nrf24_open(lv_obj_t *body, board_t *board)
{
    s_board = board;
    lv_obj_t *chart = lv_obj_create(body);
    lv_obj_remove_style_all(chart);
    lv_obj_set_size(chart, NBINS * (BAR_W + BAR_GAP), CHART_H);
    lv_obj_align(chart, LV_ALIGN_TOP_MID, 0, 44);
    lv_obj_clear_flag(chart, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_border_side(chart, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_set_style_border_color(chart, UI_HAIRLINE, 0);
    lv_obj_set_style_border_width(chart, 1, 0);
    for (int i = 0; i < NBINS; i++) {
        lv_obj_t *bar = lv_obj_create(chart);
        s_bars[i] = bar;
        lv_obj_remove_style_all(bar);
        lv_obj_set_width(bar, BAR_W);
        lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, 0);
        lv_obj_align(bar, LV_ALIGN_BOTTOM_LEFT, i * (BAR_W + BAR_GAP), 0);
    }
    s_peak_lbl = lv_label_create(body);
    lv_obj_set_style_text_font(s_peak_lbl, ui_font_mono(), 0);
    lv_obj_set_style_text_color(s_peak_lbl, UI_CYAN, 0);
    lv_obj_align(s_peak_lbl, LV_ALIGN_BOTTOM_MID, 0, -2);
    resample();
}

bool app_nrf24_handle_key(board_key_t k) { return k != BOARD_KEY_BACK; }
void app_nrf24_tick(void) { resample(); }
const char *app_nrf24_footer(void) { return "2.400-2.525 GHz  [BACK] home"; }
