/*
 * Cluch_Brake_Interface.c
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
uint8_t ucClutchPwmFlag = 0U;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */
void UX_Cluch_Break_Init(void);
void SetBreakResistance(uint8_t ucResVal);
void SetMotorSpeed(int16_t iSpeed);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void UX_Cluch_Break_Init(void)
{
	htim2.Instance->CCR1 = 0U;
	HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_1);
	ucClutchPwmFlag = 0;
}

void SetBreakResistance(uint8_t ucResVal)
{
//	TIM_OC_InitTypeDef sConfigOC = {0};
#ifdef NEW_MOTOR_DRIVER
	if(ucResVal > 0)
	{
		if(0U == ucClutchPwmFlag )
		{
			htim2.Instance->CCR1 = ucResVal;
			HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);
			ucClutchPwmFlag = 1;
		}
	}
	else if(ucResVal == 0)
	{
		htim2.Instance->CCR1 = 0U;
		HAL_TIM_PWM_Stop(&htim2,TIM_CHANNEL_1);
		ucClutchPwmFlag = 0;
	}
#else
	htim1.Instance->CCR1 = ucResVal;

	if(ucResVal > 0)
	{
		if(ucClutchPwmFlag == 0)
		{
			HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);
			ucClutchPwmFlag = 1;
		}
	}
	else if(ucResVal == 0)
	{
		HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_1);
		ucClutchPwmFlag = 0;
	}
#endif
}


void SetMotorSpeed(int16_t iSpeed)
{
#ifdef COMMENT
	uint8_t ucMotorRotDir = 0U;                              // 0 : Stop
															 //	1 : ClockWise          2: AntiClockWise
	TIM_OC_InitTypeDef sConfigOC = {0};

if(iSpeed < 0)
{
	HAL_GPIO_WritePin(SCR_CW_GPIO_Port, SCR_CW_Pin, GPIO_PIN_RESET);
	HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_1);
	HAL_TIMEx_PWMN_Stop(&htim1,TIM_CHANNEL_1);
	//Anti Clockwise rotation
	iSpeed = iSpeed * (-1);

	sConfigOC.Pulse = iSpeed;
	if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
	{
	Error_Handler();
	}
	if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
	{
	Error_Handler();
	}

	HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_2);
	HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_2);
	HAL_GPIO_WritePin(GPIOB, SCR_CCW_Pin, GPIO_PIN_SET);
	ucMotorRotDir = 2;
}
else if(iSpeed > 0)
{
	HAL_GPIO_WritePin(GPIOB, SCR_CCW_Pin, GPIO_PIN_RESET);
	HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_2);
	HAL_TIMEx_PWMN_Stop(&htim1,TIM_CHANNEL_2);
	//Clockwise Rotation
	iSpeed = iSpeed * (1);

	sConfigOC.Pulse = iSpeed;
	if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
	{
	Error_Handler();
	}
	if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
	{
	Error_Handler();
	}

	HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);
	HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);
	HAL_GPIO_WritePin(SCR_CW_GPIO_Port, SCR_CW_Pin, GPIO_PIN_SET);

	ucMotorRotDir = 1;
}
else if(iSpeed == 0)
{
	//Stop Motor
	sConfigOC.Pulse = 0;
	if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
	{
	Error_Handler();
	}
	if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
	{
	Error_Handler();
	}
	HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_1);
	HAL_TIMEx_PWMN_Stop(&htim1,TIM_CHANNEL_1);
	HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_2);
	HAL_TIMEx_PWMN_Stop(&htim1,TIM_CHANNEL_2);
	HAL_GPIO_WritePin(SCR_CW_GPIO_Port, SCR_CW_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB, SCR_CCW_Pin, GPIO_PIN_RESET);
	ucMotorRotDir = 0;
}
else
{
	//Do Nothing
}

#endif
}

/* USER CODE END 0 */

