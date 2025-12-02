#ifndef __BUTTON_H
#define __BUTTON_H

#include "stm32f1xx_hal.h"
#include "main.h"
// ====== extern bi?n toàn c?c ======
extern uint8_t btn_curent;
extern uint8_t btn_last;
extern uint8_t btn_filter;
extern uint8_t sta;
extern uint32_t time_curent;
extern uint8_t is_debuoncs;
extern uint32_t time_pressed_button;
extern uint8_t is_timout_pressing_button;

// ====== khai báo hàm ======
void button_handle(void);
void press_button(void);
void release_button(void);
void press_short_time_button(void);
void press_timeout_button(void);
#endif 

