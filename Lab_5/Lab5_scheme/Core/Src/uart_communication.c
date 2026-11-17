#include "uart_communication.h"
#include "command_parser.h"

#define IDLE    0
#define WAIT_OK 1

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

static uint8_t comm_state = IDLE;
static uint32_t ADC_value = 0;
static uint32_t last_send_time = 0;
static uint8_t str_tx[15];

// Hàm đóng gói chuỗi "\r\n!ADC=xxxx#\r\n" trực tiếp (không dùng sprintf để tránh crash Proteus)
static void send_adc_packet(uint32_t val) {
    str_tx[0]  = '\r';
    str_tx[1]  = '\n';
    str_tx[2]  = '!';
    str_tx[3]  = 'A';
    str_tx[4]  = 'D';
    str_tx[5]  = 'C';
    str_tx[6]  = '=';
    str_tx[7]  = '0' + (val / 1000) % 10;
    str_tx[8]  = '0' + (val / 100) % 10;
    str_tx[9]  = '0' + (val / 10) % 10;
    str_tx[10] = '0' + (val % 10);
    str_tx[11] = '#';
    str_tx[12] = '\r';
    str_tx[13] = '\n';

    HAL_UART_Transmit(&huart2, str_tx, 14, 100);
}

void uart_communication_fsm(void) {
    switch (comm_state) {
        case IDLE:
            if (command_flag == 1 && command_data == CMD_RST) {
                command_flag = 0;
                command_data = CMD_NONE;

                ADC_value = HAL_ADC_GetValue(&hadc1);
                send_adc_packet(ADC_value);

                last_send_time = HAL_GetTick();
                comm_state = WAIT_OK;
            }
            break;

        case WAIT_OK:
            if (command_flag == 1) {
                command_flag = 0;
                if (command_data == CMD_OK) {
                    command_data = CMD_NONE;
                    comm_state = IDLE;
                }
            } else if (HAL_GetTick() - last_send_time >= 3000) {
                // Hết 3 giây chưa nhận được !OK# -> gửi lại đúng giá trị ADC cũ
                send_adc_packet(ADC_value);
                last_send_time = HAL_GetTick();
            }
            break;

        default:
            comm_state = IDLE;
            break;
    }
}
