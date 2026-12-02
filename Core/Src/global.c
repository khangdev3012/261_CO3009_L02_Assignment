#include "global.h"

SystemMode_t  g_sys_mode     = MODE_NORMAL;
NormalPhase_t g_normal_phase = PHASE_R1_GREEN_R2_RED;

uint8_t g_time_red     = DEFAULT_RED_SEC;
uint8_t g_time_yellow  = DEFAULT_YELLOW_SEC;
uint8_t g_time_green   = DEFAULT_GREEN_SEC;
uint8_t g_temp_val     = DEFAULT_RED_SEC;

uint8_t g_counter_r1   = DEFAULT_GREEN_SEC;
uint8_t g_counter_r2   = DEFAULT_RED_SEC;
uint8_t g_manual_state = 0;

void global_init(void) {
    g_sys_mode     = MODE_NORMAL;
    g_normal_phase = PHASE_R1_GREEN_R2_RED;

    g_time_red     = DEFAULT_RED_SEC;
    g_time_yellow  = DEFAULT_YELLOW_SEC;
    g_time_green   = DEFAULT_GREEN_SEC;
    g_temp_val     = g_time_red;

    g_counter_r1   = g_time_green;
    g_counter_r2   = g_time_red;
    g_manual_state = 0;
}
