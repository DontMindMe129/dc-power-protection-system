/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED_HEARTBEAT_Pin GPIO_PIN_13
#define LED_HEARTBEAT_GPIO_Port GPIOC
#define ADC_V_IN_Pin GPIO_PIN_0
#define ADC_V_IN_GPIO_Port GPIOA
#define ADC_V_LOAD_Pin GPIO_PIN_1
#define ADC_V_LOAD_GPIO_Port GPIOA
#define ADC_I_LOAD_Pin GPIO_PIN_2
#define ADC_I_LOAD_GPIO_Port GPIOA
#define BTN_ON_OFF_Pin GPIO_PIN_3
#define BTN_ON_OFF_GPIO_Port GPIOA
#define BTN_MENU_OK_Pin GPIO_PIN_4
#define BTN_MENU_OK_GPIO_Port GPIOA
#define BTN_UP_Pin GPIO_PIN_5
#define BTN_UP_GPIO_Port GPIOA
#define BTN_DOWN_Pin GPIO_PIN_6
#define BTN_DOWN_GPIO_Port GPIOA
#define OVERCURRENT_FAULT_STATUS_Pin GPIO_PIN_12
#define OVERCURRENT_FAULT_STATUS_GPIO_Port GPIOB
#define OVERCURRENT_FAULT_STATUS_EXTI_IRQn EXTI15_10_IRQn
#define CLEAR_FAULT_REQUEST_Pin GPIO_PIN_13
#define CLEAR_FAULT_REQUEST_GPIO_Port GPIOB
#define POWER_GOOD_MCU_Pin GPIO_PIN_14
#define POWER_GOOD_MCU_GPIO_Port GPIOB
#define POWER_GOOD_MCU_EXTI_IRQn EXTI15_10_IRQn
#define MCU_ENABLE_Pin GPIO_PIN_8
#define MCU_ENABLE_GPIO_Port GPIOA

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
