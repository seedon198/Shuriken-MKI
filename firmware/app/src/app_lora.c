#include "app/app_lora.h"
#include "app/ui_theme.h"
#include <stdio.h>

static board_t  *s_board;
static lv_obj_t *s_rssi, *s_snr, *s_rx, *s_tx;

static lv_obj_t *row(lv_obj_t *parent, const char *key)
{
    lv_obj_t *r = lv_obj_create(parent);
    lv_obj_remove_style_all(r);
    lv_obj_set_size(r, lv_pct(100), 22);
    lv_obj_clear_flag(r, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *k = lv_label_create(r);
    lv_label_set_text(k, key);
    lv_obj_set_style_text_font(k, ui_font_mono(), 0);
    lv_obj_set_style_text_color(k, UI_DIM, 0);
    lv_obj_align(k, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_t *v = lv_label_create(r);
    lv_obj_set_style_text_font(v, ui_font_mono(), 0);
    lv_obj_set_style_text_color(v, UI_TEXT, 0);
    lv_obj_align(v, LV_ALIGN_RIGHT_MID, 0, 0);
    return v;
}

static void refresh(void)
{
    board_lora_t s; board_lora_status(s_board, &s);
    char b[20];
    snprintf(b, sizeof(b), "%ddBm", s.last_rssi); lv_label_set_text(s_rssi, b);
    snprintf(b, sizeof(b), "%ddB",  s.last_snr);  lv_label_set_text(s_snr, b);
    snprintf(b, sizeof(b), "%u", s.rx_count);     lv_label_set_text(s_rx, b);
    snprintf(b, sizeof(b), "%u", s.tx_count);     lv_label_set_text(s_tx, b);
}

void app_lora_open(lv_obj_t *body, board_t *board)
{
    s_board = board;
    lv_obj_t *band = lv_label_create(body);
    lv_label_set_text(band, "IN865  SF7 BW125");
    lv_obj_set_style_text_font(band, ui_font_mono_sm(), 0);
    lv_obj_set_style_text_color(band, UI_CYAN, 0);
    lv_obj_align(band, LV_ALIGN_TOP_LEFT, 0, 38);

    lv_obj_t *list = lv_obj_create(body);
    lv_obj_remove_style_all(list);
    lv_obj_set_size(list, UI_W - 20, 110);
    lv_obj_align(list, LV_ALIGN_TOP_MID, 0, 56);
    lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(list, 2, 0);
    lv_obj_clear_flag(list, LV_OBJ_FLAG_SCROLLABLE);
    s_rssi = row(list, "RSSI");
    s_snr  = row(list, "SNR");
    s_rx   = row(list, "RX pkts");
    s_tx   = row(list, "TX pkts");
    refresh();
}

bool app_lora_handle_key(board_key_t k)
{
    if (k == BOARD_KEY_OK) { board_lora_tx_test(s_board); refresh(); return true; }
    return k != BOARD_KEY_BACK;
}
void app_lora_tick(void) { refresh(); }
const char *app_lora_footer(void) { return "[OK] send test  [BACK] home"; }
