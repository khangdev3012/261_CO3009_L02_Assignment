#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include <stdint.h>

#define MAX_TIMERS      5
#define TIMER_CYCLE_MS  10

/* Định danh các kênh Software Timer dùng cho FSM */
typedef enum {
    TIMER_TRAFFIC_1S,	    /* Đếm nhịp 1000ms cho giao thông Normal */
    TIMER_BLINK_2HZ,        /* Đếm nhịp 250ms nhấp nháy đèn Tuning */
    TIMER_LCD_REFRESH,      /* Đếm nhịp 200ms cập nhật màn hình LCD */
    TIMER_FAST_INC,         /* Đếm nhịp 200ms tăng nhanh khi nhấn đè nút */
    TIMER_AUTO_EXIT         /* Đếm nhịp 15000ms tự thoát Tuning nếu không thao tác */
} TimerID_t;

void timer_init(void);
void set_timer(uint8_t index, uint32_t duration_ms);
uint8_t is_timer_expired(uint8_t index);
void timer_run(void);    /* Đăng ký vào Scheduler chu kỳ 10ms (1 tick) */

#endif /* INC_SOFTWARE_TIMER_H_ */
