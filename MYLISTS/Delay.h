#ifndef DELAY_H
#define DELAY_H

#include "stm32f1xx_hal.h"
#include "main.h"

// delay b?ng Timer
void delay_us(uint16_t us);
void delay_ms(uint16_t ms);

// Callback timer (n?u b?n mu?n dùng timer làm interrupt)
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);

#endif
