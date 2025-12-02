#include "Blink_2led.h"
#include "Delay.h"
#include "main.h"
uint32_t time_led1;
uint16_t pwm_val = 0;
uint8_t pwm_dir = 1; // 1 = tang, 0 = gi?m

LedStatus Led_Status = Led_off;
void led_status1() {
    if (HAL_GetTick() - time_led1 >= 500) {
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_14);
        time_led1 = HAL_GetTick();
    }
}

void led_status2() {
    // t?o hi?u ?ng tang gi?m sáng
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, pwm_val);
		if ( GPIO_PIN_14 == 0 ){
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, GPIO_PIN_SET);}
		if ( GPIO_PIN_14 == 1 ){
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, GPIO_PIN_RESET);
		
		}
    if (pwm_dir) {
        pwm_val++;
        if (pwm_val >= 999) pwm_dir = 0;
    } else {
        pwm_val--;
        if (pwm_val == 0) pwm_dir = 1;
    }

    delay_ms(5);
}

void led_off() {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, GPIO_PIN_SET);
	// tat luon pwm
	 __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 0);
}

void blink_led() {
    switch (Led_Status) {
        case Led_off:
            led_off();
        break;

        case Led1_ON:
            led_status1();
        break;

        case Led2_ON:
            led_status2();
        break;
    }
}
