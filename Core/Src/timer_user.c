/*
 * timer_user.c
 *
 *  Created on: Dec 20, 2023
 *      Author: Admin
 */


/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/


/* USER CODE BEGIN PV */
uint8_t ucFastProcessFlag = 0U;
uint8_t ucMediProcessFlag = 0U;
uint8_t ucSlowProcessFlag = 0U;
uint8_t ucFpsProcessFlag = 0U;

uint8_t ucMediProcessCount = 0U;
uint8_t ucSlowProcessCount = 0U;
uint8_t ucFpsRateCount = 0U;

uint8_t ucMilliSecondsCount = 0;

uint8_t ucRequiredFpsRate = 5;
uint8_t ucTimer2PwmOnTime  = 0U;
uint8_t ucTimer2PwmOffTime = 0U;
uint8_t ucTimer2TotalCount = 0U;
//static uint8_t ucPWMStateFlag = 0U;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
#if 0
	if(htim-> Instance == TIM2)
	{
		ucTimer2TotalCount++;
		if((ucTimer2TotalCount > ucTimer2PwmOnTime)&&(0U == ucPWMStateFlag))
		{
			HAL_GPIO_WritePin(C_PWM_GPIO_Port, C_PWM_Pin,GPIO_PIN_RESET);
			ucPWMStateFlag = 1;
		}
		else if(255 == ucTimer2TotalCount)
		{
			HAL_GPIO_WritePin(C_PWM_GPIO_Port, C_PWM_Pin,GPIO_PIN_SET);
			ucPWMStateFlag = 0;
			ucTimer2TotalCount = 0;

		}

//		HAL_GPIO_TogglePin(C_PWM_GPIO_Port, C_PWM_Pin); //,GPIO_PIN_RESET);
	}
#endif
	if(htim-> Instance == TIM4)
	{
		ucFastProcessFlag = 1;
		ucFpsRateCount++;
		if(ucFpsRateCount >= ucRequiredFpsRate)
		{
			ucFpsProcessFlag = 1;
			ucFpsRateCount = 0;
		}
		ucMediProcessCount++;

		if(ucMediProcessCount >= 10)
		{
			ucMediProcessCount = 0;
			ucMediProcessFlag = 1;
			ucSlowProcessCount++;
			ucMilliSecondsCount++;
		}
		if(ucSlowProcessCount >= 10)
		{
			ucSlowProcessCount = 0;
			ucSlowProcessFlag = 1;
		}
	}

}
/* USER CODE END 0 */
