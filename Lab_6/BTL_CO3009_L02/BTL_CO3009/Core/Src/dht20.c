#include "dht20.h"
#include "global.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;
static uint8_t measure_phase = 0;

// kiem tra trang thai va khoi tao dht20 sau cap nguon
void dht20_init(void) {
    uint8_t st = 0;
    HAL_Delay(100);
    HAL_I2C_Mem_Read(&hi2c1, DHT20_I2C_ADDR, 0x71, I2C_MEMADD_SIZE_8BIT, &st, 1, 20);
    if ((st & 0x18) != 0x18) {
        uint8_t init_cmd[3] = {0xBE, 0x08, 0x00};
        HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, init_cmd, 3, 20);
        HAL_Delay(10);
    }
}

// doc dht20 theo 2 pha (moi pha 500ms) de khong dung HAL_Delay trong task
void dht20_update_task(void) {
    if (measure_phase == 0) {
        // pha 0: gui lenh bat dau do
        uint8_t trigger_cmd[3] = {0xAC, 0x33, 0x00};
        if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, trigger_cmd, 3, 20) == HAL_OK) {
            measure_phase = 1;
        } else {
            env_valid = 0;
        }
    } else {
        // pha 1: doc 7 byte ket qua sau 500ms (>80ms)
        uint8_t rx_buf[7] = {0};
        if (HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, rx_buf, 7, 20) == HAL_OK) {
            if ((rx_buf[0] & 0x80) == 0) { // bit 7 = 0 la da do xong
                uint32_t raw_humi = ((uint32_t)rx_buf[1] << 12) | ((uint32_t)rx_buf[2] << 4) | (rx_buf[3] >> 4);
                uint32_t raw_temp = (((uint32_t)rx_buf[3] & 0x0F) << 16) | ((uint32_t)rx_buf[4] << 8) | rx_buf[5];
                env_humi = (raw_humi * 100.0f) / 1048576.0f;
                env_temp = ((raw_temp * 200.0f) / 1048576.0f) - 50.0f;
                env_valid = 1;
            }
        } else {
            env_valid = 0;
        }
        measure_phase = 0;
    }
}
