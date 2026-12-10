#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>

#define INIT              0
#define AUTO_RED1_GREEN2  1
#define AUTO_RED1_AMBER2  2
#define AUTO_GREEN1_RED2  3
#define AUTO_AMBER1_RED2  4
#define AUTO_ALL_RED      5

#define MAN_INIT          10
#define MAN_RED1_GREEN2   11
#define MAN_GREEN1_RED2   12
#define MAN_RED1_AMBER2   13
#define MAN_AMBER1_RED2   14
#define MAN_ALL_RED       15

#define TUNING_INIT       20
#define TUNING_RED        21
#define TUNING_AMBER      22
#define TUNING_GREEN      23

extern int status;

extern int time_red;
extern int time_amber;
extern int time_green;

// nhiet do va do am doc tu dht20
extern float env_temp;
extern float env_humi;
extern int   env_valid; // 1 neu doc thanh cong

#endif /* INC_GLOBAL_H_ */
