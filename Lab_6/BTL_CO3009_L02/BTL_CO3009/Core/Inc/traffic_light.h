#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include <stdint.h>

typedef enum {
    LIGHT_OFF = 0,
    LIGHT_RED,
    LIGHT_YELLOW,
    LIGHT_GREEN
} TrafficColor_t;

void traffic_set(uint8_t way, TrafficColor_t color);

#endif /* INC_TRAFFIC_LIGHT_H_ */
