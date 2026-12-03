/*
 * adc_user.c
 *
 *  Created on: Dec 22, 2023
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
uint16_t uiAdcReadBuffer[ADC_BUFF];
uint16_t uiAdcCh0Buffer[ADC_BUFF/2];
uint16_t uiAdcCh1Buffer[ADC_BUFF/2];
uint8_t ucAdcConvCmpltFlag = 0U;
uint16_t uiAdcCh0Reading = 0U;
uint16_t uiAdcCh1Reading = 0U;
uint16_t uiAdcCh0MilliVolts = 0U;
uint16_t uiAdcCh1MilliVolts = 0U;
uint8_t ucReadADCRequestFlag = 0U;
uint8_t ucDisplayBuff[10];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */
void ReadAdcDMA(void);
void FilterAdcRead(void);
void SortAdcReadBuffer(void);
void AdcRoutine(void);
void ConvertAdcCountToVolt(void);
void DisplayADCRead(int32_t uiVar);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
	ucAdcConvCmpltFlag = 1;
}


void ReadAdcDMA(void)
{
	ucAdcConvCmpltFlag = 0;
	HAL_ADC_Start_DMA(&hadc1,(uint32_t*)(&uiAdcReadBuffer[0]),ADC_BUFF);
	while(ucAdcConvCmpltFlag!=1);
	HAL_ADC_Stop_DMA(&hadc1);
}

void SortAdcReadBuffer(void)
{
	uint8_t ucLoop = 0U;
	uint8_t ucCh0ArrayIndex = 0U;
	uint8_t ucCh1ArrayIndex = 0U;

	while(ucLoop < ADC_BUFF){
		if(ucLoop % ADC_CH1_RANK == 0U){
			uiAdcCh0Buffer[ucCh0ArrayIndex] = uiAdcReadBuffer[ucLoop];
			ucCh0ArrayIndex++;
		}else{
			uiAdcCh1Buffer[ucCh1ArrayIndex] = uiAdcReadBuffer[ucLoop];
			ucCh1ArrayIndex++;
		}
		ucLoop++;
	}

}


void FilterAdcRead(void)
{

#ifdef ADC_CH0
	uiAdcCh0Reading = 0;
	for (int i = 0; i < ADC_BUFF/2; i++)
	{
		uiAdcCh0Reading = uiAdcCh0Reading + uiAdcCh0Buffer[i];
	}
	uiAdcCh0Reading = (uint16_t)(uiAdcCh0Reading / ((ADC_BUFF/2)));
#ifdef DEBUG_N_ADC
	DisplayADCRead(uiAdcCh0Reading);
	HAL_UART_Transmit(&huart1,"ADC:",4,100);
	HAL_UART_Transmit(&huart1,&ucDisplayBuff,4,100);
	HAL_UART_Transmit(&huart1,"\r\n",4,100);
#endif
#endif

#ifdef ADC_CH1
	uiAdcCh1Reading = 1;
	for (int i = 0; i < ADC_BUFF/2; i++)
	{
		uiAdcCh1Reading = uiAdcCh1Reading + uiAdcCh1Buffer[i];
	}
	uiAdcCh1Reading = (uint16_t)(uiAdcCh1Reading / ((ADC_BUFF/2)));
#ifdef DEBUG_N_ADC
	DisplayADCRead(uiAdcCh1Reading);
	HAL_UART_Transmit(&huart1,"ADC:",4,100);
	HAL_UART_Transmit(&huart1,&ucDisplayBuff,4,100);
	HAL_UART_Transmit(&huart1,"\r\n",4,100);
#endif
#endif
}

void ConvertAdcCountToVolt(void)
{
	uiAdcCh0MilliVolts = uiAdcCh0Reading * ADC_VOLT_FACT;
//	uiAdcCh0MilliVolts = uiAdcCh0MilliVolts * 1.54545;

	uiAdcCh1MilliVolts = uiAdcCh1Reading * ADC_VOLT_FACT;
}

void AdcRoutine(void)
{
	ReadAdcDMA();
	SortAdcReadBuffer();
	FilterAdcRead();
	ConvertAdcCountToVolt();
	ConvertMvToCurrent();
#ifdef DEBUG_UART
	DisplayADCRead((uint16_t)(fMotorCurrentVal*100));
	HAL_UART_Transmit(&huart1,"CUR:",4,100);
	HAL_UART_Transmit(&huart1,&ucDisplayBuff,4,100);
	HAL_UART_Transmit(&huart1,"\r\n",4,100);
#endif
}



void DisplayADCRead(int32_t uiVar)
{
	if(uiVar < 0)
	{
		uiVar = uiVar * (-1);
		ucDisplayBuff[0] = '-';
	}
	else
	{
		ucDisplayBuff[0] = ' ';
	}
	ucDisplayBuff[1] = (uiVar / 100000000)+'0';
	uiVar = uiVar % 100000000;


	ucDisplayBuff[2] = (uiVar / 10000000)+'0';
	uiVar = uiVar % 10000000;


	ucDisplayBuff[3] = (uiVar / 1000000)+'0';
	uiVar = uiVar % 1000000;


	ucDisplayBuff[4] = (uiVar / 100000)+'0';
	uiVar = uiVar % 100000;


	ucDisplayBuff[5] = (uiVar / 10000)+'0';
	uiVar = uiVar % 10000;


	ucDisplayBuff[6] = (uiVar / 1000)+'0';
	uiVar = uiVar % 1000;

	ucDisplayBuff[7] = (uiVar / 100)+'0';
	uiVar = uiVar % 100;

	ucDisplayBuff[8] = (uiVar / 10)+'0';
	uiVar = uiVar % 10;

	ucDisplayBuff[9] = (uiVar / 1)+'0';
}
/* USER CODE END 0 */
