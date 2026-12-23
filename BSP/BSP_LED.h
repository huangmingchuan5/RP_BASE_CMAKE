#ifndef __BSP_LED_H
#define __BSP_LED_H
#include "main.h"
#include "stm32l4xx_hal.h"

#define LED_GPIO_PORT               GPIOA
#define LED_PIN                     GPIO_PIN_2
#define LED_GPIO_CLK_ENABLE()       __HAL_RCC_GPIOA_CLK_ENABLE()

#define ON                          GPIO_PIN_RESET
#define OFF                         GPIO_PIN_SET

#define digitalHi(p,i)              {p->BSRR = i;}
#define digitalLo(p,i)              {p->BSRR = (i << 16);}
#define digitalToggle(p,i)          {p->ODR ^= i;}


#define LED_TOGGLE                  digitalToggle(LED_GPIO_PORT,LED_PIN)
#define LED_ON                      digitalLo(LED_GPIO_PORT,LED_PIN)        //低电平打开LED
#define LED_OFF                     digitalHi(LED_GPIO_PORT,LED_PIN)        //高电平关闭


void LED_GPIO_Config(void);


#endif     /* BSP_LED.h */