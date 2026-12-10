#include "fsm_manual.h"
#include "global.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include "lcd.h"

// may trang thai che do bang tay (nut 1 doi pha, nut 0 sang tuning)
void fsm_manual_run(void) {
    switch (status) {
        case MAN_INIT:
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_RED);
            lcd_set_cursor(0, 0);
            lcd_print_str("MODE: MANUAL    ");
            button_clear_flags();
            status = MAN_ALL_RED; // dung do-do cho bam nut 1
            break;

        case MAN_ALL_RED:
            if (isButtonPressed(1)) status = MAN_RED1_GREEN2;
            break;

        case MAN_RED1_GREEN2:
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_GREEN);
            if (isButtonPressed(1)) {
                status = MAN_RED1_AMBER2;
                setTimer(0, time_amber * 1000); // qua vang truoc khi doi chieu
            }
            break;

        case MAN_RED1_AMBER2:
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_YELLOW);
            (void)isButtonPressed(1); // bo qua nut bam khi dang den vang
            if (timer_flag[0]) status = MAN_GREEN1_RED2;
            break;

        case MAN_GREEN1_RED2:
            traffic_set(1, LIGHT_GREEN);
            traffic_set(2, LIGHT_RED);
            if (isButtonPressed(1)) {
                status = MAN_AMBER1_RED2;
                setTimer(0, time_amber * 1000);
            }
            break;

        case MAN_AMBER1_RED2:
            traffic_set(1, LIGHT_YELLOW);
            traffic_set(2, LIGHT_RED);
            (void)isButtonPressed(1); // bo qua nut bam khi dang den vang
            if (timer_flag[0]) status = MAN_RED1_GREEN2;
            break;

        default:
            break;
    }

    // nut 0: chuyen tu manual sang tuning
    if (status >= MAN_INIT && status < TUNING_INIT && isButtonPressed(0)) {
        status = TUNING_INIT;
    }
}
