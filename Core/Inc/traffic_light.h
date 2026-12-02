#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include <stdint.h>

typedef enum {
    TRAFFIC_ROAD_1,
    TRAFFIC_ROAD_2
} TrafficRoad_t;

typedef enum {
    LIGHT_OFF,
    LIGHT_RED,
    LIGHT_YELLOW,
    LIGHT_GREEN
} TrafficColor_t;

void traffic_light_init(void);
void traffic_set_state(TrafficRoad_t road, TrafficColor_t color);
void traffic_set_pair(TrafficColor_t road1_color, TrafficColor_t road2_color);

void traffic_reset_blink(void);
void traffic_toggle_color(TrafficColor_t color);

#endif /* INC_TRAFFIC_LIGHT_H_ */
