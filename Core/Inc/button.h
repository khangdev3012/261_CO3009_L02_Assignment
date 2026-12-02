#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include <stdint.h>

#define NUM_BUTTONS             5
#define BUTTON_PRESS_STATE      0
#define BUTTON_RELEASE_STATE    1
#define LONG_PRESS_DURATION     100

typedef enum {
    BTN_ID_1,
    BTN_ID_2,
    BTN_ID_3,
    BTN_ID_4,
    BTN_ID_USER
} ButtonID_t;

void button_init(void);
void button_reading(void);
uint8_t is_button_pressed(uint8_t index);
uint8_t is_button_pressed_1s(uint8_t index);

#endif /* INC_BUTTON_H_ */
