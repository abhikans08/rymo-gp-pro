/*
 * pid.c
 *
 *  Created on: Mar 2, 2024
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

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */
int16_t updatePidClutch(int16_t pwm_value, int16_t targetValue,
		int16_t currentValue);             // compute PWM value
uint16_t updatePid(int pwm_value, int targetValue, int currentValue); // compute PWM value
#define DEBUG_UART1_MXX
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/

/*change Kp to adjust the proportional response of PID.
 * Periodicity : 100ms*/

uint16_t updatePid(int pwm_value, int targetValue, int currentValue) // compute PWM value
{
	float pidTerm = 0, pTerm = 0, iTerm = 0, Kp = 0.5, Ki = 0, alpha = 1,
//			float pidTerm = 0, pTerm = 0, iTerm = 0, Kp = 1, Ki = 0, alpha = 1,
			alpha2 = 1; //Kp = 1;//, Kd = 0.05;
	static float integral = 0;
	static float lastcurrentValueF = 0;
	static float lastOutput = 0;
	float error = 0;
	float output = 0;
	float currentValueF = (float) currentValue;
	float targetValueF = (float) targetValue;

//	if (ucUpdatePidFlag == 1)
	{

		if (pwm_value < 0) {
			pwm_value = pwm_value * (-1.0);
		}
		currentValueF = (alpha * currentValueF)
				+ ((1 - alpha) * lastcurrentValueF);
		lastcurrentValueF = currentValueF;
		error = (targetValueF * 1) - currentValueF;
#ifdef DEBUG_UART1_M
//    HAL_UART_Transmit(&huart1,"error:\t",8,100);
        DisplayHX711Read(error);
        HAL_UART_Transmit(&huart1, &ucHX711DispBuff[0], 6, 100);
        HAL_UART_Transmit(&huart1, ",", 1, 100);

        //    HAL_UART_Transmit(&huart1,"currentValue:\t",15,100);
        DisplayHX711Read(currentValue);
        HAL_UART_Transmit(&huart1, &ucHX711DispBuff[0], 6, 100);
        HAL_UART_Transmit(&huart1, ",", 1, 100);
#endif
//		error = (targetValue * 10) - currentValue;

#ifdef DEBUG_UART1_M
	//    HAL_UART_Transmit(&huart1,"targetValue:\t",15,100);
	        DisplayHX711Read(targetValue);
	        HAL_UART_Transmit(&huart1, &ucHX711DispBuff[0], 6, 100);
	        HAL_UART_Transmit(&huart1, ",", 1, 100);
	#endif
		integral += error;
		iTerm = Ki * integral;
		pTerm = Kp * error;
		pidTerm = pTerm + iTerm; //+ dTerm;
		output = (pwm_value) + pidTerm;

#ifdef DEBUG_UART1_M
	        DisplayHX711Read((int32_t) (pTerm));
	        HAL_UART_Transmit(&huart1, &ucHX711DispBuff[0], 6, 100);
	        HAL_UART_Transmit(&huart1, ",", 1, 100);

	        DisplayHX711Read((int32_t) (pidTerm));
	        HAL_UART_Transmit(&huart1, &ucHX711DispBuff[0], 6, 100);
	        HAL_UART_Transmit(&huart1, ",", 1, 100);
	#endif
		//ucUpdatePidFlag = 0;
		if (fMotorCurrentVal > fMotorCurrentLimitVal
				|| (fMotorCurrentVal) < ((-1) * (fMotorCurrentLimitVal))) {
			output = pwm_value - (2 * pidTerm);
			ucOverloadFlag = 1;
		} else {
			ucOverloadFlag = 0;
		}
	}
	if (output < 40  && output > 0) {
		output = 50;
	}
	if (output > -40  && output < 0) {
			output = -50;
		}
#ifdef DEBUG_UART1_M
//    HAL_UART_Transmit(&huart1, "NP:", 3, 100);
//    DisplayHX711Read(output);
//    HAL_UART_Transmit(&huart1, &ucHX711DispBuff[0], 6, 100);
//    HAL_UART_Transmit(&huart1, ",", 1, 100);


	output = (alpha2 * output + (1 - alpha2) * lastOutput);
	lastOutput = output;
    HAL_UART_Transmit(&huart1, "OP:", 3, 100);
    DisplayHX711Read(output);
    HAL_UART_Transmit(&huart1, &ucHX711DispBuff[0], 6, 100);
    HAL_UART_Transmit(&huart1, "\r\n", 2, 100);
#endif
	//CheckVarLimit(output, 0, iMotorSpped);
	return (CheckVarLimit(output, 0, iMotorSpped));
}

int16_t updatePidClutch(int16_t pwm_value, int16_t targetValue,
		int16_t currentValue)             // compute PWM value
{
	float pidTerm = 0, pTerm = 0, dTerm = 0, Kp = 0.1, Kd = 0.07; //Kp = 1.5;//, Kd = 0.05;
	int16_t error = 0;
	int16_t output = 0;
	int16_t Prev_error = 0;
	int16_t Derivative = 0;
	//if(ucUpdatePidFlag == 1)
	{
		//PD Controller

		//pwm_change_limit;

		error = currentValue - targetValue;
#ifdef DEBUG_UART1_N
//	HAL_UART_Transmit(&huart1,"error:\t",8,100);
	DisplayHX711Read(error);
	HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
	HAL_UART_Transmit(&huart1,",",1,100);

//	HAL_UART_Transmit(&huart1,"currentValue:\t",15,100);
	DisplayHX711Read(currentValue);
	HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
	HAL_UART_Transmit(&huart1,",",1,100);

//	HAL_UART_Transmit(&huart1,"targetValue:\t",15,100);
	DisplayHX711Read(targetValue);
	HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
	HAL_UART_Transmit(&huart1,",",1,100);
#endif
		pTerm = Kp * error;
		Derivative = error - Prev_error;
		dTerm = Kd * Derivative;
		pidTerm = pTerm + dTerm;
		Prev_error = error;

#ifdef DEBUG_UART1_N
	DisplayHX711Read((int32_t)(pTerm));
	HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
	HAL_UART_Transmit(&huart1,",",1,100);


	DisplayHX711Read((int32_t)(dTerm));
	HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
	HAL_UART_Transmit(&huart1,",",1,100);


	DisplayHX711Read((int32_t)(pidTerm));
	HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
	HAL_UART_Transmit(&huart1,"\r\n",2,100);
#endif

		/*
		 //pwm_change_limit = get_pwm_change_limit(false);
		 //needs explanation about  pwm_change_limit
		 //pidTerm = limit_var(pidTerm, -pwm_change_limit, pwm_change_limit);
		 */

		output = pwm_value + (int) pidTerm;
#ifdef DEBUG_UART1_N
	HAL_UART_Transmit(&huart1,"\r\npwm_value:\t",13,100);
	DisplayHX711Read(pwm_value);
	HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
	HAL_UART_Transmit(&huart1,"\r\n",2,100);

	HAL_UART_Transmit(&huart1,"\r\noutput:\t",10,100);
	DisplayHX711Read(output);
	HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
	HAL_UART_Transmit(&huart1,"\r\n",2,100);
#endif
		if (output < 10) {
			output = 10;

		}

		//return CheckVarLimit(output, 0, 255); //limit_var(output, 0, 255);
		//ucUpdatePidFlag = 0;
	}
	return (CheckVarLimit(output, 0, 255));
}

