/*
 * timer.c
 *
 *  Created on: Oct 18, 2026
 *      Author: nk
 */
#include "main.h"
#include "timer.h"
#include "input_reading.h"

static volatile int timer_counter[NO_OF_TIMERS] = {0};
static volatile int timer_flag[NO_OF_TIMERS] = {0};

void setTimer(int index, int duration) {
    if (index >= 0 && index < NO_OF_TIMERS) {
        if (duration <= 0) {
            timer_counter[index] = 0;
            timer_flag[index] = 1;
        } else {
            timer_counter[index] = duration;
            timer_flag[index] = 0;
        }
    }
}

int isTimerExpired(int index) {
    if (index >= 0 && index < NO_OF_TIMERS) {
        if (timer_flag[index] == 1) {
            return 1;
        }
    }
    return 0;
}

void timerRun(void) {
    for (int i = 0; i < NO_OF_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i] -= TIMER_CYCLE;
            if (timer_counter[i] <= 0) {
                timer_counter[i] = 0;
                timer_flag[i] = 1;
            }
        }
    }
}

// Hàm ngắt Timer 2 được gọi mỗi 10ms (Mục 4.3.3)
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM2) {
        timerRun();
        button_reading();
    }
}

