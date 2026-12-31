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
#include "stm32f4xx_hal.h"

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
#define BTN_USER_OK_Pin GPIO_PIN_0
#define BTN_USER_OK_GPIO_Port GPIOA
#define BUZZ_J1_Pin GPIO_PIN_7
#define BUZZ_J1_GPIO_Port GPIOE
#define BUZZ_J1_EXTI_IRQn EXTI9_5_IRQn
#define BUZZ_J2_Pin GPIO_PIN_8
#define BUZZ_J2_GPIO_Port GPIOE
#define BUZZ_J2_EXTI_IRQn EXTI9_5_IRQn
#define RESP_A_J1_Pin GPIO_PIN_9
#define RESP_A_J1_GPIO_Port GPIOE
#define RESP_B_J1_Pin GPIO_PIN_10
#define RESP_B_J1_GPIO_Port GPIOE
#define LED_BUZZ_J1_Pin GPIO_PIN_11
#define LED_BUZZ_J1_GPIO_Port GPIOE
#define LED_BUZZ_J2_Pin GPIO_PIN_12
#define LED_BUZZ_J2_GPIO_Port GPIOE
#define RESP_C_J1_Pin GPIO_PIN_13
#define RESP_C_J1_GPIO_Port GPIOE
#define RESP_D_J1_Pin GPIO_PIN_14
#define RESP_D_J1_GPIO_Port GPIOE
#define RESP_A_J2_Pin GPIO_PIN_15
#define RESP_A_J2_GPIO_Port GPIOE
#define RESP_B_J2_Pin GPIO_PIN_8
#define RESP_B_J2_GPIO_Port GPIOD
#define RESP_C_J2_Pin GPIO_PIN_9
#define RESP_C_J2_GPIO_Port GPIOD
#define RESP_D_J2_Pin GPIO_PIN_10
#define RESP_D_J2_GPIO_Port GPIOD
#define LED_VERDE_Pin GPIO_PIN_12
#define LED_VERDE_GPIO_Port GPIOD
#define LED_NARANJA_Pin GPIO_PIN_13
#define LED_NARANJA_GPIO_Port GPIOD
#define LED_ROJO_Pin GPIO_PIN_14
#define LED_ROJO_GPIO_Port GPIOD
#define LED_AZUL_Pin GPIO_PIN_15
#define LED_AZUL_GPIO_Port GPIOD

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
