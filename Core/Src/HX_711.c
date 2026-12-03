/*
 * HX_711.c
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
uint8_t ucNewHxDataFlag = 0U;
uint8_t ucStartHxReadFlag = 0U;
uint8_t ucHX711ReadRequestFlag = 0U;
uint8_t ucHX711ReadFlag = 0U;

int32_t iHX711RawVal = 0;
int32_t iHX711ProcessedVal = 0;
int32_t iHX711FilteredVal = 0;

int32_t iHX711FilteredVal_Curr = 0;
int32_t iHX711FilteredVal_Prev = 0;

float fCalculatedTorque = 0.0;
uint8_t ucHX711DispBuff[9];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */
void UX_HX_711_Init(void);
void UX_HX_711_Calib(void);
int32_t UX_HX_711_Read(void);
int32_t ReturnValfromTwosCompl(int32_t iVal);
float calculatedTorque(int32_t iVal);
void DisplayHX711Read(int32_t uiVar);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == HX711_DIN_Pin)
	{
		if(ucNewHxDataFlag == 0)
		{
			ucStartHxReadFlag = 1;
			ucNewHxDataFlag = 1;
		}
	}
}
void UX_HX_711_Init(void)
{

}

void UX_HX_711_Calib(void)
{

}

int32_t UX_HX_711_Read(void)
{
	int32_t uiRetVal = 0x00000000;
	uint8_t ucloop = 0U;
	uint32_t uiHighVal = 0x00000001;
	uint32_t uiLowVal = 0x00000000;
	while(ucStartHxReadFlag!= 1);   //Wait till data is not ready

	for(ucloop = 0; ucloop < BYTECOUNT; ucloop++)
	{
		HAL_GPIO_WritePin(GPIOB, HX711_CLK_Pin,GPIO_PIN_SET);
		asm("nop");
		//asm("nop");
		//read Din
		if(HAL_GPIO_ReadPin(HX711_DIN_GPIO_Port,HX711_DIN_Pin) == GPIO_PIN_RESET)
		{
			uiRetVal = (uiRetVal) | (uiLowVal<<(BYTECOUNT-ucloop));
		}
		else
		{
			uiRetVal = (uiRetVal) | (uiHighVal<<(BYTECOUNT-ucloop));
		}
		asm("nop");
		HAL_GPIO_WritePin(GPIOB, HX711_CLK_Pin,GPIO_PIN_RESET);
		//asm("nop");
		asm("nop");
		asm("nop");
	}

	HAL_GPIO_WritePin(GPIOB, HX711_CLK_Pin,GPIO_PIN_SET);
	asm("nop");
	asm("nop");
	HAL_GPIO_WritePin(GPIOB, HX711_CLK_Pin,GPIO_PIN_RESET);
	asm("nop");
	asm("nop");
	ucNewHxDataFlag = 0;
return uiRetVal;
}

int32_t ReturnValfromTwosCompl(int32_t iVal)
{
	int32_t iValToConvert = iVal;
	iValToConvert = (iValToConvert & 0x00FFFFFF);
	if((iValToConvert & 0x00800000) == 0x00800000)
	{
		iValToConvert = iVal;
		iValToConvert = (iValToConvert & 0x007FFFFF);
		iValToConvert = ~iValToConvert;
		iValToConvert = iValToConvert + 0x00000001;
		iValToConvert = (iValToConvert & 0x007FFFFF);
		iValToConvert = iValToConvert * (-1.0);
	}
	else
	{
		iValToConvert = (iValToConvert & 0x007FFFFF);
	}


	/*iValToConvert = iVal;
	iValToConvert = (iValToConvert & 0x007FFFFF);
	iValToConvert = ~iValToConvert;
	iValToConvert = iValToConvert + 0x00000001;*/
	//iValToConvert = (iValToConvert & 0x007FFFFF);

	return iValToConvert;
}

float calculatedTorque(int32_t iVal)
{
	return iVal;
}

void DisplayHX711Read(int32_t uiVar)
{
	if(uiVar < 0)
	{
		uiVar = uiVar * (-1);
		ucHX711DispBuff[0] = '-';
	}
	else
	{
		ucHX711DispBuff[0] = '+';
	}

/*	ucHX711DispBuff[1] = (uiVar / 10000000)+'0';
	uiVar = uiVar % 10000000;

	ucHX711DispBuff[2] = (uiVar / 1000000)+'0';
	uiVar = uiVar % 1000000;

	ucHX711DispBuff[3] = (uiVar / 100000)+'0';
	uiVar = uiVar % 100000;*/

	ucHX711DispBuff[1] = (uiVar / 10000)+'0';
	uiVar = uiVar % 10000;

	ucHX711DispBuff[2] = (uiVar / 1000)+'0';
	uiVar = uiVar % 1000;

	ucHX711DispBuff[3] = (uiVar / 100)+'0';
	uiVar = uiVar % 100;

	ucHX711DispBuff[4] = (uiVar / 10)+'0';
	uiVar = uiVar % 10;

	ucHX711DispBuff[5] = (uiVar / 1)+'0';
}
/* USER CODE END 0 */

