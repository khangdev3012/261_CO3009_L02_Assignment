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
static uint8_t          amber_rem_sec    = 0;

void fsm_manual_enter(void) {
    g_sys_mode       = MODE_MANUAL;
    g_manual_state   = 0;
    manual_sub_state = MANUAL_HOLD;
    amber_rem_sec    = 0;
    traffic_set_pair(LIGHT_GREEN, LIGHT_RED);
}

void fsm_manual_run(void) {
    /* Chỉ nhận lệnh chuyển đổi khi đang ở trạng thái giữ ổn định (không đang trong pha vàng đệm) */
    if (manual_sub_state == MANUAL_HOLD && is_button_pressed(BTN_ID_2)) {
        amber_rem_sec = (g_time_amber > 0) ? g_time_amber : 1;

        if (g_manual_state == 0) {
            manual_sub_state = MANUAL_TRANSIT_TO_R2_GREEN;
            traffic_set_pair(LIGHT_AMBER, LIGHT_RED);
        } else {
            manual_sub_state = MANUAL_TRANSIT_TO_R1_GREEN;
            traffic_set_pair(LIGHT_RED, LIGHT_AMBER);
        }

        set_timer(TIMER_TRAFFIC_1S, 1000);
        return;
    }

    /* Đếm ngược từng giây trong pha đèn vàng chuyển tiếp */
    if (manual_sub_state != MANUAL_HOLD && is_timer_expired(TIMER_TRAFFIC_1S)) {
        if (amber_rem_sec > 0) {
            amber_rem_sec--;
        }

        if (amber_rem_sec == 0U) {
            if (manual_sub_state == MANUAL_TRANSIT_TO_R2_GREEN) {
                g_manual_state = 1U;
                traffic_set_pair(LIGHT_RED, LIGHT_GREEN);
            } else if (manual_sub_state == MANUAL_TRANSIT_TO_R1_GREEN) {
                g_manual_state = 0U;
                traffic_set_pair(LIGHT_GREEN, LIGHT_RED);
            }
            manual_sub_state = MANUAL_HOLD;
        } else {
            set_timer(TIMER_TRAFFIC_1S, 1000U);
        }
    }
}
