#include "app/app_subghz.h"
#include "app/ui_theme.h"

#include <stdio.h>

#define NBINS   28
#define BAR_W   5
#define BAR_GAP 2
#define CHART_H 116
#define RSSI_MIN (-100)
#define RSSI_MAX (-20)

static board_t      *s_board;
static subghz_band_t s_band;
static lv_obj_t     *s_bars[NBINS];
static lv_obj_t     *s_band_lbl;
static lv_obj_t     *s_peak_lbl;

static void resample(void)
{
    int8_t rssi[NBINS];
    uint32_t base = board_subghz_sweep(s_board, s_band, rssi, NBINS);
    uint32_t bink = board_subghz_bin_khz(s_band, NBINS);

    int peak = 0;
    for (int i = 1; i < NBINS; i++) if (rssi[i] > rssi[peak]) peak = i;

    for (int i = 0; i < NBINS; i++) {
        int v = rssi[i];
        if (v < RSSI_MIN) v = RSSI_MIN;
        if (v > RSSI_MAX) v = RSSI_MAX;
        int h = (v - RSSI_MIN) * CHART_H / (RSSI_MAX - RSSI_MIN);
        if (h < 1) h = 1;
        lv_obj_set_height(s_bars[i], h);
        lv_obj_set_style_bg_color(s_bars[i], i == peak ? UI_GOLD : UI_CYAN, 0);
    }

    double mhz = (base + (uint32_t)peak * bink) / 1000.0;
    char buf[32];
    snprintf(buf, sizeof(buf), "%.2fMHz %ddBm", mhz, rssi[peak]);
    lv_label_set_text(s_peak_lbl, buf);
}

void app_subghz_open(lv_obj_t *body, board_t *board)
{
    s_board = board;
    s_band = SUBGHZ_BAND_433;

    s_band_lbl = lv_label_create(body);
    lv_obj_set_style_text_font(s_band_lbl, ui_font_mono(), 0);
    lv_obj_set_style_text_color(s_band_lbl, UI_GOLD, 0);
    lv_obj_align(s_band_lbl, LV_ALIGN_TOP_RIGHT, 0, 2);
    lv_label_set_text(s_band_lbl, "433");

    lv_obj_t *chart = lv_obj_create(body);
    lv_obj_remove_style_all(chart);
    lv_obj_set_size(chart, NBINS * (BAR_W + BAR_GAP), CHART_H);
    lv_obj_align(chart, LV_ALIGN_TOP_MID, 0, 42);
    lv_obj_clear_flag(chart, LV_OBJ_FLAG_SCROLLABLE);
    /* baseline rule */
    lv_obj_set_style_border_side(chart, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_set_style_border_color(chart, UI_HAIRLINE, 0);
    lv_obj_set_style_border_width(chart, 1, 0);

    for (int i = 0; i < NBINS; i++) {
        lv_obj_t *bar = lv_obj_create(chart);
        s_bars[i] = bar;
        lv_obj_remove_style_all(bar);
        lv_obj_set_width(bar, BAR_W);
        lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, 0);
        lv_obj_set_style_radius(bar, 0, 0);
        lv_obj_align(bar, LV_ALIGN_BOTTOM_LEFT, i * (BAR_W + BAR_GAP), 0);
    }

    s_peak_lbl = lv_label_create(body);
    lv_obj_set_style_text_font(s_peak_lbl, ui_font_mono(), 0);
    lv_obj_set_style_text_color(s_peak_lbl, UI_CYAN, 0);
    lv_obj_align(s_peak_lbl, LV_ALIGN_BOTTOM_MID, 0, -2);

    resample();
}

static void set_band_label(void)
{
    lv_label_set_text(s_band_lbl, s_band == SUBGHZ_BAND_433 ? "433" : "868");
}

bool app_subghz_handle_key(board_key_t k)
{
    switch (k) {
        case BOARD_KEY_LEFT:
        case BOARD_KEY_RIGHT:
            s_band = (s_band == SUBGHZ_BAND_433) ? SUBGHZ_BAND_868 : SUBGHZ_BAND_433;
            set_band_label();
            resample();
            return true;
        case BOARD_KEY_BACK:
            return false;
        default:
            return true;
    }
}

void app_subghz_tick(void) { resample(); }

const char *app_subghz_footer(void) { return "[<>] band  [BACK] home"; }
