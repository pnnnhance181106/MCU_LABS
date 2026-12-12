#ifndef INC_COMMAND_PARSER_H_
#define INC_COMMAND_PARSER_H_

#include "main.h"

#define MAX_BUFFER_SIZE 30

// Mã định danh 2 lệnh giao tiếp
#define CMD_NONE 0
#define CMD_RST  1
#define CMD_OK   2

// Các biến dùng chung giữa ngắt UART và 2 FSM
extern volatile uint8_t temp;
extern volatile uint8_t buffer[MAX_BUFFER_SIZE];
extern volatile uint8_t index_buffer;
extern volatile uint8_t buffer_flag;

extern uint8_t command_flag;
extern uint8_t command_data;

void command_parser_fsm(void);

#endif /* INC_COMMAND_PARSER_H_ */
