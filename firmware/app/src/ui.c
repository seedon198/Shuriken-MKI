#include "app/ui.h"
#include "app/app_settings.h"
#include "app/app_about.h"
#include "app/app_files.h"
#include "app/app_gpio.h"
#include "app/app_subghz.h"
#include "app/app_nrf24.h"
#include "app/app_nfc.h"
#include "app/app_lora.h"

#include <stdio.h>
#include "lvgl.h"

/* The v1.0 app set (ticket scope). Accent encodes family: cyan = radio, gold = tag/IR,
 * red = armed (Wi-Fi deauth), dim = system. */
static const ui_app_t APPS[] = {
    { "Sub-GHz",  ICON_SUBGHZ,   0x39C0C8 },
    { "LoRa",     ICON_LORA,     0x39C0C8 },
    { "NFC",      ICON_NFC,      0xE5BC4F },
    { "2.4 GHz",  ICON_WIFI24,   0x39C0C8 },
    { "Infrared", ICON_IR,       0xE5BC4F },
    { "Files",    ICON_SD,       0xF2F2F2 },
    { "GPIO",     ICON_GPIO,     0xF2F2F2 },
    { "Wi-Fi",    ICON_DEAUTH,   0xE5484D },
    { "Settings", ICON_SETTINGS, 0x6E6E6E },
    { "About",    ICON_ABOUT,    0x6E6E6E },
};
#define APP_COUNT ((int)(sizeof(APPS) / sizeof(APPS[0])))
#define GRID_COLS 3

typedef enum { VIEW_HOME, VIEW_APP } view_t;

static board_t *s_board;
static view_t   s_view;
static int      s_sel;               /* selected tile index on home */
static lv_obj_t *s_statusbar;
static lv_obj_t *s_status_batt;
static lv_obj_t *s_footer;
static lv_obj_t *s_grid;             /* scrollable tile container */
static lv_obj_t *s_tiles[APP_COUNT];
static lv_obj_t *s_app_screen;       /* current app scaffold, or NULL */
static bool    (*s_app_key)(board_key_t); /* active app's key handler, or NULL */
static void    (*s_app_tick)(void);       /* active app's periodic update, or NULL */

/* ---- shared chrome -------------------------------------------------------- */

static void make_statusbar(lv_obj_t *parent)
{
    s_statusbar = lv_obj_create(parent);
    lv_obj_set_size(s_statusbar, UI_W, UI_STATUSBAR_H);
    lv_obj_align(s_statusbar, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_style_bg_color(s_statusbar, UI_PANEL, 0);
    lv_obj_set_style_bg_opa(s_statusbar, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(s_statusbar, 0, 0);
    lv_obj_set_style_border_side(s_statusbar, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_set_style_border_color(s_statusbar, UI_HAIRLINE, 0);
    lv_obj_set_style_border_width(s_statusbar, 1, 0);
    lv_obj_set_style_radius(s_statusbar, 0, 0);
    lv_obj_set_style_pad_hor(s_statusbar, 6, 0);
    lv_obj_set_style_pad_ver(s_statusbar, 0, 0);
    lv_obj_clear_flag(s_statusbar, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *brand = lv_label_create(s_statusbar);
    lv_label_set_text(brand, "SHURIKEN");
    lv_obj_set_style_text_font(brand, ui_font_mono_sm(), 0);
    lv_obj_set_style_text_color(brand, UI_GOLD, 0);
    lv_obj_align(brand, LV_ALIGN_LEFT_MID, 0, 0);

    s_status_batt = lv_label_create(s_statusbar);
    lv_obj_set_style_text_font(s_status_batt, ui_font_mono_sm(), 0);
    lv_obj_set_style_text_color(s_status_batt, UI_TEXT, 0);
    lv_obj_align(s_status_batt, LV_ALIGN_RIGHT_MID, 0, 0);
}

static void set_footer(const char *text)
{
    lv_label_set_text(s_footer, text);
}

static void make_footer(lv_obj_t *parent)
{
    lv_obj_t *bar = lv_obj_create(parent);
    lv_obj_set_size(bar, UI_W, UI_FOOTER_H);
    lv_obj_align(bar, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_set_style_bg_color(bar, UI_PANEL, 0);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(bar, 1, 0);
    lv_obj_set_style_border_side(bar, LV_BORDER_SIDE_TOP, 0);
    lv_obj_set_style_border_color(bar, UI_HAIRLINE, 0);
    lv_obj_set_style_radius(bar, 0, 0);
    lv_obj_set_style_pad_hor(bar, 6, 0);
    lv_obj_set_style_pad_ver(bar, 0, 0);
    lv_obj_clear_flag(bar, LV_OBJ_FLAG_SCROLLABLE);

    s_footer = lv_label_create(bar);
    lv_obj_set_style_text_font(s_footer, ui_font_mono_sm(), 0);
    lv_obj_set_style_text_color(s_footer, UI_DIM, 0);
    lv_obj_align(s_footer, LV_ALIGN_LEFT_MID, 0, 0);
}

/* ---- home launcher -------------------------------------------------------- */

static void style_tile(int i, bool selected)
{
    lv_obj_t *t = s_tiles[i];
    lv_obj_set_style_border_color(t, selected ? UI_GOLD : UI_HAIRLINE, 0);
    lv_obj_set_style_border_width(t, selected ? 2 : 1, 0);
    lv_obj_set_style_bg_color(t, selected ? lv_color_mix(UI_GOLD, UI_PANEL, 40) : UI_PANEL, 0);
}

static void select_tile(int i)
{
    if (i < 0) i = 0;
    if (i >= APP_COUNT) i = APP_COUNT - 1;
    style_tile(s_sel, false);
    s_sel = i;
    style_tile(s_sel, true);
    lv_obj_scroll_to_view(s_tiles[s_sel], LV_ANIM_ON);
}

static void make_home(lv_obj_t *parent)
{
    s_grid = lv_obj_create(parent);
    lv_obj_set_size(s_grid, UI_W, UI_H - UI_STATUSBAR_H - UI_FOOTER_H);
    lv_obj_align(s_grid, LV_ALIGN_TOP_MID, 0, UI_STATUSBAR_H);
    lv_obj_set_style_bg_color(s_grid, UI_BLACK, 0);
    lv_obj_set_style_bg_opa(s_grid, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(s_grid, 0, 0);
    lv_obj_set_style_radius(s_grid, 0, 0);
    lv_obj_set_style_pad_all(s_grid, 6, 0);
    lv_obj_set_style_pad_gap(s_grid, 6, 0);
    lv_obj_set_flex_flow(s_grid, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_scroll_dir(s_grid, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(s_grid, LV_SCROLLBAR_MODE_OFF);

    const int tile_w = (UI_W - 2 * 6 - (GRID_COLS - 1) * 6) / GRID_COLS; /* = 72 */
    const int tile_h = 58;

    for (int i = 0; i < APP_COUNT; i++) {
        lv_obj_t *t = lv_obj_create(s_grid);
        s_tiles[i] = t;
        lv_obj_set_size(t, tile_w, tile_h);
        lv_obj_set_style_radius(t, 6, 0);
        lv_obj_set_style_bg_opa(t, LV_OPA_COVER, 0);
        lv_obj_set_style_pad_all(t, 0, 0);
        lv_obj_clear_flag(t, LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_t *icon = ui_icon_create(t, APPS[i].icon, lv_color_hex(APPS[i].accent));
        lv_obj_align(icon, LV_ALIGN_TOP_MID, 0, 6);

        lv_obj_t *name = lv_label_create(t);
        lv_label_set_text(name, APPS[i].name);
        lv_obj_set_style_text_font(name, ui_font_mono_sm(), 0);
        lv_obj_set_style_text_color(name, UI_TEXT, 0);
        lv_obj_align(name, LV_ALIGN_BOTTOM_MID, 0, -6);

        style_tile(i, false);
    }
    s_sel = 0;
    style_tile(0, true);
}

static void show_home(void)
{
    if (s_app_screen) { lv_obj_del(s_app_screen); s_app_screen = NULL; }
    s_app_key = NULL;
    s_app_tick = NULL;
    lv_obj_clear_flag(s_grid, LV_OBJ_FLAG_HIDDEN);
    s_view = VIEW_HOME;
    set_footer("[OK] open   [^v<>] move");
}

/* ---- app scaffold --------------------------------------------------------- */

static void open_app(int i)
{
    lv_obj_add_flag(s_grid, LV_OBJ_FLAG_HIDDEN);

    s_app_screen = lv_obj_create(lv_screen_active());
    lv_obj_set_size(s_app_screen, UI_W, UI_H - UI_STATUSBAR_H - UI_FOOTER_H);
    lv_obj_align(s_app_screen, LV_ALIGN_TOP_MID, 0, UI_STATUSBAR_H);
    lv_obj_set_style_bg_color(s_app_screen, UI_BLACK, 0);
    lv_obj_set_style_bg_opa(s_app_screen, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(s_app_screen, 0, 0);
    lv_obj_set_style_radius(s_app_screen, 0, 0);
    lv_obj_set_style_pad_all(s_app_screen, 10, 0);
    lv_obj_clear_flag(s_app_screen, LV_OBJ_FLAG_SCROLLABLE);
    s_app_tick = NULL;

    /* header: icon + app name + an accent underline */
    lv_obj_t *hicon = ui_icon_create(s_app_screen, APPS[i].icon, lv_color_hex(APPS[i].accent));
    lv_obj_align(hicon, LV_ALIGN_TOP_LEFT, 0, 0);

    lv_obj_t *title = lv_label_create(s_app_screen);
    lv_label_set_text(title, APPS[i].name);
    lv_obj_set_style_text_font(title, ui_font_title(), 0);
    lv_obj_set_style_text_color(title, UI_TEXT, 0);
    lv_obj_align(title, LV_ALIGN_TOP_LEFT, 36, 2);

    lv_obj_t *rule = lv_obj_create(s_app_screen);
    lv_obj_set_size(rule, 40, 3);
    lv_obj_align(rule, LV_ALIGN_TOP_LEFT, 2, 30);
    lv_obj_set_style_bg_color(rule, lv_color_hex(APPS[i].accent), 0);
    lv_obj_set_style_border_width(rule, 0, 0);
    lv_obj_set_style_radius(rule, 0, 0);

    if (APPS[i].icon == ICON_SETTINGS) {
        app_settings_open(s_app_screen);
        s_app_key = app_settings_handle_key;
        set_footer(app_settings_footer());
    } else if (APPS[i].icon == ICON_ABOUT) {
        app_about_open(s_app_screen, s_board);
        s_app_key = NULL;
        set_footer("[BACK] home");
    } else if (APPS[i].icon == ICON_SD) {
        app_files_open(s_app_screen, s_board);
        s_app_key = app_files_handle_key;
        set_footer(app_files_footer());
    } else if (APPS[i].icon == ICON_GPIO) {
        app_gpio_open(s_app_screen, s_board);
        s_app_key = app_gpio_handle_key;
        set_footer(app_gpio_footer());
    } else if (APPS[i].icon == ICON_SUBGHZ) {
        app_subghz_open(s_app_screen, s_board);
        s_app_key = app_subghz_handle_key;
        s_app_tick = app_subghz_tick;
        set_footer(app_subghz_footer());
    } else if (APPS[i].icon == ICON_WIFI24) {
        app_nrf24_open(s_app_screen, s_board);
        s_app_key = app_nrf24_handle_key;
        s_app_tick = app_nrf24_tick;
        set_footer(app_nrf24_footer());
    } else if (APPS[i].icon == ICON_NFC) {
        app_nfc_open(s_app_screen, s_board);
        s_app_key = app_nfc_handle_key;
        s_app_tick = app_nfc_tick;
        set_footer(app_nfc_footer());
    } else if (APPS[i].icon == ICON_LORA) {
        app_lora_open(s_app_screen, s_board);
        s_app_key = app_lora_handle_key;
        s_app_tick = app_lora_tick;
        set_footer(app_lora_footer());
    } else {
        lv_obj_t *body = lv_label_create(s_app_screen);
        lv_label_set_text(body, "app scaffold\nlogic lands per\nits own ticket");
        lv_obj_set_style_text_font(body, ui_font_mono(), 0);
        lv_obj_set_style_text_color(body, UI_DIM, 0);
        lv_obj_align(body, LV_ALIGN_CENTER, 0, 6);
        s_app_key = NULL;
        set_footer("[BACK] home");
    }
    s_view = VIEW_APP;
}

/* ---- public API ----------------------------------------------------------- */

void ui_refresh_status(void)
{
    if (!s_status_batt) return;
    board_power_t p = board_power(s_board);
    char buf[24];
    snprintf(buf, sizeof(buf), "%s %u%%", p.charging ? "CHG" : "BAT", p.battery_pct);
    lv_label_set_text(s_status_batt, buf);
    lv_obj_set_style_text_color(s_status_batt, p.charging ? UI_OK : UI_TEXT, 0);
}

void ui_tick(void)
{
    if (s_view == VIEW_APP && s_app_tick) s_app_tick();
}

void ui_handle_key(board_key_t k)
{
    if (s_view == VIEW_HOME) {
        switch (k) {
            case BOARD_KEY_LEFT:  select_tile(s_sel - 1); break;
            case BOARD_KEY_RIGHT: select_tile(s_sel + 1); break;
            case BOARD_KEY_UP:    select_tile(s_sel - GRID_COLS); break;
            case BOARD_KEY_DOWN:  select_tile(s_sel + GRID_COLS); break;
            case BOARD_KEY_OK:    open_app(s_sel); break;
            default: break;
        }
    } else { /* VIEW_APP */
        if (s_app_key && s_app_key(k)) return; /* app consumed it */
        if (k == BOARD_KEY_BACK) show_home();
    }
}

void ui_init(board_t *board)
{
    s_board = board;
    lv_obj_t *scr = lv_screen_active();
    ui_theme_apply_screen(scr);
    make_statusbar(scr);
    make_footer(scr);
    make_home(scr);
    s_app_screen = NULL;
    s_view = VIEW_HOME;
    set_footer("[OK] open   [^v<>] move");
    ui_refresh_status();
}
