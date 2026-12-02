#include "software_timer.h"

static uint32_t timer_counter[MAX_TIMERS];
static uint8_t  timer_flag[MAX_TIMERS];

void timer_init(void) {
    for (uint8_t i = 0; i < MAX_TIMERS; i++) {
        timer_counter[i] = 0;
        timer_flag[i]    = 0;
    }
}

void set_timer(uint8_t index, uint32_t duration_ms) {
    if (index >= MAX_TIMERS) {
        return;
    }
    timer_counter[index] = duration_ms / TIMER_CYCLE_MS;
    timer_flag[index]    = 0;
}

uint8_t is_timer_expired(uint8_t index) {
    if (index >= MAX_TIMERS) {
        return 0;
    }
    if (timer_flag[index] == 1) {
        timer_flag[index] = 0;
        return 1;
    }
    return 0;
}

void timer_run(void) {
    for (uint8_t i = 0; i < MAX_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] == 0) {
                timer_flag[i] = 1;
            }
        }
    }
}
