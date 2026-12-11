#ifndef SHURIKEN_APP_LORA_H
#define SHURIKEN_APP_LORA_H
#include "board.h"
#include "lvgl.h"
void app_lora_open(lv_obj_t *body, board_t *board);
bool app_lora_handle_key(board_key_t k);
void app_lora_tick(void);
const char *app_lora_footer(void);
#endif
