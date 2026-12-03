/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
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
#include "HX_711.h"
#include "Cluch_Brake_Interface.h"
#include "Encoder_Interface.h"
#include "ESP_BLE.h"
#include "Application.h"
#include "timer_user.h"
#include "uart_user.h"
#include "adc_user.h"

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern ADC_HandleTypeDef hadc1;
extern DMA_HandleTypeDef hdma_adc1;

extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
extern uint8_t ucAdcConvCmpltFlag;
extern uint8_t ucGameAssistModeCplt;
extern uint8_t ucEncCheckPassedFlag;
extern uint8_t ucEncCheckCount;
extern uint8_t ucMilliSecondsCount;
/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */
int16_t updatePidClutch(int16_t pwm_value, int16_t targetValue, int16_t currentValue);             // compute PWM value
uint16_t updatePid(int pwm_value, int targetValue, int currentValue);             // compute PWM value
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED_Pin GPIO_PIN_13
#define LED_GPIO_Port GPIOC
#define HX711_DIN_Pin GPIO_PIN_0
#define HX711_DIN_GPIO_Port GPIOB
#define HX711_DIN_EXTI_IRQn EXTI0_IRQn
#define HX711_CLK_Pin GPIO_PIN_1
#define HX711_CLK_GPIO_Port GPIOB
#define SCR_CW_Pin GPIO_PIN_12
#define SCR_CW_GPIO_Port GPIOB
#define SCR_CCW_Pin GPIO_PIN_15
#define SCR_CCW_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
#define TRUE                 	(1)
#define FALSE               	(0)

#define POSITIVE             	(1)
#define NEGATIVE             	(0)

#define ADC_CH0_RANK			(1)
#define ADC_CH1_RANK			(2)
#define ENC_CHECK_TIMEOUT_CNT	(10)
#define ENC_CHECK_ERR			(0xFF)
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
