#include "Delay.h"
#include "main.h"
void delay_us(uint16_t us) {
    htim2.Instance->CNT = 0; // TIM2 -> CNT = 0;
    HAL_TIM_Base_Start(&htim2);
    while (htim2.Instance->CNT < us);
    HAL_TIM_Base_Stop(&htim2);
}

void delay_ms(uint16_t ms) {
    while (ms--) delay_us(1000);
}
