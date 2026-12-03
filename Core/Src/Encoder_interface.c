/*
 * Encoder_interface.c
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
volatile int32_t uiCounter = 0;
uint8_t ucReadEncoderRequestFlag = 0U;
uint16_t uiLowRange = 500;
uint16_t uiHighRange = 500;
uint8_t ucPwmRunningFlag = 0U;
int16_t ucCount=0;
TIM_OC_InitTypeDef sConfigOC = {0};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */
void UX_Encoder_Init(void);
int32_t Read_Encoder_count(void);
void SetEncoderOffset(void);
int16_t GetEncoderPositionInDegrees(void);
void DriveMotor(int16_t iCount);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

#ifdef CAP_INT
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	uiCounter = ((TIM3->CNT));
}
#endif

void UX_Encoder_Init(void)
{
	TIM3->CNT = ENCODER_OFFSET;
	uiCounter = ENCODER_OFFSET;
}

int32_t Read_Encoder_count(void)
{
	return(TIM3->CNT);
}

void SetEncoderOffset(void)
{
	UX_Encoder_Init();
	//uiCounter = ENCODER_OFFSET;
}

int16_t GetEncoderPositionInDegrees(void)
{
	float fVal = 0;
	int16_t uiVal = 0;
	fVal = (float)((0.18)*((int32_t)(uiCounter - ENCODER_OFFSET))); //100ppr encoder 5:1 17/06
//		fVal = (float)((0.035)*((int32_t)(uiCounter - ENCODER_OFFSET))); //512ppr encoder 5:1
//	fVal = (float)((0.09)*((int32_t)(uiCounter - ENCODER_OFFSET)));
	iEncoderValueInPrecisionCurr = (int32_t)(fVal*10);
	uiVal = (int16_t)(fVal);
	uiVal = uiVal + 500;
	return uiVal;
}

void DriveMotor(int16_t iCount)
{

#ifdef NEW_MOTOR_DRIVER

	if(iCount < 0)
	{
		iCount = iCount* (-1);
		htim1.Instance->CCR1 = iCount;


		if(ucPwmRunningFlag == 0)
		{
			HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_2);
			HAL_TIMEx_PWMN_Stop(&htim1,TIM_CHANNEL_2);
			HAL_GPIO_WritePin(SCR_CW_GPIO_Port, SCR_CW_Pin,GPIO_PIN_RESET);

			HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);
			HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);
			HAL_GPIO_WritePin(GPIOB,SCR_CCW_Pin,GPIO_PIN_SET);

			ucPwmRunningFlag = 1;
		}
	}

	else if(iCount > 0)
	{
		htim1.Instance->CCR2 = iCount;

		if(ucPwmRunningFlag == 0)
		{
			HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_1);
			HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_1);
			HAL_GPIO_WritePin(GPIOB,SCR_CCW_Pin,GPIO_PIN_RESET);

			HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_2);
			HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_2);
			HAL_GPIO_WritePin(SCR_CW_GPIO_Port, SCR_CW_Pin,GPIO_PIN_SET);
			ucPwmRunningFlag = 1;
		}
	}

	else if(iCount == 0)
	{
		htim1.Instance->CCR1 = iCount;
		HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_1);
		HAL_TIMEx_PWMN_Stop(&htim1,TIM_CHANNEL_1);
		HAL_GPIO_WritePin(GPIOB,SCR_CCW_Pin,GPIO_PIN_RESET);

		htim1.Instance->CCR2 = iCount;
		HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_2);
		HAL_TIMEx_PWMN_Stop(&htim1,TIM_CHANNEL_2);
		HAL_GPIO_WritePin(SCR_CW_GPIO_Port, SCR_CW_Pin,GPIO_PIN_RESET);

		ucPwmRunningFlag = 0;
	}
#else
	if(iCount < 0)
	{
		HAL_GPIO_WritePin(GPIOB,SCR_CCW_Pin,GPIO_PIN_SET);
		iCount = iCount* (-1);
		htim1.Instance->CCR2 = iCount;
		if(ucPwmRunningFlag == 0)
		{
			HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_2);
			ucPwmRunningFlag = 1;
		}

	}
	else if(iCount > 0)
	{
		HAL_GPIO_WritePin(GPIOB,SCR_CCW_Pin,GPIO_PIN_RESET);
		htim1.Instance->CCR2 = iCount;
		if(ucPwmRunningFlag == 0)
		{
			HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_2);
			ucPwmRunningFlag = 1;
		}
	}
	else if(iCount == 0)
	{
		htim1.Instance->CCR2 = iCount;
		HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_2);
		ucPwmRunningFlag = 0;
	}
#endif
}
/* USER CODE END 0 */
