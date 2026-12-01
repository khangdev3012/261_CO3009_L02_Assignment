#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include <stdint.h>

#define MAX_TIMERS      5
#define TIMER_CYCLE_MS  10

typedef enum {
    TIMER_TRAFFIC_1S,
    TIMER_BLINK_2HZ,
    TIMER_LCD_REFRESH,
    TIMER_FAST_INC,
    TIMER_AUTO_EXIT
} TimerID_t;

void timer_init(void);
void set_timer(uint8_t index, uint32_t duration_ms);
uint8_t is_timer_expired(uint8_t index);
void timer_run(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
