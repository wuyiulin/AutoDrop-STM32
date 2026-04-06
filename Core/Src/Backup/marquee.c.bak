#include <stdint.h>
#include <string.h>
#include "lcd2004.h"
uint8_t lcd_map[4][20];
uint8_t CWmap[44];
int dir[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}}; // 右, 下, 左, 上


void Generate_LCD_Mapping(void) 
{
    // 定義四行的起始位址 (這是 2004 的硬體規律)
    uint8_t row_offsets[] = {0x00, 0x40, 0x14, 0x54};

    for (int r = 0; r < 4; r++) 
    {
        for (int c = 0; c < 20; c++) 
        {
            // 每一格的位址 = 該行起點 + 偏移量
            lcd_map[r][c] = row_offsets[r] + c;
        }
    }
}

void Generate_CW_Mapping(void)
{
    int r = 0, c = 0, idx = 0;
    memset(CWmap, 0, sizeof(CWmap));
    CWmap[0] = lcd_map[r][c];
    for(int i=1; i<44; i++)
    {
        int newR = r + dir[idx][0];
        int newC = c + dir[idx][1];
        if(newR >= 4 || newR < 0 || newC >= 20 || newC < 0)
        {
            idx = (idx + 1) % 4;
            newR = r + dir[idx][0];
            newC = c + dir[idx][1];
        }
        r = newR;
        c = newC;
        CWmap[i] = lcd_map[r][c];
    }
}


void LCD_Clockwise_Step(const char* str, int head)
{
    int n = strlen(str);
    
    // 1. 計算並抹除「上一個狀態」的尾巴
    // 邏輯：如果現在頭在 head，那上一個狀態的頭是 head-1
    // 上一個狀態的尾巴位置 = (head - 1 + n - 1) % 44
    int clear_idx = (head - 1 + 44) % 44;
    LCD_SendCommand(0x80 | CWmap[clear_idx]);
    LCD_SendData(' '); // 抹除舊殘影

    // 2. 畫出目前的整串字串
    // 這裡我們從車尾往車頭畫，或者從頭往尾畫都可以
    for (int i = 0; i < n; i++) {
        int track_pos = (head + i) % 44;
        
        // 跳轉到對應的 DDRAM 地址並填字
        LCD_SendCommand(0x80 | CWmap[track_pos]);
        LCD_SendData(str[i]);
    }
}