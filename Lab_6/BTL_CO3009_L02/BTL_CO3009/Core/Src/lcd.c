#include "lcd.h"
#include "main.h"
#include <stdio.h>

extern I2C_HandleTypeDef hi2c1;

#define LCD_I2C_TIMEOUT 10 // ms

// gui lenh cho lcd (rs=0, en=1->0, backlight=1), tao xung canh xuong
static HAL_StatusTypeDef lcd_send_cmd(char cmd) {
    char data_u = (cmd & 0xF0);
    char data_l = ((cmd << 4) & 0xF0);
    uint8_t data_t[4] = {
        data_u | 0x0C,
        data_u | 0x08,
        data_l | 0x0C,
        data_l | 0x08
    };
    return HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, data_t, 4, LCD_I2C_TIMEOUT);
}

// gui ky tu cho lcd (rs=1, en=1->0, backlight=1)
static HAL_StatusTypeDef lcd_send_data(char data) {
    char data_u = (data & 0xF0);
    char data_l = ((data << 4) & 0xF0);
    uint8_t data_t[4] = {
        data_u | 0x0D,
        data_u | 0x09,
        data_l | 0x0D,
        data_l | 0x09
    };
    return HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, data_t, 4, LCD_I2C_TIMEOUT);
}

// gui 4 bit cao, dung luc khoi tao 4-bit
static void lcd_write_nibble(char nibble, uint8_t rs) {
    uint8_t data = (nibble & 0xF0) | (rs ? 0x01 : 0x00) | 0x08;
    uint8_t data_t[2] = { data | 0x04, data };
    HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, data_t, 2, LCD_I2C_TIMEOUT);
}

// khoi tao lcd che do 4-bit, 2 dong
void lcd_init(void) {
    HAL_Delay(50);
    lcd_write_nibble(0x30, 0); HAL_Delay(5);
    lcd_write_nibble(0x30, 0); HAL_Delay(1);
    lcd_write_nibble(0x30, 0); HAL_Delay(1);
    lcd_write_nibble(0x20, 0); HAL_Delay(10); // chuyen sang 4-bit

    lcd_send_cmd(0x28); // 4-bit, 2 dong, font 5x8
    HAL_Delay(1);
    lcd_send_cmd(0x08); // tat hien thi
    HAL_Delay(1);
    lcd_send_cmd(0x01); // xoa man hinh
    HAL_Delay(5);
    lcd_send_cmd(0x06); // tang con tro sang phai
    HAL_Delay(1);
    lcd_send_cmd(0x0C); // bat hien thi, tat con tro
    HAL_Delay(5);
}

void lcd_clear(void) {
    lcd_send_cmd(0x01);
    HAL_Delay(2);
}

// dat vi tri con tro (row: 0 hoac 1, col: 0..15)
void lcd_set_cursor(uint8_t row, uint8_t col) {
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_send_cmd(addr);
}

// in chuoi ky tu, gap loi i2c thi dung ngay
void lcd_print_str(const char *str) {
    while (*str) {
        if (lcd_send_data(*str++) != HAL_OK) return;
    }
}

void lcd_print_num(int num) {
    char buf[16];
    snprintf(buf, sizeof(buf), "%d", num);
    lcd_print_str(buf);
}
