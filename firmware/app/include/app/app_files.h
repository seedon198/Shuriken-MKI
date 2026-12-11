/*
 * SHURIKEN Mk.I - Files app (ticket #19). Browses the SD tree under /shuriken.
 */
#ifndef SHURIKEN_APP_FILES_H
#define SHURIKEN_APP_FILES_H

#include "board.h"
#include "lvgl.h"

void app_files_open(lv_obj_t *body, board_t *board);
bool app_files_handle_key(board_key_t k);  /* true = consumed; false lets ui go home (BACK at root) */
const char *app_files_footer(void);

#endif
