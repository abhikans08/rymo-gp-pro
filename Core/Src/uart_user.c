/*
 * uart_user.c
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
uint8_t ucUart2RxData = 0U;
uint8_t ucUart2RxBuff[BUFF_SIZE];
uint8_t ucUart2RxIntFlag = 0U;
uint8_t ucUart2RxByteCout = 0U;
uint8_t ucNewLine[2] = {0x0A,0x0D};

uint8_t ucconversionBuff[3];
uint8_t ucBLESPPSendDataCommand[]="AT+BLESPP\r\n";

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */
uint8_t AckApplicationCmd(void);
void SendVersionInfo(void);
uint16_t GetDataByte(uint8_t ucBytenum);
void SendModeInfo(uint8_t ucModeNum);
void IntToAscii(int16_t uiIntToConvert);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART2){
		if(ucUart2RxData != EOC){
			ucUart2RxBuff[ucUart2RxByteCout] = ucUart2RxData;
			if((ucUart2RxByteCout == 0)&&(ucUart2RxBuff[ucUart2RxByteCout] != SOC)){
				ucUart2RxByteCout = 0;
			}else{
#ifdef DEBUG_UART1_N
					HAL_UART_Transmit(&huart1,&ucUart2RxBuff[ucUart2RxByteCout],1,100);
#endif

					//UART_Write(rx_buff[ui_byteCount]);
					ucUart2RxByteCout++;
			}
		}else{
			ucUart2RxIntFlag = 1;
			ucUart2RxByteCout = 0;
#ifdef DEBUG_UART1_N
				HAL_UART_Transmit(&huart1,"\r\n",2,100);
				HAL_UART_Transmit(&huart1,&ucUart2RxBuff[0],ucUart2RxByteCout,100);
				HAL_UART_Transmit(&huart1,"\r\n",2,100);


				//HAL_UART_Transmit(&huart1,"NO. Of Bytes:",13,100);

				//HAL_UART_Transmit(&huart1,"\r\nEOS RECEIVED\r\n",16,100);
#endif
		}
		HAL_UART_Receive_IT(&huart2,&ucUart2RxData,1);	  //Receive Single Byte
	}
}


uint8_t AckApplicationCmd(void)
{

//uint8_t ucFnCodeReturnVal = 0U;
	//HAL_UART_Transmit(&huart1,"ucUart2RxIntFlag = 1\r\n",22,100);

/*HAL_UART_Transmit(&huart1,"ACK:",4,100);	  //Send Function Code as Ack
HAL_UART_Transmit(&huart1,&(ucUart2RxBuff[FN_CODE_BYTENUM]),1,100);	  //Send Function Code as Ack
HAL_UART_Transmit(&huart1,"\r\n",2,100);*/
#ifdef BLE_AT
	HAL_UART_Transmit(&huart2,"AT+BLEGATTSNTFY=0,1,6,3\r\n",25,100);    					//Start ADV
	HAL_Delay(2);
	HAL_UART_Transmit(&huart2,&(ucUart2RxBuff[FN_CODE_BYTENUM]),1,100);	  	//Send Function Code as Ack
	HAL_UART_Transmit(&huart2,"\r\n",2,100);
#else
	HAL_UART_Transmit(&huart2,&(ucUart2RxBuff[FN_CODE_BYTENUM]),1,100);	  	//Send Function Code as Ack
	HAL_UART_Transmit(&huart2,(uint8_t *)"\r\n",2,100);

#endif
/*
HAL_UART_Transmit(&huart2,"AT+BLESPP\r\n",11,100);    					//Start ADV
HAL_Delay(2);
HAL_UART_Transmit(&huart2,&(ucUart2RxBuff[FN_CODE_BYTENUM]),1,100);	  	//Send Function Code as Ack
HAL_UART_Transmit(&huart2,"\r\n",2,100);	                         	//
HAL_Delay(20);
HAL_UART_Transmit(&huart2,"+++",3,100);	                          		//
HAL_Delay(2);
*/
return (ucUart2RxBuff[FN_CODE_BYTENUM]);

}


void SendVersionInfo(void)
{
	IntToAscii(ucVerInfo);//Send Version Information
	HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 				//iEncoderPositionCurr
	HAL_UART_Transmit(&huart2,(uint8_t *)"#\r\n",3,100);

}

void EncoderCal(uint8_t ucByteNum) {
	if (ucByteNum == 1) {
		IntToAscii(100); //Send Version Information
		HAL_UART_Transmit(&huart2, &ucconversionBuff[0], 3, 100); //iEncoderPositionCurr
		HAL_UART_Transmit(&huart2, (uint8_t*) "H\r\n", 3, 100);
	} else {
		IntToAscii(200); //Send Version Information
		HAL_UART_Transmit(&huart2, &ucconversionBuff[0], 3, 100); //iEncoderPositionCurr
		HAL_UART_Transmit(&huart2, (uint8_t*) "H\r\n", 3, 100);
	}
}

uint16_t GetDataByte(uint8_t ucByteNum)
{
	uint16_t uiReturnVal = 0;
	if(ucByteNum == 1)
		{

		uiReturnVal = uiReturnVal + (int)((100) *(ucUart2RxBuff[3]-'0'));
		uiReturnVal = uiReturnVal + (int)((10) *(ucUart2RxBuff[4]-'0'));
		uiReturnVal = uiReturnVal + (int)((1) *(ucUart2RxBuff[5]-'0'));

		}
		else if(ucByteNum == 2)
		{
		uiReturnVal = uiReturnVal + (int)((100) *(ucUart2RxBuff[6]-'0'));
		uiReturnVal = uiReturnVal + (int)((10) *(ucUart2RxBuff[7]-'0'));
		uiReturnVal = uiReturnVal + (int)((1) *(ucUart2RxBuff[8]-'0'));

		}
		return uiReturnVal;
}

void SendModeInfo(uint8_t ucModeNum)
{
	int16_t uiUartParam = 0U;
#ifdef BLE_AT
	HAL_UART_Transmit(&huart2,"AT+BLEGATTSNTFY=0,1,6,34\r\n",26,100);    					//Start ADV
	HAL_Delay(2);
#endif
	HAL_UART_Transmit(&huart2,(uint8_t *)"{",1,100);
	switch(ucModeNum)
	{
	case 0:
/*
		IntToAscii(uiCounter);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);
		IntToAscii(iEncoderPositionCurr);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);*/
		//send_uart(7,current_pos_deg,(strength+offset),(dynamic_res_pwm+offset),(calculated_speed*10+offset),(rep_count+offset),(offset),(offset));

		uiUartParam = iEncoderPositionCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 				//iEncoderPositionCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iStrength;
		DisplayHX711Read(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
//		IntToAscii(uiUartParam);
//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 				//iStrength
 		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = ucDynamicResistancePwmVal+ uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 				//ucDynamicResistancePwmVal
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iEncoderSpeedCurr + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 				//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiRepCount + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 				//uiRepCount
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 				//READ_OFFSET
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);				//READ_OFFSET

		break;
	case 1:
		//send_uart(7,current_pos_deg,(strength+offset),(assessment_pwm+offset),(calculated_speed*10+offset),(rep_count+offset),(offset),(offset));
		uiUartParam = iEncoderPositionCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 				//iEncoderPositionCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iStrength;
		DisplayHX711Read(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
//		IntToAscii(uiUartParam);
//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  				//iStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = ucAssessmentPwm+ uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  				//ucAssessmentPwm
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iEncoderSpeedCurr + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  				//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiRepCount + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  				//uiRepCount
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  				//READ_OFFSET
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 				//READ_OFFSET

		break;
	case 2:
		//send_uart(7,current_pos_deg,(strength+offset),(dynamic_res_pwm+offset),(calculated_speed*10+offset),(rep_count+offset),(temp_strength+offset),(motor_pwm+offset));
		uiUartParam = iEncoderPositionCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//iEncoderPositionCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iStrength;
		DisplayHX711Read(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
//		IntToAscii(uiUartParam);
//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = ucDynamicResistancePWM+ uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//ucDynamicResistancePWM
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iEncoderSpeedCurr + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiRepCount + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiRepCount
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = TempStrength + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//TempStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiMotorPWM + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//uiMotorPWM

		break;
	case 3:
		//send_uart(7,current_pos_deg,(strength+offset),(clutch_pwm+offset),(calculated_speed*10+offset),(rep_count+offset),(offset),(offset));
		uiUartParam = iEncoderPositionCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderPositionCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iStrength;
		DisplayHX711Read(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
//		IntToAscii(uiUartParam);
//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = ucCluctchPWM+ uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//ucCluctchPWM
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iEncoderSpeedCurr + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiRepCount + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiRepCount
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//Offset
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//Offset

		break;
	case 4:

		break;
	case 5:
		//send_uart(7,current_pos_deg,(strength+offset),(clutch_pwm+offset),(calculated_speed*10+offset),(offset),(offset),(offset));
		uiUartParam = iEncoderPositionCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderPositionCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iStrength;
		DisplayHX711Read(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
//		IntToAscii(uiUartParam);
//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = ucCluctchPWM+ uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//ucCluctchPWM
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iEncoderSpeedCurr + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//Offset
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//Offset
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//Offset

		break;
		/*
	case 6:

		//send_uart(7,current_pos_deg,(strength+offset),(clutch_pwm+offset),((int)(acs_current*100)),((int)(clu_current*100)),((int)(hx_current*1000)),((int)(enc_current*1000)));
		uiUartParam = iEncoderPositionCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderPositionCurr
		HAL_UART_Transmit(&huart2,",",1,100);

		uiUartParam = iStrength;
		DisplayHX711Read(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
//		IntToAscii(uiUartParam);
//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iStrength
		HAL_UART_Transmit(&huart2,",",1,100);

		uiUartParam = ucCluctchPWM+ uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//ucCluctchPWM
		HAL_UART_Transmit(&huart2,",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart2,",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiRepCount
		HAL_UART_Transmit(&huart2,",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//TempStrength
		HAL_UART_Transmit(&huart2,",",1,100);

		uiUartParam =  uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//uiMotorPWM

		break;*/
	case 6:
	case 7:

		//send_uart(7,current_pos_deg,(strength+offset),(clutch_pwm+offset),(calculated_speed*10+offset),(rep_count+offset),(temp_strength+offset),(motor_pwm+offset));
		uiUartParam = iEncoderPositionCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderPositionCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iStrength;
		DisplayHX711Read(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
//		IntToAscii(uiUartParam);
//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = ucCluctchPWM+ uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//ucCluctchPWM
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iEncoderSpeedCurr + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);
#ifdef DEBUG_UART1
		HAL_UART_Transmit(&huart1,(uint8_t *)"EncoderSpeed : ",15,100);
		HAL_UART_Transmit(&huart1,&ucconversionBuff[0],3,100);  					//TempStrength
		HAL_UART_Transmit(&huart1,(uint8_t *)"\r\n",2,100);
#endif

		uiUartParam = uiRepCount + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiRepCount
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = TempStrength + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//TempStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);
#ifdef DEBUG_UART1_N
		HAL_UART_Transmit(&huart1,"TempStrength : ",15,100);
		HAL_UART_Transmit(&huart1,&ucconversionBuff[0],3,100);  					//TempStrength
		HAL_UART_Transmit(&huart1,"\r\n",2,100);
#endif
		uiUartParam = uiMotorPWM + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//uiMotorPWM

		break;
	case 8:
		//send_uart(7,current_pos_deg,(strength+offset),(clutch_pwm+offset),(calculated_speed*10+offset),offset,offset, offset);
		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderPositionCurr
		//HAL_UART_Transmit(&huart1,&ucconversionBuff[0],3,100);  					//iEncoderPositionCurr
		//HAL_UART_Transmit(&huart1,",",1,100);
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iStrength;
		DisplayHX711Read(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
		//HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
		//HAL_UART_Transmit(&huart1,"\r\n",2,100);
//		IntToAscii(uiUartParam);
//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = ucCluctchPWM+ uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//ucCluctchPWM
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iEncoderSpeedCurr + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiOffset
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiOffset
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//uiOffset

		break;
	case 9:
		//send_uart(7,current_pos_deg,(strength+offset),(dynamic_res_pwm+offset),(calculated_speed*10+offset),(rep_count+offset),offset,offset);
		uiUartParam = iEncoderPositionCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderPositionCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iStrength;
		DisplayHX711Read(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
//		IntToAscii(uiUartParam);
//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = ucDynamicResistancePwmVal+ uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//ucDynamicResistancePwmVal
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iEncoderSpeedCurr + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiRepCount + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiRepCount
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiOffset
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//uiOffset

		break;
/*	case 10:
		//send_uart(7,current_pos_deg,(strength+offset),(offset),(calculated_speed*10+offset),(rep_count+offset),offset, offset);
		break;*/
	case 10:
		uiUartParam = iEncoderPositionCurr;
				IntToAscii(uiUartParam);
				HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderPositionCurr
				HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

				uiUartParam = iStrength;
				DisplayHX711Read(uiUartParam);
				HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
				//HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
				//		IntToAscii(uiUartParam);
				//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iStrength
				HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

				uiUartParam =  uiOffset;
				IntToAscii(uiUartParam);
				HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//offset
				HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

				uiUartParam = iEncoderSpeedCurr + uiOffset;
				IntToAscii(uiUartParam);
				HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderSpeedCurr
				HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

				uiUartParam = uiRepCount + uiOffset;
				IntToAscii(uiUartParam);
				HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiRepCount
				HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

				uiUartParam = uiOffset;
				IntToAscii(uiUartParam);
				HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiOffset
				HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

				uiUartParam = uiOffset;
				IntToAscii(uiUartParam);
				HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//uiOffset
				break;
	case 11:
		//send_uart(7,current_pos_deg,(strength+offset),(offset),(calculated_speed*10+offset),(rep_count+offset),offset, offset);
		uiUartParam = iEncoderPositionCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderPositionCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iStrength;
		DisplayHX711Read(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
		//HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
		//		IntToAscii(uiUartParam);
		//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = ucAssessmentPwm + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//ucAssessmentPwm
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iEncoderSpeedCurr + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiRepCount + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiRepCount
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiOffset
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//uiOffset
		break;
	case 12:
		//send_uart(7,current_pos_deg,offset,offset,offset,offset,offset,offset);
		uiUartParam = iEncoderPositionCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderPositionCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam =  uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiOffset
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiOffset
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiOffset
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiOffset
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiOffset
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//uiOffset

		break;
	case 13:

		break;
	case 14:
		//send_uart(8, current_pos_deg, (strength + offset), (clutch_pwm + offset), (calculated_speed * 10 + offset), (rep_count + offset), (temp_strength + offset),(motor_pwm + offset), ((int) (acs_current * 10) + offset));
		uiUartParam = iEncoderPositionCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderPositionCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iStrength;
		DisplayHX711Read(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
		//		IntToAscii(uiUartParam);
		//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);


		uiUartParam = ucCluctchPWM+uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//ucCluctchPWM
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iEncoderSpeedCurr+ uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiRepCount + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiRepCount
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = TempStrength + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//TempStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiMotorPWM + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//uiMotorPWM
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = (fMotorCurrentVal*10) + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//fMotorCurrentVal


		break;
	case 15:
		//send_uart(7, current_pos_deg, (strength+offset), (clutch_pwm+offset), (calculated_speed*10+offset), offset, offset, offset);
		uiUartParam = iEncoderPositionCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderPositionCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iStrength;
		DisplayHX711Read(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
		//		IntToAscii(uiUartParam);
		//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);


		uiUartParam = ucCluctchPWM+uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//ucCluctchPWM
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iEncoderSpeedCurr+ uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);
		uiUartParam = iEncoderSpeedCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart1,&ucconversionBuff[0],3,100);  					//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart1,(uint8_t *)"\r\n",2,100);


		uiUartParam = uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//offset
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam =  uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//offset
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam =  uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//offset
		break;
	case 65:
		//send_uart(7,current_pos_deg,(strength+offset),(dynamic_res_pwm+offset),(calculated_speed*10+offset),(rep_count+offset),(temp_strength+offset),(motor_pwm+offset));
		uiUartParam = iEncoderPositionCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderPositionCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iStrength;
		DisplayHX711Read(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
		//		IntToAscii(uiUartParam);
		//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);


		uiUartParam = ucDynamicResistancePWM+uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//ucDynamicResistancePWM
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iEncoderSpeedCurr+ uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiRepCount+uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiRepCount
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = TempStrength + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//TempStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiMotorPWM + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//uiMotorPWM
		break;

	case 16:
	case 17:
		uiUartParam = iEncoderPositionCurr;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderPositionCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = iStrength;
		DisplayHX711Read(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
//		IntToAscii(uiUartParam);
//		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);


		uiUartParam = ucDynamicResistancePWM+uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//ucDynamicResistancePWM
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);
		uiUartParam = iEncoderSpeedCurr+ uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//iEncoderSpeedCurr
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiRepCount+uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//uiRepCount
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);
		uiUartParam = TempStrength + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100);  					//TempStrength
		HAL_UART_Transmit(&huart2,(uint8_t *)",",1,100);

		uiUartParam = uiMotorPWM + uiOffset;
		IntToAscii(uiUartParam);
		HAL_UART_Transmit(&huart2,&ucconversionBuff[0],3,100); 					//uiMotorPWM

		break;


	default:
		break;
	}
	HAL_UART_Transmit(&huart2,(uint8_t *)"}\r\n",3,100);

#ifdef DEBUG_UART1_N
	HAL_UART_Transmit(&huart1,"FPS_Check\r\n",11,100);
#endif

}

void IntToAscii(int16_t uiIntToConvert)
{
	ucconversionBuff[0] = (uiIntToConvert / 100)+'0';
	uiIntToConvert = uiIntToConvert % 100;

	ucconversionBuff[1] = (uiIntToConvert / 10)+'0';
	uiIntToConvert = uiIntToConvert % 10;

	ucconversionBuff[2] = (uiIntToConvert / 1)+'0';
}

void Flush_UART_Receive_Buffer(UART_HandleTypeDef *huart)
{
	__HAL_UART_FLUSH_DRREGISTER(huart);
}

/* USER CODE END 0 */
