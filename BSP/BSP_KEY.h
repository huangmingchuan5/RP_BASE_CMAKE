#ifndef __BSP_KEY_H
#define __BSP_KEY_H
#include "stm32l4xx_hal.h"
#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

#define KEY_PIN                         GPIO_PIN_0
#define KEY_GPIO_PORT                   GPIOA
#define KEY_GPIO_CLK_ENABLE()           __HAL_RCC_GPIOA_CLK_ENABLE()

#define KEY_ON                          1
#define KEY_OFF                         0

#define KEY_DEBOUCE_TIME                10  //消抖时间 --> 10ms

void Key_GPIO_Config(void);
//扫描按键
uint8_t Key_Scan(GPIO_TypeDef* GPIOx, uint16_t GPIO_PIN);


#endif     /*BSP_KEY.h*/