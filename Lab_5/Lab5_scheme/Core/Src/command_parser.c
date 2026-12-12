#include "command_parser.h"
#include <string.h>

#define WAIT_START 0
#define READ_CMD   1

volatile uint8_t temp = 0;
volatile uint8_t buffer[MAX_BUFFER_SIZE];
volatile uint8_t index_buffer = 0;
uint8_t index_buffer_read = 0;
volatile uint8_t buffer_flag = 0;

uint8_t command_flag = 0;
uint8_t command_data = CMD_NONE;

static uint8_t parser_state = WAIT_START;
static char cmd_str[10];
static uint8_t cmd_index = 0;

void command_parser_fsm(void) {
    // Đọc hết các ký tự mới trong ring buffer cho đến khi bắt kịp index_buffer
    while (index_buffer_read != index_buffer) {
        uint8_t c = buffer[index_buffer_read++];
        if (index_buffer_read == MAX_BUFFER_SIZE) {
            index_buffer_read = 0;
        }

        switch (parser_state) {
            case WAIT_START:
                if (c == '!') {
                    cmd_index = 0;
                    parser_state = READ_CMD;
                }
                break;

            case READ_CMD:
                if (c == '!') {
                    // Gặp lại dấu '!' mới -> reset gói tin để bắt đầu lại
                    cmd_index = 0;
                } else if (c == '#') {
                    cmd_str[cmd_index] = '\0';
                    parser_state = WAIT_START;
                    if (strcmp(cmd_str, "RST") == 0) {
                        command_flag = 1;
                        command_data = CMD_RST;
                        if (index_buffer_read != index_buffer) buffer_flag = 1;
                        return;
                    } else if (strcmp(cmd_str, "OK") == 0) {
                        command_flag = 1;
                        command_data = CMD_OK;
                        if (index_buffer_read != index_buffer) buffer_flag = 1;
                        return;
                    }
                } else {
                    if (cmd_index < 9) {
                        cmd_str[cmd_index++] = c;
                    } else {
                        // Vượt quá độ dài hợp lệ -> hủy gói và chờ lại từ đầu
                        parser_state = WAIT_START;
                    }
                }
                break;

            default:
                parser_state = WAIT_START;
                break;
        }
    }
}
