#ifndef BUTTON_H
#define BUTTON_H

#include "main.h"

// 按鈕定義，未來改腳位只需改這裡
#define BTN_SET_PORT    GPIOB
#define BTN_SET_PIN     GPIO_PIN_0

#define BTN_UP_PORT     GPIOB
#define BTN_UP_PIN      GPIO_PIN_1

#define BTN_DOWN_PORT   GPIOB
#define BTN_DOWN_PIN    GPIO_PIN_10

// 長按門檻（ms）
#define BTN_LONG_PRESS_MS   1000

typedef enum {
  BTN_NONE,
  BTN_SHORT,
  BTN_LONG
} BtnEvent;

BtnEvent Button_Read(GPIO_TypeDef *port, uint16_t pin);

#endif