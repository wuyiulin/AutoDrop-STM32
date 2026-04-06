#include "button.h"
#include "cmsis_os.h"

BtnEvent Button_Read(GPIO_TypeDef *port, uint16_t pin)
{
  // 按鈕接 GND + pull-up，按下是 LOW
  if (HAL_GPIO_ReadPin(port, pin) == GPIO_PIN_SET) {
    return BTN_NONE;  // 沒按
  }

  // 偵測到按下，開始計時
  uint32_t press_start = HAL_GetTick();

  // 等待放開
  while (HAL_GPIO_ReadPin(port, pin) == GPIO_PIN_RESET) {
    osDelay(10);
  }

  uint32_t duration = HAL_GetTick() - press_start;

  if (duration >= BTN_LONG_PRESS_MS) {
    return BTN_LONG;
  } else {
    return BTN_SHORT;
  }
}