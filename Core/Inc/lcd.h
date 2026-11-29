#ifndef INC_LCD_H_
#define INC_LCD_H_

#include <stdint.h>

#define LCD_I2C_ADDR_7BIT 0x21
#define LCD_ADDR (LCD_I2C_ADDR_7BIT << 1)

void LCD_Init(void);
void LCD_Command(uint8_t cmd);
void LCD_Data(uint8_t data);
void LCD_Str(const char *str);
void LCD_Print_Pos(uint8_t row, uint8_t col);
void LCD_Char_Custom(uint8_t location, const uint8_t *character);

#endif /* INC_LCD_H_ */
