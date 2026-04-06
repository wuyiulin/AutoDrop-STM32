#include <stdbool.h>
#include "lcd2004.h"


extern I2C_HandleTypeDef hi2c1; // 假設你在 CubeMX 啟用了 I2C1

bool LCD_IsFree(void);
void LCD_Clear(void);

void LCD_Clear(void) {
    // 0x01 是 LCD 的 Clear Display 指令
    LCD_SendCommand(0x01);
    
    // 清空螢幕需要較長的處理時間 (至少 1.52ms)
    // 在 RTOS 環境下建議用 osDelay，如果還沒進 RTOS 則用 HAL_Delay
    HAL_Delay(2); 
}

void LCD_Internal_Write(uint8_t data) {
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, &data, 1, 100);
}

void LCD_Write_Nibble_Basic(uint8_t data, uint8_t control) {
    uint8_t high_nibble = data & 0xF0;
    LCD_Internal_Write(high_nibble | control | 0x08 | 0x04); // EN=1
    LCD_Internal_Write(high_nibble | control | 0x08 | 0x00); // EN=0
    HAL_Delay(2); // 初始化時乖乖用 Delay，確保 LCD 轉過來
}

void LCD_Write_Nibble(uint8_t data, uint8_t control) {
    uint8_t high_nibble = data & 0xF0;
    uint8_t byte_en_high = high_nibble | control | 0x08 | 0x04; // Backlight=ON(0x08), EN=1(0x04)
    uint8_t byte_en_low = high_nibble | control | 0x08;        // EN=0
    // uint8_t byte_en_high = high_nibble | control | 0x04; // Backlight=ON(0x08), EN=1(0x04)
    // uint8_t byte_en_low = high_nibble | control;        // EN=0
    uint32_t timeout = 500;
    while(!LCD_IsFree() && timeout--);
    LCD_Internal_Write(byte_en_high);
    HAL_Delay(1);
    LCD_Internal_Write(byte_en_low);
    HAL_Delay(1);
    // while(!LCD_IsFree() && timeout--);
}

void LCD_SendCommand(uint8_t cmd) {
    LCD_Write_Nibble(cmd & 0xF0, 0);    // 傳送高 4 位
    LCD_Write_Nibble((cmd << 4) & 0xF0, 0); // 傳送低 4 位
    // LCD_Write_Nibble_Basic(cmd & 0xF0, 0);
    // LCD_Write_Nibble_Basic((cmd << 4) & 0xF0, 0);
}

void LCD_SendData(uint8_t data) {
    LCD_Write_Nibble(data & 0xF0, 0x01);    // RS=1 代表資料
    LCD_Write_Nibble((data << 4) & 0xF0, 0x01);
}

bool LCD_IsFree(void)
{
    return true;
    uint8_t status_high = 0;
    uint8_t read_cmd_en_high = 0xF0 | 0x00 | 0x02 | 0x04 | 0x08; 
    uint8_t read_cmd_en_low  = 0xF0 | 0x00 | 0x02 | 0x00 | 0x08;
    LCD_Internal_Write(0xF0 | 0x02 | 0x08);
    LCD_Internal_Write(read_cmd_en_high);
    HAL_I2C_Master_Receive(&hi2c1, LCD_ADDR, &status_high, 1, 10);
    LCD_Internal_Write(read_cmd_en_low);
    LCD_Internal_Write(read_cmd_en_high);
    uint8_t dummy;
    HAL_I2C_Master_Receive(&hi2c1, LCD_ADDR, &dummy, 1, 10);
    LCD_Internal_Write(read_cmd_en_low);
    uint8_t reset_to_write = 0x08; 
    LCD_Internal_Write(reset_to_write);
    if ((status_high & 0x80) == 0) {
        return true;  // 沒在忙，你可以送資料了
    } else {
        return false; // 正在忙，請稍後再撥
    }
}

void LCD_Init(void) {
    HAL_Delay(50);
    LCD_SendCommand(0x33); // 初始化序列
    LCD_SendCommand(0x32);
    LCD_SendCommand(0x28); // 4-bit 模式, 2 行 (2004 通用)
    LCD_SendCommand(0x0C); // 顯示開啟, 游標關閉
    LCD_SendCommand(0x01); // 清除螢幕
    HAL_Delay(2);
}

void LCD_SendString(char *str) {
    while (*str) LCD_SendData(*str++);
}

void LCD_SetCursor(uint8_t row, uint8_t col) {
    uint8_t mask = (row == 0) ? 0x80 : (row == 1) ? 0xC0 : (row == 2) ? 0x94 : 0xD4;
    LCD_SendCommand(mask + col);
}