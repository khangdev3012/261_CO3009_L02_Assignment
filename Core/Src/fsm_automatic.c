#include "global.h"
#include "fsm_automatic.h"
#include "software_timer.h"
#include "traffic_light.h"

void fsm_automatic_enter(void) {
    g_sys_mode     = MODE_NORMAL;
    g_normal_phase = PHASE_R1_GREEN_R2_RED;
    g_counter_r1   = g_time_green;
    g_counter_r2   = g_time_red;
    traffic_set_pair(LIGHT_GREEN, LIGHT_RED);
    set_timer(TIMER_TRAFFIC_1S, 1000);
}

void fsm_automatic_run(void) {
    if (!is_timer_expired(TIMER_TRAFFIC_1S)) {
        return;
    }
    set_timer(TIMER_TRAFFIC_1S, 1000);

    if (g_counter_r1 > 0) g_counter_r1--;
    if (g_counter_r2 > 0) g_counter_r2--;

    switch (g_normal_phase) {
        case PHASE_R1_GREEN_R2_RED:
            if (g_counter_r1 == 0) {
                g_normal_phase = PHASE_R1_YELLOW_R2_RED;
                g_counter_r1   = g_time_yellow;
                traffic_set_pair(LIGHT_YELLOW, LIGHT_RED);
            }
            break;

        case PHASE_R1_YELLOW_R2_RED:
            if (g_counter_r1 == 0) {
                g_normal_phase = PHASE_R1_RED_R2_GREEN;
                g_counter_r1   = g_time_red;
                g_counter_r2   = g_time_green;
                traffic_set_pair(LIGHT_RED, LIGHT_GREEN);
            }
            break;

        case PHASE_R1_RED_R2_GREEN:
            if (g_counter_r2 == 0) {
                g_normal_phase = PHASE_R1_RED_R2_YELLOW;
                g_counter_r2   = g_time_yellow;
                traffic_set_pair(LIGHT_RED, LIGHT_YELLOW);
            }
            break;

        case PHASE_R1_RED_R2_YELLOW:
            if (g_counter_r2 == 0) {
                g_normal_phase = PHASE_R1_GREEN_R2_RED;
                g_counter_r1   = g_time_green;
                g_counter_r2   = g_time_red;
                traffic_set_pair(LIGHT_GREEN, LIGHT_RED);
            }
            break;

        default:
            fsm_automatic_enter();
            break;
    }
}
