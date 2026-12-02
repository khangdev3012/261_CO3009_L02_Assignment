#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>

/* Các chế độ hoạt động chính của hệ thống */
typedef enum {
    MODE_NORMAL = 1,
    MODE_TUNING_RED,
    MODE_TUNING_YELLOW,
    MODE_TUNING_GREEN,
    MODE_MANUAL
} SystemMode_t;

/* 4 pha tuần tự trong chế độ tự động */
typedef enum {
    PHASE_R1_GREEN_R2_RED,
    PHASE_R1_YELLOW_R2_RED,
    PHASE_R1_RED_R2_GREEN,
    PHASE_R1_RED_R2_YELLOW
} NormalPhase_t;

/* Thời gian cấu hình mặc định (giây) */
#define DEFAULT_RED_SEC     5
#define DEFAULT_YELLOW_SEC   2
#define DEFAULT_GREEN_SEC   3
#define MAX_TIME_SEC        99
#define MIN_TIME_SEC        1

/* Biến dùng chung giữa tầng FSM và tầng hiển thị */
extern SystemMode_t  g_sys_mode;
extern NormalPhase_t g_normal_phase;

extern uint8_t g_time_red;
extern uint8_t g_time_yellow;
extern uint8_t g_time_green;
extern uint8_t g_temp_val;      /* Giá trị tạm thời trong chế độ Tuning */

extern uint8_t g_counter_r1;    /* Bộ đếm ngược hiện tại của Tuyến 1 (giây) */
extern uint8_t g_counter_r2;    /* Bộ đếm ngược hiện tại của Tuyến 2 (giây) */
extern uint8_t g_manual_state;  /* 0: R1 Xanh - R2 Đỏ | 1: R1 Đỏ - R2 Xanh */

void global_init(void);

#endif /* INC_GLOBAL_H_ */
