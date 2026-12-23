/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "gpio.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/** Configure pins as
        * Analog
        * Input
        * Output
        * EVENT_OUT
        * EXTI
*/
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  RTC_GPIO_CLK_ENABLE();
  WIFI_GPIO_CLK_ENABLE();
  UNI_GPIO_CLK_ENABLE();

  /* Configure GPIO pin : PB2  3V3_UNI -->  电源开关 */
  GPIO_InitStruct.Pin = UNI_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(UNI_GPIO_PORT, &GPIO_InitStruct);
  HAL_GPIO_WritePin(UNI_GPIO_PORT, UNI_PIN, GPIO_PIN_RESET);     //SET置1表示关闭(DEFAULT)

  /* Configure GPIO pin : PE7  3V3_RTC -->  I2C设备电源开关 */
  GPIO_InitStruct.Pin = RTC_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(RTC_GPIO_PORT, &GPIO_InitStruct);
  HAL_GPIO_WritePin(RTC_GPIO_PORT, RTC_PIN, GPIO_PIN_RESET);

  /* Configure GPIO pin : PE8  3V3_WIFI -->  WIFI电源开关 */
  GPIO_InitStruct.Pin = WIFI_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(WIFI_GPIO_PORT, &GPIO_InitStruct);
  HAL_GPIO_WritePin(WIFI_GPIO_PORT, WIFI_PIN, GPIO_PIN_SET);

}

/* USER CODE BEGIN 2 */

/* USER CODE END 2 */
