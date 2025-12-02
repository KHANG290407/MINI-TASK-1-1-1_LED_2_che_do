#include "Button.h"
#include "Blink_2led.h"

uint8_t btn_current = 1;
uint8_t btn_last = 1;
uint8_t btn_filter = 1;
uint8_t is_debounce = 0;

uint32_t time_debounce;
uint32_t time_press;
uint8_t is_long_press_check = 0;

__weak void press_button() {
    // d?i ch? d?
    switch (Led_Status) {
        case Led_off:
            Led_Status = Led1_ON;
            time_led1 = HAL_GetTick();
        break;

        case Led1_ON:
            Led_Status = Led2_ON;
        break;

        case Led2_ON:
            Led_Status = Led_off;
        break;
    }
}

__weak void release_button(){}
__weak void press_short_time_button(){}
__weak void press_timeout_button(){}

__weak void button_handle() {
    uint8_t state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);

    // l?c nhi?u
    if (state != btn_filter) {
        btn_filter = state;
        is_debounce = 1;
        time_debounce = HAL_GetTick();
    }

    if (is_debounce && HAL_GetTick() - time_debounce >= 15) {
        btn_current = btn_filter;
        is_debounce = 0;
    }

    // x? lý nh?n / th?
    if (btn_current != btn_last) {
        if (btn_current == 0) {
            press_button();
            time_press = HAL_GetTick();
            is_long_press_check = 1;
        } else {
            release_button();

            if (HAL_GetTick() - time_press <= 1000)
                press_short_time_button();

            is_long_press_check = 0;
        }
        btn_last = btn_current;
    }

    // nh?n gi? > 3 giây
    if (is_long_press_check && HAL_GetTick() - time_press >= 3000) {
        press_timeout_button();
        is_long_press_check = 0;
    }
}
