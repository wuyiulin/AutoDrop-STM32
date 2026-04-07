/* USER CODE BEGIN Header */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "button.h"
#include "lcd2004.h"
#include "adc.h"
#include "iwdg.h"
#include <stdio.h>

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
typedef enum {
  STATE_MAIN,
  STATE_SETTING
} AppState;
static AppState state = STATE_MAIN;
static uint8_t target_humidity = 60;
static uint8_t current_humidity = 55; 
static uint8_t pumpWorkTime = 10;
/* USER CODE END Variables */

osThreadId_t defaultTaskHandle;
osThreadId_t displayTaskHandle;
osThreadId_t buttonTaskHandle;

const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
const osThreadAttr_t displayTask_attributes = {
  .name = "displayTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
const osThreadAttr_t buttonTask_attributes = {
  .name = "buttonTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
osThreadId_t sensorTaskHandle;
const osThreadAttr_t sensorTask_attributes = {
  .name = "sensorTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

void StartDefaultTask(void *argument);
void DisplayTask(void *argument);
void ButtonTask(void *argument);
void SensorTask(void *argument);
void MX_FREERTOS_Init(void);

void MX_FREERTOS_Init(void) {
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);
  displayTaskHandle = osThreadNew(DisplayTask,      NULL, &displayTask_attributes);
  buttonTaskHandle  = osThreadNew(ButtonTask,       NULL, &buttonTask_attributes);
  sensorTaskHandle = osThreadNew(SensorTask, NULL, &sensorTask_attributes);

}

void StartDefaultTask(void *argument)
{
  for(;;) osDelay(1000);
}

void DisplayTask(void *argument)
{
  char buf[21];
  AppState last_state = STATE_MAIN;
  LCD_Init();
  osDelay(500);
  LCD_Clear();
  for(;;)
  {
    if (state != last_state) {
      LCD_Clear();
      last_state = state;
    }
    if (state == STATE_MAIN) {
      LCD_SetCursor(0, 0);
      LCD_SendString("Current Humidity:");
      snprintf(buf, sizeof(buf), "%d%%  ", current_humidity);
      LCD_SetCursor(1, 0);
      LCD_SendString(buf);
    } else {
      LCD_SetCursor(0, 0);
      LCD_SendString("Set Humidity:   ");
      snprintf(buf, sizeof(buf), "%d%%  ", target_humidity);
      LCD_SetCursor(1, 0);
      LCD_SendString(buf);
    }
    HAL_IWDG_Refresh(&hiwdg);
    osDelay(200);
  }
}

void ButtonTask(void *argument)
{
  for(;;)
  {
    BtnEvent set = Button_Read(BTN_SET_PORT, BTN_SET_PIN);
    BtnEvent up  = Button_Read(BTN_UP_PORT,  BTN_UP_PIN);
    BtnEvent dn  = Button_Read(BTN_DOWN_PORT, BTN_DOWN_PIN);

    if (state == STATE_MAIN) {
      if (set == BTN_LONG) state = STATE_SETTING;
    } else {
      if (up  == BTN_SHORT && target_humidity < 100) target_humidity++;
      if (dn  == BTN_SHORT && target_humidity > 0)   target_humidity--;
      if (set == BTN_SHORT) state = STATE_MAIN;
    }
    HAL_IWDG_Refresh(&hiwdg);
    osDelay(50);
  }
}

void SensorTask(void *argument)
{
  for(;;)
  {
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, 100);
    uint32_t raw = HAL_ADC_GetValue(&hadc1);
    HAL_ADC_Stop(&hadc1);
    
    // STM32F103 ADC 是 12-bit，範圍 0-4095
    // 電阻式 100 是 Open, 0 是 short -> 換算成 0 - 100% 濕度
    current_humidity = (uint8_t)(100 - (raw * 100) / 4095);
    
    // 連續三次低於目標濕度就觸發幫浦
    static uint8_t low_count = 0;
    if (current_humidity < target_humidity) 
    {
      low_count++;
      if (low_count >= 3) 
      {
        low_count = 0;
        // 開馬達 10 秒
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);
        for(int i = 0; i < pumpWorkTime; i++) 
        {
          HAL_IWDG_Refresh(&hiwdg);
          osDelay(1000);
        }
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);
      }
    } else {
      low_count = 0;  // 濕度正常就重置計數
    }
    HAL_IWDG_Refresh(&hiwdg);
    osDelay(1000);
  }
}

/* USER CODE BEGIN Application */
void vPortSetupTimerInterrupt(void)
{
  SysTick->LOAD = (SystemCoreClock / configTICK_RATE_HZ) - 1UL;
  NVIC_SetPriority(SysTick_IRQn, configKERNEL_INTERRUPT_PRIORITY >> (8 - __NVIC_PRIO_BITS));
  SysTick->VAL = 0UL;
  SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk;
}
/* USER CODE END Application */