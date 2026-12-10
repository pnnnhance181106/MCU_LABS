#include "button.h"
#include "main.h"

#define NORMAL_STATE  GPIO_PIN_SET
#define PRESSED_STATE GPIO_PIN_RESET

static GPIO_TypeDef* btn_ports[NUM_BUTTONS] = {BTN_1_GPIO_Port, BTN_2_GPIO_Port, BTN_3_GPIO_Port, BTN_4_GPIO_Port};
static uint16_t      btn_pins[NUM_BUTTONS]  = {BTN_1_Pin,       BTN_2_Pin,       BTN_3_Pin,       BTN_4_Pin};

static GPIO_PinState reg0[NUM_BUTTONS] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};
static GPIO_PinState reg1[NUM_BUTTONS] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};
static GPIO_PinState reg2[NUM_BUTTONS] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};
static GPIO_PinState stable_state[NUM_BUTTONS] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};

static uint8_t  flag_pressed[NUM_BUTTONS]      = {0};
static uint8_t  flag_long_pressed[NUM_BUTTONS] = {0};
static uint16_t hold_counter[NUM_BUTTONS]      = {0};

// doc 4 nut moi 10ms, chong doi 3 mau lien tiep (30ms)
void button_reading(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        reg2[i] = reg1[i];
        reg1[i] = reg0[i];
        reg0[i] = HAL_GPIO_ReadPin(btn_ports[i], btn_pins[i]);

        if ((reg0[i] == reg1[i]) && (reg1[i] == reg2[i])) {
            if (stable_state[i] != reg2[i]) {
                stable_state[i] = reg2[i];
                if (stable_state[i] == PRESSED_STATE) {
                    flag_pressed[i] = 1;
                    hold_counter[i] = 100; // giu 1s moi bat dau lap
                }
            } else if (stable_state[i] == PRESSED_STATE) {
                if (hold_counter[i] > 0) {
                    hold_counter[i]--;
                    if (hold_counter[i] == 0) {
                        flag_long_pressed[i] = 1;
                        hold_counter[i] = 20; // lap lai moi 200ms
                    }
                }
            }
        }
    }
}

// tra ve 1 neu nut vua duoc nhan va tu xoa co
uint8_t isButtonPressed(uint8_t index) {
    if (index >= NUM_BUTTONS) return 0;
    if (flag_pressed[index]) {
        flag_pressed[index] = 0;
        return 1;
    }
    return 0;
}

// tra ve 1 neu dang nhan giu va tu xoa co
uint8_t isButtonLongPressed(uint8_t index) {
    if (index >= NUM_BUTTONS) return 0;
    if (flag_long_pressed[index]) {
        flag_long_pressed[index] = 0;
        return 1;
    }
    return 0;
}

// xoa het co nut khi chuyen che do
void button_clear_flags(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        flag_pressed[i] = 0;
        flag_long_pressed[i] = 0;
    }
}
