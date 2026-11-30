#include "fsm_mode.h"
#include "fsm_automatic.h"
#include "fsm_tuning.h"
#include "fsm_manual.h"
#include "global.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include "dht20.h"
#include "lcd.h"
#include <stdio.h>

static void fsm_lcd_render(void) {
    char line0[17];
    char line1[17];
    DHT20_Data_t env = dht20_get_data();

    float t_float = env.is_valid ? env.temperature : 0.0f;
	float h_float = env.is_valid ? env.humidity : 0.0f;

	switch (g_sys_mode) {
		case MODE_NORMAL:
			snprintf(line0, sizeof(line0), "AUTO R1:%02u R2:%02u", g_counter_r1, g_counter_r2);
			if (env.is_valid) {
				snprintf(line1, sizeof(line1), "T:%.1fC H:%.1f%%  ", t_float, h_float);
			} else {
				snprintf(line1, sizeof(line1), "DHT20: READING..");
			}
			break;

        case MODE_TUNING_RED:
            snprintf(line0, sizeof(line0), "MODE 2: CFG RED  ");
            snprintf(line1, sizeof(line1), "SET:%02us (CUR:%02u)  ", g_temp_val, g_time_red);
            break;

        case MODE_TUNING_AMBER:
            snprintf(line0, sizeof(line0), "MODE 3: CFG YEL  ");
            snprintf(line1, sizeof(line1), "SET:%02us (CUR:%02u)  ", g_temp_val, g_time_amber);
            break;

        case MODE_TUNING_GREEN:
            snprintf(line0, sizeof(line0), "MODE 4: CFG GR   ");
            snprintf(line1, sizeof(line1), "SET:%02us (CUR:%02u)  ", g_temp_val, g_time_green);
            break;

        case MODE_MANUAL:
            if (g_manual_state == 0) {
                snprintf(line0, sizeof(line0), "MODE 5: MANUAL        ");
                snprintf(line1, sizeof(line1), "R1-GREEN R2-RED ");
            } else {
                snprintf(line0, sizeof(line0), "MODE 5: MANUAL        ");
                snprintf(line1, sizeof(line1), "R1-RED R2-GREEN  ");
            }
            break;

        default:
            snprintf(line0, sizeof(line0), "SYSTEM READY");
            snprintf(line1, sizeof(line1), "                 ");
            break;
    }

    LCD_Print_Pos(0, 0);
    LCD_Str(line0);
    LCD_Print_Pos(1, 0);
    LCD_Str(line1);
}

void fsm_system_init(void) {
    global_init();
    fsm_automatic_enter();
    set_timer(TIMER_LCD_REFRESH, 200U);
    fsm_lcd_render();
}

void fsm_system_run(void) {
    /* 1. Khôi phục mặc định khẩn cấp bằng USER_BTN */
    if (is_button_pressed(BTN_ID_USER)) {
        global_init();
        fsm_automatic_enter();
        fsm_lcd_render();
        return;
    }

    /* 2. Chuyển vòng giữa các Mode chính bằng BTN_ID_1 */
    if (is_button_pressed(BTN_ID_1)) {
        switch (g_sys_mode) {
            case MODE_NORMAL:
                fsm_tuning_enter(MODE_TUNING_RED, g_time_red, LIGHT_RED);
                break;
            case MODE_TUNING_RED:
                fsm_tuning_enter(MODE_TUNING_AMBER, g_time_amber, LIGHT_AMBER);
                break;
            case MODE_TUNING_AMBER:
                fsm_tuning_enter(MODE_TUNING_GREEN, g_time_green, LIGHT_GREEN);
                break;
            case MODE_TUNING_GREEN:
                fsm_manual_enter();
                break;
            case MODE_MANUAL:
            default:
                fsm_automatic_enter();
                break;
        }
        fsm_lcd_render();
        return;
    }

    /* 3. Điều phối thực thi tới từng FSM con tương ứng */
    switch (g_sys_mode) {
        case MODE_NORMAL:
            fsm_automatic_run();
            break;

        case MODE_TUNING_RED:
        case MODE_TUNING_AMBER:
        case MODE_TUNING_GREEN:
            fsm_tuning_run();
            /* Tự thoát về Normal nếu bỏ quên quá 15s không thao tác */
            if (is_timer_expired(TIMER_AUTO_EXIT)) {
                fsm_automatic_enter();
            }
            break;

        case MODE_MANUAL:
            fsm_manual_run();
            break;

        default:
            fsm_automatic_enter();
            break;
    }

    /* 4. Làm mới LCD định kỳ mỗi 200ms */
    if (is_timer_expired(TIMER_LCD_REFRESH)) {
        set_timer(TIMER_LCD_REFRESH, 200);
        fsm_lcd_render();
    }
}
