#include "app/ui_theme.h"

const lv_font_t *ui_font_title(void)   { return &lv_font_montserrat_20; }
const lv_font_t *ui_font_big(void)     { return &lv_font_montserrat_28; }
const lv_font_t *ui_font_mono(void)    { return &lv_font_unscii_16; }
const lv_font_t *ui_font_mono_sm(void) { return &lv_font_unscii_8; }

void ui_theme_apply_screen(lv_obj_t *scr)
{
    lv_obj_set_style_bg_color(scr, UI_BLACK, 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
    lv_obj_set_style_text_color(scr, UI_TEXT, 0);
    lv_obj_set_style_text_font(scr, ui_font_mono(), 0);
    lv_obj_set_style_pad_all(scr, 0, 0);
    lv_obj_set_style_border_width(scr, 0, 0);
    lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
}
