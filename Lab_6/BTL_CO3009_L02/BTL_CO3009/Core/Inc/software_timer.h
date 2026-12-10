#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define NUM_TIMERS 3

extern int timer_flag[NUM_TIMERS];

void setTimer(int index, int duration_ms);
void timer_run(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
