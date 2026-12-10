#include "traffic_light.h"
#include "main.h"

// dat mau den cho tuyen 1 hoac 2 (2 bit -> 4 trang thai)
void traffic_set(uint8_t way, TrafficColor_t color) {
    GPIO_PinState bitA = GPIO_PIN_RESET;
    GPIO_PinState bitB = GPIO_PIN_RESET;

    switch (color) {
        case LIGHT_OFF:    bitA = GPIO_PIN_RESET; bitB = GPIO_PIN_RESET; break; // 00: tat
        case LIGHT_YELLOW: bitA = GPIO_PIN_RESET; bitB = GPIO_PIN_SET;   break; // 01: vang
        case LIGHT_GREEN:  bitA = GPIO_PIN_SET;   bitB = GPIO_PIN_RESET; break; // 10: xanh
        case LIGHT_RED:    bitA = GPIO_PIN_SET;   bitB = GPIO_PIN_SET;   break; // 11: do
        default: break;
    }

    if (way == 1) {
        HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, bitA);
        HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, bitB);
    } else if (way == 2) {
        HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, bitA);
        HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, bitB);
    }
}
