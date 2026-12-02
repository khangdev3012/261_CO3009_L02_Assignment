#include "button.h"
#include "main.h"

static GPIO_TypeDef* const btn_ports[NUM_BUTTONS] = {
    BTN1_GPIO_Port,
    BTN2_GPIO_Port,
    BTN3_GPIO_Port,
    BTN4_GPIO_Port,
    USER_BTN_GPIO_Port
};

static const uint16_t btn_pins[NUM_BUTTONS] = {
    BTN1_Pin,
    BTN2_Pin,
    BTN3_Pin,
    BTN4_Pin,
    USER_BTN_Pin
};

static uint8_t  debounce_reg0[NUM_BUTTONS];
static uint8_t  debounce_reg1[NUM_BUTTONS];
static uint8_t  debounce_reg2[NUM_BUTTONS];
static uint8_t  stable_state[NUM_BUTTONS];

static uint8_t  flag_pressed[NUM_BUTTONS];
static uint8_t  flag_pressed_1s[NUM_BUTTONS];
static uint16_t hold_counter[NUM_BUTTONS];

void button_init(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        debounce_reg0[i]   = BUTTON_RELEASE_STATE;
        debounce_reg1[i]   = BUTTON_RELEASE_STATE;
        debounce_reg2[i]   = BUTTON_RELEASE_STATE;
        stable_state[i]    = BUTTON_RELEASE_STATE;
        flag_pressed[i]    = 0;
        flag_pressed_1s[i] = 0;
        hold_counter[i]    = 0;
    }
}

void button_reading(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        debounce_reg2[i] = debounce_reg1[i];
        debounce_reg1[i] = debounce_reg0[i];
        debounce_reg0[i] = (HAL_GPIO_ReadPin(btn_ports[i], btn_pins[i]) == GPIO_PIN_RESET)
                           ? BUTTON_PRESS_STATE
                           : BUTTON_RELEASE_STATE;

        if ((debounce_reg0[i] == debounce_reg1[i]) && (debounce_reg1[i] == debounce_reg2[i])) {
            if (stable_state[i] != debounce_reg2[i]) {
                stable_state[i] = debounce_reg2[i];

                if (stable_state[i] == BUTTON_PRESS_STATE) {
                    flag_pressed[i] = 1;
                    hold_counter[i] = LONG_PRESS_DURATION;
                } else {
                    flag_pressed_1s[i] = 0;
                    hold_counter[i]    = 0;
                }
            } else {
                if (stable_state[i] == BUTTON_PRESS_STATE) {
                    if (hold_counter[i] > 0) {
                        hold_counter[i]--;
                        if (hold_counter[i] == 0) {
                            flag_pressed_1s[i] = 1;
                        }
                    }
                }
            }
        }
    }
}

uint8_t is_button_pressed(uint8_t index) {
    if (index >= NUM_BUTTONS) {
        return 0;
    }
    if (flag_pressed[index] == 1) {
        flag_pressed[index] = 0;
        return 1;
    }
    return 0;
}

uint8_t is_button_pressed_1s(uint8_t index) {
    if (index >= NUM_BUTTONS) {
        return 0;
    }
    return flag_pressed_1s[index];
}
