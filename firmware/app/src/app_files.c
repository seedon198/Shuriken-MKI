#include "app/app_files.h"
#include "app/ui_theme.h"

#include <stdio.h>
#include <string.h>

#define ROOT "/shuriken"
#define MAX_ENTRIES 6

static board_t      *s_board;
static lv_obj_t     *s_list;
static lv_obj_t     *s_path_lbl;
static char          s_path[80];
static board_file_t  s_entries[MAX_ENTRIES];
static int           s_count;
static int           s_sel;

static void style_row(int i, bool sel)
{
    lv_obj_t *row = lv_obj_get_child(s_list, i);
    if (!row) return;
    lv_obj_set_style_bg_opa(row, sel ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
    lv_obj_set_style_bg_color(row, lv_color_mix(UI_GOLD, UI_BLACK, 40), 0);
}

static void rebuild(void)
{
    lv_obj_clean(s_list);
    lv_label_set_text(s_path_lbl, s_path);
    s_count = board_fs_list(s_board, s_path, s_entries, MAX_ENTRIES);
    if (s_count < 0) s_count = 0;
    s_sel = 0;

    for (int i = 0; i < s_count; i++) {
        lv_obj_t *row = lv_obj_create(s_list);
        lv_obj_remove_style_all(row);
        lv_obj_set_size(row, lv_pct(100), 20);
        lv_obj_set_style_radius(row, 4, 0);
        lv_obj_set_style_pad_hor(row, 6, 0);
        lv_obj_clear_flag(row, LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_t *name = lv_label_create(row);
        char buf[40];
        snprintf(buf, sizeof(buf), "%s%s", s_entries[i].name, s_entries[i].is_dir ? "/" : "");
        lv_label_set_text(name, buf);
        lv_obj_set_style_text_font(name, ui_font_mono(), 0);
        lv_obj_set_style_text_color(name, s_entries[i].is_dir ? UI_GOLD : UI_TEXT, 0);
        lv_obj_align(name, LV_ALIGN_LEFT_MID, 0, 0);

        if (!s_entries[i].is_dir) {
            lv_obj_t *sz = lv_label_create(row);
            char s[16];
            snprintf(s, sizeof(s), "%uB", s_entries[i].size);
            lv_label_set_text(sz, s);
            lv_obj_set_style_text_font(sz, ui_font_mono_sm(), 0);
            lv_obj_set_style_text_color(sz, UI_DIM, 0);
            lv_obj_align(sz, LV_ALIGN_RIGHT_MID, 0, 0);
        }
    }
    if (s_count > 0) style_row(0, true);
}

void app_files_open(lv_obj_t *body, board_t *board)
{
    s_board = board;
    strncpy(s_path, ROOT, sizeof(s_path) - 1);
    s_path[sizeof(s_path) - 1] = 0;

    s_path_lbl = lv_label_create(body);
    lv_obj_set_style_text_font(s_path_lbl, ui_font_mono_sm(), 0);
    lv_obj_set_style_text_color(s_path_lbl, UI_CYAN, 0);
    lv_obj_align(s_path_lbl, LV_ALIGN_TOP_LEFT, 0, 38);

    s_list = lv_obj_create(body);
    lv_obj_remove_style_all(s_list);
    lv_obj_set_size(s_list, UI_W - 20, UI_H - UI_STATUSBAR_H - UI_FOOTER_H - 66);
    lv_obj_align(s_list, LV_ALIGN_TOP_MID, 0, 54);
    lv_obj_set_flex_flow(s_list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(s_list, 2, 0);
    lv_obj_set_scroll_dir(s_list, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(s_list, LV_SCROLLBAR_MODE_OFF);

    rebuild();
}

static void select_row(int i)
{
    if (s_count == 0) return;
    if (i < 0) i = 0;
    if (i >= s_count) i = s_count - 1;
    style_row(s_sel, false);
    s_sel = i;
    style_row(s_sel, true);
    lv_obj_scroll_to_view(lv_obj_get_child(s_list, s_sel), LV_ANIM_ON);
}

static void go_up(void)
{
    char *slash = strrchr(s_path, '/');
    if (slash && slash != s_path) *slash = 0;
    rebuild();
}

bool app_files_handle_key(board_key_t k)
{
    switch (k) {
        case BOARD_KEY_UP:   select_row(s_sel - 1); return true;
        case BOARD_KEY_DOWN: select_row(s_sel + 1); return true;
        case BOARD_KEY_OK:
            if (s_count > 0 && s_entries[s_sel].is_dir) {
                size_t len = strlen(s_path);
                snprintf(s_path + len, sizeof(s_path) - len, "/%s", s_entries[s_sel].name);
                rebuild();
            }
            return true;
        case BOARD_KEY_BACK:
            if (strcmp(s_path, ROOT) != 0) { go_up(); return true; }
            return false; /* at root -> let ui go home */
        default:
            return true;
    }
}

const char *app_files_footer(void) { return "[OK] open  [BACK] up/home"; }
