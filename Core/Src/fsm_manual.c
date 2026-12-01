#include "global.h"
#include "fsm_manual.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"

typedef enum {
    MANUAL_HOLD,
    MANUAL_TRANSIT_TO_R2_GREEN,
    MANUAL_TRANSIT_TO_R1_GREEN
} ManualSubState_t;

static ManualSubState_t manual_sub_state = MANUAL_HOLD;
static uint8_t          yellow_rem_sec    = 0;

void fsm_manual_enter(void) {
    g_sys_mode       = MODE_MANUAL;
    g_manual_state   = 0;
    manual_sub_state = MANUAL_HOLD;
    yellow_rem_sec    = 0;
    traffic_set_pair(LIGHT_GREEN, LIGHT_RED);
}

void fsm_manual_run(void) {
    if (manual_sub_state == MANUAL_HOLD && is_button_pressed(BTN_ID_2)) {
        yellow_rem_sec = (g_time_yellow > 0) ? g_time_yellow : 1;

        if (g_manual_state == 0) {
            manual_sub_state = MANUAL_TRANSIT_TO_R2_GREEN;
            traffic_set_pair(LIGHT_YELLOW, LIGHT_RED);
        } else {
            manual_sub_state = MANUAL_TRANSIT_TO_R1_GREEN;
            traffic_set_pair(LIGHT_RED, LIGHT_YELLOW);
        }

        set_timer(TIMER_TRAFFIC_1S, 1000);
        return;
    }

    if (manual_sub_state != MANUAL_HOLD && is_timer_expired(TIMER_TRAFFIC_1S)) {
        if (yellow_rem_sec > 0) {
            yellow_rem_sec--;
        }

        if (yellow_rem_sec == 0) {
            if (manual_sub_state == MANUAL_TRANSIT_TO_R2_GREEN) {
                g_manual_state = 1;
                traffic_set_pair(LIGHT_RED, LIGHT_GREEN);
            } else if (manual_sub_state == MANUAL_TRANSIT_TO_R1_GREEN) {
                g_manual_state = 0;
                traffic_set_pair(LIGHT_GREEN, LIGHT_RED);
            }
            manual_sub_state = MANUAL_HOLD;
        } else {
            set_timer(TIMER_TRAFFIC_1S, 1000);
        }
    }
}
