#ifndef INC_FSM_TUNING_H_
#define INC_FSM_TUNING_H_

#include "global.h"
#include <stdint.h>
#include "traffic_light.h"

void fsm_tuning_enter(SystemMode_t target_mode, uint8_t current_val, TrafficColor_t blink_color);
void fsm_tuning_run(void);

#endif /* INC_FSM_TUNING_H_ */
