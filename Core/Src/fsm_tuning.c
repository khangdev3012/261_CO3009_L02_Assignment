#include "fsm_tuning.h"
#include "software_timer.h"
#include "button.h"

static void apply_balanced_time(void) {
    if (g_sys_mode == MODE_TUNING_RED) {
        g_time_red = g_temp_val;
        if (g_time_red <= g_time_yellow) {
            g_time_yellow = 1;
            if (g_time_red <= 1) g_time_red = 2;
        }
        g_time_green = g_time_red - g_time_yellow;
    }
    else if (g_sys_mode == MODE_TUNING_YELLOW) {
        g_time_yellow = g_temp_val;
        if (g_time_green + g_time_yellow > MAX_TIME_SEC) {
            g_time_yellow = MAX_TIME_SEC - g_time_green;
        }
        g_time_red = g_time_green + g_time_yellow;
    }
    else if (g_sys_mode == MODE_TUNING_GREEN) {
        g_time_green = g_temp_val;
        if (g_time_green + g_time_yellow > MAX_TIME_SEC) {
            g_time_green = MAX_TIME_SEC - g_time_yellow;
        }
        g_time_red = g_time_green + g_time_yellow;
    }
}

void fsm_tuning_enter(SystemMode_t target_mode, uint8_t current_val, TrafficColor_t blink_color) {
    g_sys_mode = target_mode;
    g_temp_val = current_val;
    traffic_reset_blink();
    traffic_toggle_color(blink_color);
    set_timer(TIMER_BLINK_2HZ, 250);
    set_timer(TIMER_AUTO_EXIT, 15000);
}

void fsm_tuning_run(void) {
    if (is_timer_expired(TIMER_BLINK_2HZ)) {
        set_timer(TIMER_BLINK_2HZ, 250);
        if (g_sys_mode == MODE_TUNING_RED)   traffic_toggle_color(LIGHT_RED);
        if (g_sys_mode == MODE_TUNING_YELLOW) traffic_toggle_color(LIGHT_YELLOW);
        if (g_sys_mode == MODE_TUNING_GREEN) traffic_toggle_color(LIGHT_GREEN);
    }

    if (is_button_pressed(BTN_ID_2)) {
        g_temp_val = (g_temp_val >= MAX_TIME_SEC) ? MIN_TIME_SEC : (g_temp_val + 1);
        set_timer(TIMER_FAST_INC, 200);
        set_timer(TIMER_AUTO_EXIT, 15000);
    }
    else if (is_button_pressed_1s(BTN_ID_2)) {
        if (is_timer_expired(TIMER_FAST_INC)) {
            set_timer(TIMER_FAST_INC, 200);
            g_temp_val = (g_temp_val >= MAX_TIME_SEC) ? MIN_TIME_SEC : (g_temp_val + 1);
            set_timer(TIMER_AUTO_EXIT, 15000);
        }
    }

    if (is_button_pressed(BTN_ID_4)) {
        g_temp_val = (g_temp_val <= MIN_TIME_SEC) ? MAX_TIME_SEC : (g_temp_val - 1);
        set_timer(TIMER_AUTO_EXIT, 15000);
    }
    else if (is_button_pressed_1s(BTN_ID_4)) {
        if (is_timer_expired(TIMER_FAST_INC)) {
            set_timer(TIMER_FAST_INC, 200);
            g_temp_val = (g_temp_val >= MAX_TIME_SEC) ? MIN_TIME_SEC : (g_temp_val - 1);
            set_timer(TIMER_AUTO_EXIT, 15000);
        }
    }

    if (is_button_pressed(BTN_ID_3)) {
        apply_balanced_time();
        set_timer(TIMER_AUTO_EXIT, 15000);
    }
}
