#include <global.h>
#include "traffic_light.h"
#include "main.h"

static uint8_t blink_state = 0;

void traffic_light_init(void) {
    blink_state = 0;
    traffic_set_pair(LIGHT_OFF, LIGHT_OFF);
}

void traffic_set_state(TrafficRoad_t road, TrafficColor_t color) {
    GPIO_PinState bit_1 = GPIO_PIN_RESET;
    GPIO_PinState bit_2 = GPIO_PIN_RESET;

    switch (color) {
        case LIGHT_OFF:
            bit_1 = GPIO_PIN_RESET; // (0, 0)
            bit_2 = GPIO_PIN_RESET;
            break;
        case LIGHT_RED:
            bit_1 = GPIO_PIN_SET;   // (1, 1)
            bit_2 = GPIO_PIN_SET;
            break;
        case LIGHT_YELLOW:
            bit_1 = GPIO_PIN_RESET; // (0, 1)
            bit_2 = GPIO_PIN_SET;
            break;
        case LIGHT_GREEN:
            bit_1 = GPIO_PIN_SET;   // (1, 0)
            bit_2 = GPIO_PIN_RESET;
            break;
        default:
            bit_1 = GPIO_PIN_RESET;
            bit_2 = GPIO_PIN_RESET;
            break;
    }

    if (road == TRAFFIC_ROAD_1) {
        HAL_GPIO_WritePin(TL1_1_GPIO_Port, TL1_1_Pin, bit_1);
        HAL_GPIO_WritePin(TL1_2_GPIO_Port, TL1_2_Pin, bit_2);
    } else if (road == TRAFFIC_ROAD_2) {
        HAL_GPIO_WritePin(TL2_1_GPIO_Port, TL2_1_Pin, bit_1);
        HAL_GPIO_WritePin(TL2_2_GPIO_Port, TL2_2_Pin, bit_2);
    }
}

void traffic_set_pair(TrafficColor_t road1_color, TrafficColor_t road2_color) {
    if (g_sys_mode != MODE_TUNING_GREEN && road1_color == LIGHT_GREEN && road2_color == LIGHT_GREEN) {
        traffic_set_state(TRAFFIC_ROAD_1, LIGHT_RED);
        traffic_set_state(TRAFFIC_ROAD_2, LIGHT_RED);
        return;
    }
    traffic_set_state(TRAFFIC_ROAD_1, road1_color);
    traffic_set_state(TRAFFIC_ROAD_2, road2_color);
}

void traffic_reset_blink(void) {
    blink_state = 0;
}

void traffic_toggle_color(TrafficColor_t color) {
    if (color == LIGHT_OFF) {
        traffic_set_pair(LIGHT_OFF, LIGHT_OFF);
        return;
    }

    blink_state = !blink_state;
    if (blink_state) {
        traffic_set_pair(color, color);
    } else {
        traffic_set_pair(LIGHT_OFF, LIGHT_OFF);
    }
}
