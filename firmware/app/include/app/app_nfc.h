#ifndef SHURIKEN_APP_NFC_H
#define SHURIKEN_APP_NFC_H
#include "board.h"
#include "lvgl.h"
void app_nfc_open(lv_obj_t *body, board_t *board);
bool app_nfc_handle_key(board_key_t k);
void app_nfc_tick(void);
const char *app_nfc_footer(void);
#endif
