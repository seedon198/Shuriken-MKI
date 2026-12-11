#ifndef SHURIKEN_APP_NRF24_H
#define SHURIKEN_APP_NRF24_H
#include "board.h"
#include "lvgl.h"
void app_nrf24_open(lv_obj_t *body, board_t *board);
bool app_nrf24_handle_key(board_key_t k);
void app_nrf24_tick(void);
const char *app_nrf24_footer(void);
#endif
