/*
 * SHURIKEN Mk.I - Settings app screen (ticket #21).
 * Built into the shared app scaffold's body by ui.c.
 */
#ifndef SHURIKEN_APP_SETTINGS_H
#define SHURIKEN_APP_SETTINGS_H

#include "board.h"
#include "lvgl.h"

void app_settings_open(lv_obj_t *body);          /* build rows into the given container */
bool app_settings_handle_key(board_key_t k);     /* true = consumed; false lets ui go home (BACK) */
const char *app_settings_footer(void);           /* key-legend for the footer */

#endif
