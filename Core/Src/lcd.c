#include "lcd.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

static void LCD_Write_High_Nibble(uint8_t nibble) {
    uint8_t data = (nibble & 0xF0) | 0x08;
    uint8_t packet[2] = { (uint8_t)(data | 0x04), data };
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, packet, 2, 10);
}

void LCD_Order_Receive(uint8_t val, uint8_t mode) {
    uint8_t high_nibbles = (val & 0xF0) | 0x08 | mode;
    uint8_t low_nibbles  = ((val << 4) & 0xF0) | 0x08 | mode;

    uint8_t data_t[4];
    data_t[0] = high_nibbles | 0x04;
    data_t[1] = high_nibbles;
    data_t[2] = low_nibbles | 0x04;
    data_t[3] = low_nibbles;

    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, data_t, 4, 10);
}

void LCD_Command(uint8_t cmd) {
    LCD_Order_Receive(cmd, 0x00);
}

void LCD_Data(uint8_t data) {
    LCD_Order_Receive(data, 0x01);
}

void LCD_Init(void) {
    HAL_Delay(50);

    LCD_Write_High_Nibble(0x30);
    HAL_Delay(5);
    LCD_Write_High_Nibble(0x30);
    HAL_Delay(1);
    LCD_Write_High_Nibble(0x30);
    HAL_Delay(1);

    LCD_Command(0x02);
    LCD_Command(0x28);
    LCD_Command(0x0C);
    LCD_Command(0x06);
    LCD_Command(0x01);
    HAL_Delay(2);
}

void LCD_Str(const char *str) {
    while (*str) {
        LCD_Data((uint8_t)(*str++));
    }
}

void LCD_Print_Pos(uint8_t row, uint8_t col) {
    uint8_t address = (row == 0) ? (0x80 + col) : (0xC0 + col);
    LCD_Command(address);
}

void LCD_Char_Custom(uint8_t location, const uint8_t *character) {
    location &= 0x07;
    LCD_Command((uint8_t)(0x40 + (location << 3)));
    for (int i = 0; i < 8; i++) {
        LCD_Data(character[i]);
    }
}
