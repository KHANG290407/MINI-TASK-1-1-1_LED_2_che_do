#ifndef BLINK_2_LED_H
#define BLINK_2_LED_H

#include "stm32f1xx_hal.h"
#include "main.h"

extern uint32_t time_led1;

typedef enum {
    Led_off = 0,
    Led1_ON,     // ch? d? 1: nh?p nháy
    Led2_ON      // ch? d? 2: tang gi?m sáng
} LedStatus;

extern LedStatus Led_Status;

void led_status1(void);
void led_status2(void);
void led_off(void);
void blink_led(void);

#endif
