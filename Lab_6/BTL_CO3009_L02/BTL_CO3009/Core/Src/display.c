#include "display.h"
#include "global.h"
#include "lcd.h"
#include <stdio.h>
#include <string.h>

static uint8_t force_update = 0;

// ep cap nhat lai dong 2 khi quay ve tu che do tuning
void display_env_invalidate(void) {
    force_update = 1;
}

// cap nhat nhiet do va do am len dong 2 lcd (chu ky 500ms)
void display_env_task(void) {
    static char last[17] = "";
    char body[24];
    char line[17];

    // dang o tuning thi nhuong dong 2 cho fsm_tuning
    if (status >= TUNING_INIT) {
        force_update = 1;
        return;
    }

    if (env_valid) snprintf(body, sizeof(body), "T:%.1fC  H:%.0f%%", env_temp, env_humi);
    else           snprintf(body, sizeof(body), "DHT20 error");
    snprintf(line, sizeof(line), "%-16.16s", body); // dem du 16 ky tu de ghi de chu cu

    // chi ghi i2c khi noi dung thay doi hoac can ve lai
    if (force_update || strcmp(line, last) != 0) {
        lcd_set_cursor(1, 0);
        lcd_print_str(line);
        strcpy(last, line);
        force_update = 0;
    }
}
