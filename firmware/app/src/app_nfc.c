#include "app/app_nfc.h"
#include "app/ui_theme.h"
#include <stdio.h>

static board_t  *s_board;
static lv_obj_t *s_rows[6];  /* value labels: type,uid,atqa,sak,amp,phase */

static lv_obj_t *info_row(lv_obj_t *parent, const char *key, const lv_font_t *vfont)
{
    lv_obj_t *row = lv_obj_create(parent);
    lv_obj_remove_style_all(row);
    lv_obj_set_size(row, lv_pct(100), 18);
    lv_obj_clear_flag(row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *k = lv_label_create(row);
    lv_label_set_text(k, key);
    lv_obj_set_style_text_font(k, ui_font_mono_sm(), 0);
    lv_obj_set_style_text_color(k, UI_DIM, 0);
    lv_obj_align(k, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_t *v = lv_label_create(row);
    lv_obj_set_style_text_font(v, vfont, 0);
    lv_obj_set_style_text_color(v, UI_TEXT, 0);
    lv_obj_align(v, LV_ALIGN_RIGHT_MID, 0, 0);
    return v;
}

static void refresh(void)
{
    board_nfc_tag_t t;
    board_nfc_poll(s_board, &t);
    char b[32];
    lv_label_set_text(s_rows[0], t.present ? t.type : "--");
    lv_obj_set_style_text_color(s_rows[0], t.present ? UI_OK : UI_DIM, 0);
    lv_label_set_text(s_rows[1], t.uid);
    snprintf(b, sizeof(b), "0x%04X", t.atqa); lv_label_set_text(s_rows[2], b);
    snprintf(b, sizeof(b), "0x%02X", t.sak);  lv_label_set_text(s_rows[3], b);
    snprintf(b, sizeof(b), "%u", t.amp);      lv_label_set_text(s_rows[4], b);
    snprintf(b, sizeof(b), "%u deg", t.phase);lv_label_set_text(s_rows[5], b);
}

void app_nfc_open(lv_obj_t *body, board_t *board)
{
    s_board = board;
    lv_obj_t *list = lv_obj_create(body);
    lv_obj_remove_style_all(list);
    lv_obj_set_size(list, UI_W - 20, UI_H - UI_STATUSBAR_H - UI_FOOTER_H - 50);
    lv_obj_align(list, LV_ALIGN_TOP_MID, 0, 42);
    lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(list, 2, 0);
    lv_obj_clear_flag(list, LV_OBJ_FLAG_SCROLLABLE);

    s_rows[0] = info_row(list, "Type", ui_font_mono());
    s_rows[1] = info_row(list, "UID", ui_font_mono_sm());
    s_rows[2] = info_row(list, "ATQA", ui_font_mono());
    s_rows[3] = info_row(list, "SAK", ui_font_mono());

    lv_obj_t *diag = lv_label_create(list);
    lv_label_set_text(diag, "field-on diagnostics");
    lv_obj_set_style_text_font(diag, ui_font_mono_sm(), 0);
    lv_obj_set_style_text_color(diag, UI_CYAN, 0);
    lv_obj_set_style_pad_top(diag, 6, 0);

    s_rows[4] = info_row(list, "Amplitude", ui_font_mono());
    s_rows[5] = info_row(list, "Phase", ui_font_mono());
    refresh();
}

bool app_nfc_handle_key(board_key_t k) { return k != BOARD_KEY_BACK; }
void app_nfc_tick(void) { refresh(); }
const char *app_nfc_footer(void) { return "polling...  [BACK] home"; }
