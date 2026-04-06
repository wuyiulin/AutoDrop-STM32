#ifndef __LCD2004_H
#define __LCD2004_H

#include "stm32f1xx_hal.h"

// 根據你的 PCF8574 跳線設定，通常是 0x27 或 0x3F (左移一位變成 0x4E 或 0x7E)
#define LCD_ADDR (0x27 << 1) 

void LCD_Init(void);
void LCD_SendCommand(uint8_t cmd);
void LCD_SendData(uint8_t data);
void LCD_SendString(char *str);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_Clear(void);

#endif