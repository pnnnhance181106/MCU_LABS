#include "software_timer.h"

#define TICK_MS 10 // chu ky tick 10ms

static int timer_counter[NUM_TIMERS];
int timer_flag[NUM_TIMERS];

// dat thoi gian dem nguoc (ms)
void setTimer(int index, int duration_ms) {
    if (index < 0 || index >= NUM_TIMERS) return;
    int ticks = duration_ms / TICK_MS;
    if (ticks < 1) ticks = 1;
    timer_counter[index] = ticks;
    timer_flag[index] = 0;
}

// goi moi 10ms trong scheduler de giam counter
void timer_run(void) {
    for (int i = 0; i < NUM_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] == 0) timer_flag[i] = 1; // het gio
        }
    }
}
