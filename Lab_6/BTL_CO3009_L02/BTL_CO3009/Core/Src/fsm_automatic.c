#include "fsm_automatic.h"
#include "global.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include "lcd.h"

// may trang thai che do tu dong
void fsm_automatic_run(void) {
    switch (status) {
        case INIT:
            button_clear_flags();
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_RED);
            lcd_set_cursor(0, 0);
            lcd_print_str("MODE: AUTO      ");
            setTimer(0, 1000); // giu do-do 1s cho an toan
            status = AUTO_ALL_RED;
            break;

        case AUTO_ALL_RED:
            if (timer_flag[0]) {
                status = AUTO_RED1_GREEN2;
                setTimer(0, time_green * 1000);
            }
            break;

        case AUTO_RED1_GREEN2:
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_GREEN);
            if (timer_flag[0]) {
                status = AUTO_RED1_AMBER2;
                setTimer(0, time_amber * 1000);
            }
            break;

        case AUTO_RED1_AMBER2:
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_YELLOW);
            if (timer_flag[0]) {
                status = AUTO_GREEN1_RED2;
                setTimer(0, time_green * 1000);
            }
            break;

        case AUTO_GREEN1_RED2:
            traffic_set(1, LIGHT_GREEN);
            traffic_set(2, LIGHT_RED);
            if (timer_flag[0]) {
                status = AUTO_AMBER1_RED2;
                setTimer(0, time_amber * 1000);
            }
            break;

        case AUTO_AMBER1_RED2:
            traffic_set(1, LIGHT_YELLOW);
            traffic_set(2, LIGHT_RED);
            if (timer_flag[0]) {
                status = AUTO_RED1_GREEN2;
                setTimer(0, time_green * 1000);
            }
            break;

        default:
            break;
    }

    // nut 0: chuyen tu auto sang manual
    if (status < MAN_INIT && status != INIT && isButtonPressed(0)) {
        button_clear_flags();
        status = MAN_INIT;
    }
}
