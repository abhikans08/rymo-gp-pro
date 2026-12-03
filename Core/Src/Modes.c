/*
 * Modes.c
 *
 *  Created on: Dec 29, 2023
 *      Author: Gaurav Pitale
 */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdlib.h>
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
uint8_t ucAssessmentCase = 0U;
uint8_t ucAssessmentPwm = 255;
uint8_t ucPrevAssessmentPwm = 0;

uint8_t ucRLimit = 0U;
uint8_t ucCLimit = 0U;
uint8_t	ucMLimit = 0U;
uint8_t ucCountRepCase = 0;
uint8_t ucPrevCountRepCase = 0;

uint16_t uiMaxAngleValArray[10];
uint16_t uiMinAngleValArray[10];


uint16_t uiRepCount = 0;

uint8_t ucRepUpdateFlag = 0U;
uint8_t ucGameAssistModeCplt = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */
void DynamicResistanceMode(void);
void RangeStrenghtCalibMode(void);
void ResetParam(void);
void CheckEndRange(void);
void AssistiveMode(void);
void PassiveMode(void);
void TriggeredPassiveMode(void);
void ElasticMode(void);
void RomAssessment(void);
void StrenghtAssessement(void);
void AssistiveResistiveMode(void);
void CountRep(uint8_t ucBool);
int16_t GetPwmChangeLimit(uint8_t ucFlag);
int16_t CheckStrenghtAssistive(void);
int16_t CheckStrenghtPassive(void);
void AssistiveGamingMode(void);
static int32_t abs_32(int32_t iVal);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void DynamicResistanceMode(void)
{

	ucDynamicResistancePwmVal = updatePidClutch(ucDynamicResistancePwmVal, ucTargetSpeedDynamic, iEncoderSpeedCurr);
#ifdef DEBUG_UART1_N
		DisplayADCRead((ucDynamicResistancePwmVal));
		HAL_UART_Transmit(&huart1,"ucDynamicResistancePwmVal: ",27,100);
		HAL_UART_Transmit(&huart1,&ucDisplayBuff,5,100);
		HAL_UART_Transmit(&huart1,"\r\n",4,100);
#endif
	SetBreakResistance(ucDynamicResistancePwmVal);
    ucClutchReducingPwmVal = ucDynamicResistancePwmVal;
}

void RangeStrenghtCalibMode(void)
{
#ifdef DEBUG_UART1_N
		HAL_UART_Transmit(&huart1,"RangeStrenghtCalibMode: ",25,100);
		HAL_UART_Transmit(&huart1,"\r\n",4,100);
		DisplayADCRead((ucAssessmentCase));
		HAL_UART_Transmit(&huart1,"ucAssessmentCase: ",16,100);
		HAL_UART_Transmit(&huart1,&ucDisplayBuff,5,100);
		HAL_UART_Transmit(&huart1,"\r\n",4,100);
#endif
	switch(ucAssessmentCase)
		{
			case 0:									// Check direction of movement
				ucAssessmentPwm = 255;
				iMaxAngleVal = 500;
				iMinAngleVal = 500;
			if(iEncoderPositionCurr > (500 + ucRLimit))
			{
				ucAssessmentCase = 1;
				ucCountRepCase = 1;
			}
			else if(iEncoderPositionCurr < (500 - ucRLimit))
			{
				ucAssessmentCase = 3;
				ucCountRepCase = 4;
			}
			break;

			case 1:									// Setting max range of patient
			if(iEncoderPositionCurr > iMaxAngleVal)
				iMaxAngleVal = iEncoderPositionCurr;
			else if(iEncoderPositionCurr <= (500 - 1))
				ucAssessmentCase++;
			break;

			case 2:									// Setting min range of patient
			if(iEncoderPositionCurr < iMinAngleVal)
				iMinAngleVal = iEncoderPositionCurr;
			else if(iEncoderPositionCurr > 500)
			{
				ucAssessmentCase = 5;
				uiRepCount = 1;
			}
			break;

			case 3:   								// Setting min range of patient for other side
			if(iEncoderPositionCurr < iMinAngleVal)
				iMinAngleVal = iEncoderPositionCurr;
			else if(iEncoderPositionCurr >= (500 + ucRLimit))
				ucAssessmentCase++;
			break;

			case 4:									// Setting max range of patient for other side
			if(iEncoderPositionCurr > iMaxAngleVal)
				iMaxAngleVal = iEncoderPositionCurr;
			else if(iEncoderPositionCurr < 500)
			{
				ucAssessmentCase = 5;
				uiRepCount = 1;
			}
			break;

			case 5:									// Strength assessment
				ucPrevAssessmentPwm = 255;
				SetBreakResistance(ucAssessmentPwm);
                ucClutchReducingPwmVal = ucAssessmentPwm;
			// Calculated pwm is speed i.e deg/sec
			//if(is_speed_ready)
			{
				if((iEncoderSpeedCurr < 1) && ((abs_32(iStrength)) > (iTorqueOffset + iTorqueTresh)))
				{
					if(ucAssessmentPwm > 200)
						ucAssessmentPwm -= 4;
					else if(ucAssessmentPwm > 150)
						ucAssessmentPwm -= 3;
					else if(ucAssessmentPwm > 100)
						ucAssessmentPwm -= 2;
					else
						ucAssessmentPwm -= 1;
				}
				else if (iEncoderSpeedCurr > 1)
				{
					if (abs((uint16_t)(ucPrevAssessmentPwm - ucAssessmentPwm)) > 2)
					{
						ucPrevAssessmentPwm = ucAssessmentPwm;
						ucAssessmentPwm += 1;
					}
				}
				ucAssessmentPwm = CheckVarLimit(ucAssessmentPwm, 0, 255);
				//is_speed_ready = 0;
			}
			if(uiRepCount != 1 )
				ucAssessmentCase++;
			//if((calculated_speed > 6) && (assessment_pwm < 256)/* && abs(strength) > (torque_offset + 10)*/)
			//	assessment_case++;
			break;

			case 6:
				ucCluctchPWM = ucAssessmentPwm;
				SetBreakResistance(ucCluctchPWM);
                ucClutchReducingPwmVal = ucCluctchPWM;
			break;
		}

}
/*

uint16_t updatePid(int pwm_value, int targetValue, int currentValue)             // compute PWM value
{
	float pidTerm = 0, pTerm = 0, dTerm = 0, Kp = 2;        //Kp = 2;//, Kd = 0.05;
	int error = 0, output = 0;
	//if(ucUpdatePidFlag == 1)
	{
	if (pwm_value < 0)
	{
		pwm_value = pwm_value * (-1.0);
	}

	error = targetValue - currentValue;
	pTerm = Kp * error;
	pidTerm = pTerm ; //+ dTerm;
	output = pwm_value + (int)pidTerm;
	//ucUpdatePidFlag = 0;

	}
	return output; //CheckVarLimit(output, 0, iMotorSpped);
}

int16_t updatePidClutch(int16_t pwm_value, int16_t targetValue, int16_t currentValue)             // compute PWM value
{
	float pidTerm = 0, pTerm = 0, dTerm = 0, Kp = 2.75;   //Kp = 1.5;//, Kd = 0.05;
	int16_t error = 0;
	int16_t	output = 0;
	//if(ucUpdatePidFlag == 1)
	{
	//PD Controller

	//pwm_change_limit;

	error = currentValue - targetValue;
#ifdef DEBUG_UART1_N
	HAL_UART_Transmit(&huart1,"error:\t",8,100);
	DisplayHX711Read(error);
	HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
	HAL_UART_Transmit(&huart1,"\r\n",2,100);

	HAL_UART_Transmit(&huart1,"currentValue:\t",15,100);
	DisplayHX711Read(currentValue);
	HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
	HAL_UART_Transmit(&huart1,"\r\n",2,100);

	HAL_UART_Transmit(&huart1,"targetValue:\t",15,100);
	DisplayHX711Read(targetValue);
	HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
	HAL_UART_Transmit(&huart1,"\r\n",2,100);
#endif





	pTerm = Kp * error;
	pidTerm = pTerm;

	//pwm_change_limit = get_pwm_change_limit(false);
	//needs explanation about  pwm_change_limit
	//pidTerm = limit_var(pidTerm, -pwm_change_limit, pwm_change_limit);


	output = pwm_value + (int)pidTerm;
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
	if(output < 10)
	{
		output = 10;

	}

	//return CheckVarLimit(output, 0, 255); //limit_var(output, 0, 255);
	ucUpdatePidFlag = 0;
	}
	return output;
}

*/

/*void ResetParam(void)
{
//	prev_en_pos = 0;
//	current_en_pos = 0;

//	curr_en_disp = 0;
//	prev_en_disp = 0;

	iEncoderPositionCurr = 0;
	iEncoderPositionPrev = 500;

	iEncoderSpeedCurr = 0;
	iEncoderSpeedPrev = 0;
	iEncoderAccCurr = 0;

	ucModeNo = -1;
	ucPrevModeNo = -1;

	ucAssessmentCase = 0;
	ucTriggerPassCase = 0;
	ucCountRepCase = 0;
	uiRepCount = 0;

	brake_val = 255;
	motor_pwm = 0;
	prev_motor_pwm = 0;
	ucCluctchPWM = 0;
	//reduce_clutch_pwm = 1;
	ucReverseClutchPWM = 0;
	ucDynamicResistancePWM = 0;
//	force_stop = false;

	ucTargetSpeedAssistive = MEDIUM_SPEED_ASSISTIVE;
	ucTargetSpeedPassive   = MEDIUM_SPEED_PASSIVE;

	//set_device_param();
//	str_const_m = 0.182;
//	str_const_c = 5.16;

	ucRLimit = 3;
	ucCLimit = 3;
	ucMLimit = 0;

}*/



void CheckEndRange(void)
{
#ifdef REP_COUNT_NEW_ALGO
	if((ucPostitiveExtremeDetectFlag == TRUE) || (ucNegativeExtremeDetectFlag == TRUE)) // || (ucCountRepCase == 4 )||(ucCountRepCase == 6))
#else
	if ((ucCountRepCase != ucPrevCountRepCase) && (ucCountRepCase != 1) && (ucCountRepCase != 4 ))
#endif
	{
		uiMotorPWM = 0;
		DriveMotor(uiMotorPWM);
		ucNegativeExtremeDetectFlag = FALSE;
		ucPostitiveExtremeDetectFlag = FALSE;
//		ucPrevCountRepCase = ucCountRepCase;
	}
}

void AssistiveMode(void)
{
	if(ucCountRepCase == 0)
	{
		//If range is from 0 to one extreme start motor
		if(iMaxAngleVal == 500 && iMinAngleVal < 500)
		{
			uiMotorPWM = updatePid(abs(uiMotorPWM), ucTargetSpeedAssistive, iEncoderSpeedCurrSlow);
		}
		else
		{
			uiMotorPWM = - updatePid(abs(uiMotorPWM), ucTargetSpeedAssistive, iEncoderSpeedCurrSlow);
		}
	}
#ifdef REP_COUNT_NEW_ALGO
	if(ucDirectionSenseFlag == POSITIVE)
#else
	if(ucCountRepCase == 1 || ucCountRepCase == 3 || ucCountRepCase == 5)
#endif
	{
		uiMotorPWM = -updatePid(abs(uiMotorPWM), ucTargetSpeedAssistive, iEncoderSpeedCurrSlow);
		if(iStrength < (iTorqueOffset - iTorqueTresh))    //
		{
			ucDynamicResistancePWM = ((ucDynamicResistancePWM) - ((((iStrength) + (iTorqueTresh - iTorqueOffset))) *(0.015)*(-1.0)));

			//ucDynamicResistancePWM = 20;
		}
		if(iEncoderSpeedCurr < 10)
		{

			ucDynamicResistancePWM = ucDynamicResistancePWM + 1;
			//ucDynamicResistancePWM += 15;
		}
		ucDynamicResistancePWM = CheckVarLimit(ucDynamicResistancePWM,0,255);
		SetBreakResistance(ucDynamicResistancePWM);
        ucClutchReducingPwmVal = ucDynamicResistancePWM;
	}
#ifdef REP_COUNT_NEW_ALGO
	else if(ucDirectionSenseFlag == NEGATIVE)
#else
	else if(ucCountRepCase == 2 || ucCountRepCase == 4 || ucCountRepCase == 6)
#endif
	{
		uiMotorPWM = updatePid(abs(uiMotorPWM), ucTargetSpeedAssistive, iEncoderSpeedCurrSlow);
		if(iStrength > (iTorqueTresh - iTorqueOffset))
		{
			//HAL_UART_Transmit(&huart1,"iStrength>\r\n",12,100);
			ucDynamicResistanceCCWPWM = ((ucDynamicResistanceCCWPWM) - (((iStrength)-(iTorqueTresh - iTorqueOffset) ) *(0.015)));

			//ucDynamicResistancePWM -= GetPwmChangeLimit(SET);
		}
		else if(iEncoderSpeedCurr < 10)
		{
			ucDynamicResistanceCCWPWM = ucDynamicResistanceCCWPWM + 1;
		}
		ucDynamicResistanceCCWPWM = CheckVarLimit(ucDynamicResistanceCCWPWM,0,255);
		SetBreakResistance(ucDynamicResistanceCCWPWM);
        ucClutchReducingPwmVal = ucDynamicResistanceCCWPWM;
	}

	uiMotorPWM = CheckVarLimit(uiMotorPWM,(-iMotorSpped),iMotorSpped);
	DriveMotor(uiMotorPWM);
}


int16_t GetPwmChangeLimit(uint8_t ucFlag)
{
	if (uiAttachment < 700)
		{
			if (!ucFlag)
				return 8;
			else
				return 20;
		}
		else
		{
			if (!ucFlag)
				return 20;
			else
				return 8;
		}
}




void PassiveMode(void)
{
#ifdef REP_COUNT_NEW_ALGO
	if(ucDirectionSenseFlag == POSITIVE)
#else
	if(ucCountRepCase == 0 || ucCountRepCase == 1 || ucCountRepCase == 3 || ucCountRepCase == 5)
#endif
	{

		uiMotorPWM = updatePid((uiMotorPWM), ucTargetSpeedPassive, iEncoderSpeedCurrSlow);
		uiMotorPWM = uiMotorPWM * -(1.0);
#ifdef DEBUG_UART1_N
		HAL_UART_Transmit(&huart1,"0,1,3,5: ",9,100);
		DisplayHX711Read(uiMotorPWM);
		HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
		HAL_UART_Transmit(&huart1,"\r\n",4,100);
#endif
	}
#ifdef REP_COUNT_NEW_ALGO
	else if(ucDirectionSenseFlag == NEGATIVE)
#else
	else if(ucCountRepCase == 2 || ucCountRepCase == 4 || ucCountRepCase == 6)
#endif
	{

		//uiMotorPWM = ucTargetSpeedPassive;
		uiMotorPWM = updatePid((uiMotorPWM), ucTargetSpeedPassive, iEncoderSpeedCurrSlow);
#ifdef DEBUG_UART1_N
		HAL_UART_Transmit(&huart1,"0,2,4,6: ",9,100);
		DisplayHX711Read(uiMotorPWM);
		HAL_UART_Transmit(&huart1,&ucHX711DispBuff[0],6,100);
		HAL_UART_Transmit(&huart1,"\r\n",4,100);
#endif
	}

	uiMotorPWM = CheckVarLimit((uiMotorPWM) ,((-1.0)*(iMotorSpped)),(iMotorSpped));
	DriveMotor(uiMotorPWM);

/*
	DisplayHX711Read(uiMotorPWM);
	HAL_UART_Transmit(&huart2,&ucHX711DispBuff[0],6,100);
*/

}

void TriggeredPassiveMode(void)
{
	switch(ucTriggerPassCase)
	{
		case 0:
			uiMotorPWM = 0;
		if(iStrength > (iTorqueOffset + iTorqueTresh + 10))
		{
			uiMotorPWM = updatePid(abs(uiMotorPWM), ucTargetSpeedPassive, iEncoderSpeedCurrSlow);
			ucTriggerPassCase = 2;
		}
		else if(iStrength < (iTorqueOffset - iTorqueTresh - 10))
		{
			uiMotorPWM = -updatePid(abs(uiMotorPWM), ucTargetSpeedPassive, iEncoderSpeedCurrSlow);
			ucTriggerPassCase++;
		}
		break;

		case 1:
#ifdef REP_COUNT_NEW_ALGO
		if(ucDirectionSenseFlag == POSITIVE)
#else
		if(ucCountRepCase == 0 || ucCountRepCase == 1 || ucCountRepCase == 3 || ucCountRepCase == 5)
#endif
		{
			uiMotorPWM = -updatePid(abs(uiMotorPWM), ucTargetSpeedPassive, iEncoderSpeedCurrSlow);
		}
		else
		{
			uiMotorPWM = 0;
			if(iStrength > (iTorqueOffset + iTorqueTresh + 10))
			{
				uiMotorPWM = updatePid(abs(uiMotorPWM), ucTargetSpeedPassive, iEncoderSpeedCurrSlow);
				ucTriggerPassCase++;
			}
		}
		break;

		case 2:
#ifdef REP_COUNT_NEW_ALGO
		if(ucDirectionSenseFlag == NEGATIVE)
#else
		if(ucCountRepCase == 0 || ucCountRepCase == 2 || ucCountRepCase == 4 || ucCountRepCase == 6)
#endif
		{
			uiMotorPWM = updatePid(abs(uiMotorPWM), ucTargetSpeedPassive, iEncoderSpeedCurrSlow);
		}
		else
		{
			uiMotorPWM = 0;
			if(iStrength < (iTorqueOffset - iTorqueTresh - 10))
			{
				uiMotorPWM = -updatePid(abs(uiMotorPWM), ucTargetSpeedPassive, iEncoderSpeedCurrSlow);
				ucTriggerPassCase = 1;
			}
		}
		break;
	}
	uiMotorPWM = CheckVarLimit(uiMotorPWM,(-iMotorSpped),iMotorSpped);
	DriveMotor(uiMotorPWM);
}

void ElasticMode(void)
{
	uint8_t ucMaxPwm;     // max_pwm;

	if (iEncoderPositionCurr > (500 + 3))
	{
		if ((iMaxAngleVal - 500) < 5)
			ucMaxPwm = 40;
		else if ((iMaxAngleVal - 500) < 15)
			ucMaxPwm = 50;
		else if ((iMaxAngleVal - 500) < 25)
			ucMaxPwm = 100;
		else
			ucMaxPwm = ucCluctchPWM;

		ucDynamicResistancePwmVal = CheckVarLimit(MapVar(iEncoderPositionCurr, 500, iMaxAngleVal, 0, ucMaxPwm), 0, ucMaxPwm);

		if (ucDynamicResistancePwmVal < 40 && iEncoderPositionCurr > 505)
			ucDynamicResistancePwmVal = 40;
		if (fMotorCurrentVal > fMotorCurrentLimitVal)
			uiMotorPWM = ucDynamicResistancePwmVal - 5;
		else
			uiMotorPWM = ucDynamicResistancePwmVal;
	}

	else if (iEncoderPositionCurr < (500 - 3))
	{
		if ((500 - iMinAngleVal) < 5)
			ucMaxPwm = 40;
		else if (500 - iMinAngleVal < 15)
			ucMaxPwm = 50;
		else if (500 - iMinAngleVal < 25)
			ucMaxPwm = 100;
		else
			ucMaxPwm = ucReverseClutchPWM;

		ucDynamicResistancePwmVal = CheckVarLimit(MapVar(iEncoderPositionCurr, 500, iMinAngleVal, 0, ucMaxPwm), 0, ucMaxPwm);
		if ((ucDynamicResistancePwmVal < 40) && (iEncoderPositionCurr < 495))
			ucDynamicResistancePwmVal = 40;
		if (fMotorCurrentVal > fMotorCurrentLimitVal)
			uiMotorPWM = -(ucDynamicResistancePwmVal - 5);
		else
			uiMotorPWM = -ucDynamicResistancePwmVal;
	}

	DriveMotor(uiMotorPWM);

}

void RomAssessment(void)
{
	switch(ucAssessmentCase)
	{
		case 0:									// Check direction of movement
		iMinAngleVal = 500;
		iMaxAngleVal = 500;
		if(iEncoderPositionCurr > (500 + 1))
			ucAssessmentCase = 1;
		else if(iEncoderPositionCurr < (500 - 1))
			ucAssessmentCase = 3;
		break;

		case 1:									// Setting max range of patient
		if(iEncoderPositionCurr > iMaxAngleVal)
			iMaxAngleVal = iEncoderPositionCurr;
		else if(iEncoderPositionCurr <= (500 - 1))
			ucAssessmentCase++;
		break;

		case 2:									// Setting min range of patient
		if(iEncoderPositionCurr < iMinAngleVal)
			iMinAngleVal = iEncoderPositionCurr;
		else if(iEncoderPositionCurr > (500 + 1))
		{
			ucAssessmentCase = 5;
			uiRepCount++;
		}
		break;

		case 3:   								// Setting min range of patient for other side
		if(iEncoderPositionCurr < iMinAngleVal)
			iMinAngleVal = iEncoderPositionCurr;
		else if(iEncoderPositionCurr >= (500 + 1))
			ucAssessmentCase++;
		break;

		case 4:									// Setting max range of patient for other side
		if(iEncoderPositionCurr > iMaxAngleVal)
			iMaxAngleVal = iEncoderPositionCurr;
		else if(iEncoderPositionCurr < (500 - 1))
		{
			ucAssessmentCase = 5;
			uiRepCount++;
		}
		break;

		case 5:
			ucAssessmentCase = 0;
		if(uiRepCount == uiNoOfRepetitions)
		{
			int temp_max_sum = 0;
			int temp_min_sum = 0;
			for(int i = 0; i <uiNoOfRepetitions; i++)
			{
				temp_max_sum += uiMaxAngleValArray[i];
				temp_min_sum += uiMinAngleValArray[i];
			}
			iMaxAngleVal = temp_max_sum/uiNoOfRepetitions;
			iMinAngleVal = temp_min_sum/uiNoOfRepetitions;
			ucAssessmentCase = 6;
		}
		break;
	}
}

void StrenghtAssessement(void)
{
	switch(ucAssessmentCase)
	{
		case 0:									// Strength assessment
			ucAssessmentPwm = 255;
			ucAssessmentCase++;
		break;

		case 1:									// Strength assessment
			ucPrevAssessmentPwm = 255;
			SetBreakResistance(ucAssessmentPwm);
            ucClutchReducingPwmVal = ucAssessmentPwm;
		// Calculated pwm is speed i.e deg/sec
			if((iEncoderSpeedCurr < 1) && ((abs_32(iStrength)) > (iTorqueOffset + iTorqueTresh)))
			{
				if(ucAssessmentPwm > 200)
					ucAssessmentPwm -= 4;
				else if(ucAssessmentPwm > 150)
					ucAssessmentPwm -= 3;
				else if(ucAssessmentPwm > 100)
					ucAssessmentPwm -= 2;
				else
					ucAssessmentPwm -= 1;
			}
			else if (iEncoderSpeedCurr > 1)
			{
				if (abs(ucPrevAssessmentPwm - ucAssessmentPwm) > 2)
				{
					ucPrevAssessmentPwm = ucAssessmentPwm;
					ucAssessmentPwm += 1;
				}
			}
			ucAssessmentPwm = CheckVarLimit(ucAssessmentPwm, 0, 255);


		if(ucRepUpdateFlag && (uiRepCount != uiNoOfRepetitions))
		{
			ucRepUpdateFlag = FALSE;
			ucAssessmentCase = 2;               //0
		}
		break;

		// check if case 2 is required
		case 2:
			ucCluctchPWM = ucAssessmentPwm;
			SetBreakResistance(ucCluctchPWM);
            ucClutchReducingPwmVal = ucCluctchPWM;
			ucAssessmentCase = 0;
			if(uiRepCount == uiNoOfRepetitions)
				ucAssessmentCase = 3;
		break;
	}

}

void AssistiveResistiveMode(void)
{
	if(ucCountRepCase == 0)
	{
		//If range is from 0 to one extreme start motor
		if(iMaxAngleVal == 500 && iMinAngleVal < 500)
		{
			uiMotorPWM = updatePid(abs(uiMotorPWM), ucTargetSpeedAssistive, iEncoderSpeedCurrSlow);
		}
		else
		{
			uiMotorPWM = - updatePid(abs(uiMotorPWM), ucTargetSpeedAssistive, iEncoderSpeedCurrSlow);
		}
	}
#ifdef REP_COUNT_NEW_ALGO
	if(ucDirectionSenseFlag == POSITIVE)
#else
	if(ucCountRepCase == 1 || ucCountRepCase == 3 || ucCountRepCase == 5)
#endif
	{
		uiMotorPWM = -updatePid(abs(uiMotorPWM), ucTargetSpeedAssistive, iEncoderSpeedCurrSlow);
		if(iStrength < (iTorqueOffset - iTorqueTresh))    //
		{
			ucDynamicResistancePwmVal = updatePidClutch(ucDynamicResistancePwmVal, ucTargetSpeedDynamic, iEncoderSpeedCurr);
		}
		if(iEncoderSpeedCurr < 2)
		{
			ucDynamicResistancePwmVal = ucDynamicResistancePwmVal + 1;
		}
		ucDynamicResistancePwmVal = CheckVarLimit(ucDynamicResistancePwmVal,0,255);
		SetBreakResistance(ucDynamicResistancePwmVal);
        ucClutchReducingPwmVal = ucDynamicResistancePwmVal;
	}
#ifdef REP_COUNT_NEW_ALGO
	else if(ucDirectionSenseFlag == NEGATIVE)
#else
	else if(ucCountRepCase == 2 || ucCountRepCase == 4 || ucCountRepCase == 6)
#endif
	{
		uiMotorPWM = updatePid(abs(uiMotorPWM), ucTargetSpeedAssistive, iEncoderSpeedCurrSlow);
		if(iStrength > (iTorqueTresh - iTorqueOffset))
		{
			ucDynamicResistanceCCWPWM = updatePidClutch(ucDynamicResistanceCCWPWM, ucTargetSpeedDynamic, iEncoderSpeedCurr);
		}
		else if(iEncoderSpeedCurr < 2)
		{
			ucDynamicResistanceCCWPWM = ucDynamicResistanceCCWPWM + 1;
		}
		ucDynamicResistanceCCWPWM = CheckVarLimit(ucDynamicResistanceCCWPWM,0,255);
		SetBreakResistance(ucDynamicResistanceCCWPWM);
        ucClutchReducingPwmVal = ucDynamicResistanceCCWPWM;
	}
	uiMotorPWM = CheckVarLimit(uiMotorPWM,(-iMotorSpped),iMotorSpped);
	DriveMotor(uiMotorPWM);
}


int16_t CheckStrenghtAssistive()
{
	int16_t TempStrength = 0;
    TempStrength = ucEmergencySwitchFlag;
#ifdef REP_COUNT_NEW_ALGO
	if(ucDirectionSenseFlag == POSITIVE)
#else
	if(ucCountRepCase == 1 || ucCountRepCase == 3 || ucCountRepCase == 5)
#endif
	{
		if(iStrength > (iTorqueOffset + iTorqueTresh))
		{
			TempStrength = uiMoveCW;
		}
	}
#ifdef REP_COUNT_NEW_ALGO
	else if(ucDirectionSenseFlag == NEGATIVE)
#else
	else if(ucCountRepCase == 2 || ucCountRepCase == 4 || ucCountRepCase == 6)
#endif
	{
		if(iStrength < (iTorqueOffset - iTorqueTresh))
		{
			TempStrength = uiMoveCCW;
		}
	}

	return TempStrength;
}

int16_t CheckStrenghtPassive(void)
{
	int16_t TempStrength = 0;
    TempStrength = ucEmergencySwitchFlag;
#ifdef REP_COUNT_NEW_ALGO
	if(ucDirectionSenseFlag == POSITIVE)
#else
	if(ucCountRepCase == 0 || ucCountRepCase == 1 || ucCountRepCase == 3 || ucCountRepCase == 5)
#endif
	{
		if(iStrength > (iTorqueOffset + iTorqueTresh))
		{
			TempStrength = uiMoveCW;
		}
	}
#ifdef REP_COUNT_NEW_ALGO
	if(ucDirectionSenseFlag == NEGATIVE)
#else
	else if(ucCountRepCase == 2 || ucCountRepCase == 4 || ucCountRepCase == 6)
#endif
	{
		if(iStrength < (iTorqueOffset - iTorqueTresh))
		{
			TempStrength = uiMoveCCW;
		}
	}

	return TempStrength;
}


void CountRep(uint8_t ucBool)
{
	if(ucBool == 1)
	{
		ucRLimit = 0;
		ucMLimit = 0;
	}
	switch(ucCountRepCase)
	{
#ifdef REP_COUNT_NEW_ALGO
	case 0:
//		if(iEncoderPositionCurr > 500)
//		{
////			ucIsReverseFlag = FALSE;
			ucDirectionSenseFlag = POSITIVE;
			ucCountRepCase = 1;
//		}
//		else if(iEncoderPositionCurr < 500)
//		{
//			ucDirectionSenseFlag = NEGATIVE;
//			ucCountRepCase = 4;
//		}
		break;
	case 1:
		if(iEncoderPositionCurr >= (iMaxAngleVal))
		{

			//DriveMotor(0);
			ucDirectionSenseFlag = NEGATIVE;
			ucPostitiveExtremeDetectFlag = TRUE;
			//ucNegativeExtremeDetectFlag = FALSE;
			//ucFullRotationCpltFlag = 0;
			ucCountRepCase = 2;
		}
		break;
	case 2:
		if((ucDirectionSenseFlag == NEGATIVE) && (iEncoderPositionCurr < 500))
		{
			uchalfRotationCpltFlag = 1;

			if(ucModeNo == 16){
				ucGameAssistModeCplt = 1;
			}else{
				ucCountRepCase = 3;
			}
		}
		else if((ucDirectionSenseFlag == POSITIVE) && (iEncoderPositionCurr > 500))
		{
			//ucFullRotationCpltFlag = 1;
			uchalfRotationCpltFlag = 0;
			uiRepCount++;
			ucCountRepCase = 1;
		}
		break;
	case 3:
		if((ucDirectionSenseFlag == NEGATIVE) && (iEncoderPositionCurr <= (iMinAngleVal)))
		{
			ucDirectionSenseFlag = POSITIVE;
			ucNegativeExtremeDetectFlag = TRUE;
			//ucPostitiveExtremeDetectFlag = FALSE;
			ucCountRepCase = 2;
		}
		break;
	case 4:
		if(iEncoderPositionCurr <= (iMinAngleVal))
		{
			ucDirectionSenseFlag = POSITIVE;
			ucPostitiveExtremeDetectFlag = FALSE;
			ucNegativeExtremeDetectFlag = TRUE;
			ucFullRotationCpltFlag = 0;
			uchalfRotationCpltFlag = 0;
			ucCountRepCase = 5;
		}
		break;
	case 5:
		if((ucDirectionSenseFlag == POSITIVE) && (iEncoderPositionCurr > 500))
		{
			uchalfRotationCpltFlag = 1;
			if(ucModeNo == 16){
				ucGameAssistModeCplt = 1;
			}else{
				ucCountRepCase = 6;
			}
		}
		else if((ucDirectionSenseFlag == NEGATIVE) && (iEncoderPositionCurr < 500))
		{
			ucFullRotationCpltFlag = 1;
			uchalfRotationCpltFlag = 0;
			uiRepCount++;
			ucCountRepCase = 4;
		}
		break;

	case 6:
		if(iEncoderPositionCurr >= (iMaxAngleVal))
		{
			ucDirectionSenseFlag = NEGATIVE;
			ucNegativeExtremeDetectFlag = FALSE;
			ucPostitiveExtremeDetectFlag = TRUE;
			ucCountRepCase = 5;
		}
		break;
#else

		case 0:
		if(iEncoderPositionCurr > (500))
		{

			ucCountRepCase = ucCountRepCase + 1;
			ucIsReverseFlag = FALSE;

		}
		else if(iEncoderPositionCurr < (500 - ucRLimit)) {
			ucCountRepCase = 4;
			ucIsReverseFlag = TRUE;
		}
		break;

		case 1:

		if(iEncoderPositionCurr >= (iMaxAngleVal))
		{

			ucCountRepCase++;
/*			if(ucIsReverseFlag == TRUE)
			{
				ucIsReverseFlag = FALSE;
			}
			else
			{
				ucIsReverseFlag = TRUE;
			}*/
//			ucIsReverseFlag = ~ucIsReverseFlag;
		}
		break;

		case 2:
		if((iEncoderPositionCurr >= (500 - 5)) && (iEncoderPositionCurr < (500 + 5)))
		{
			if(ucIsReverseFlag == TRUE)
			{
				ucIsReverseFlag = FALSE;
			}
			else
			{
				ucIsReverseFlag = TRUE;
			}
		}
		if(iEncoderPositionCurr <= (iMinAngleVal))
		{
			ucCountRepCase++;
/*			*/
//			ucIsReverseFlag = ~ucIsReverseFlag;
		}
		break;

		case 3:
		if((iEncoderPositionCurr >= (500 - 5)) && (iEncoderPositionCurr < (500 + 5)))
		{
			uiRepCount++;
			if(ucIsReverseFlag == TRUE)
			{
				ucIsReverseFlag = FALSE;
			}
			else
			{
				ucIsReverseFlag = TRUE;
			}
			ucRepUpdateFlag = TRUE;
			ucCountRepCase = 1;

		}
		break;

		case 4:
		if(iEncoderPositionCurr <= (iMinAngleVal + ucMLimit)) {
			ucCountRepCase++;
/*			if(ucIsReverseFlag == TRUE)
			{
				ucIsReverseFlag = FALSE;
			}
			else
			{
				ucIsReverseFlag = TRUE;
			}*/
//			ucIsReverseFlag = ~ucIsReverseFlag;
		}
		break;

		case 5:
		if((iEncoderPositionCurr >= (500 - 5)) && (iEncoderPositionCurr < (500 + 5)))
		{
			if(ucIsReverseFlag == TRUE)
			{
				ucIsReverseFlag = FALSE;
			}
			else
			{
				ucIsReverseFlag = TRUE;
			}
		}
		if(iEncoderPositionCurr >= (iMaxAngleVal - ucMLimit))
		{
			ucCountRepCase++;
/*			if(ucIsReverseFlag == TRUE)
			{
				ucIsReverseFlag = FALSE;
			}
			else
			{
				ucIsReverseFlag = TRUE;
			}*/
		//	ucIsReverseFlag = ~ucIsReverseFlag;
		}
		break;

		case 6:
		if((iEncoderPositionCurr >= (500 - 5)) && (iEncoderPositionCurr < (500 + 5)))
		{
			uiRepCount++;
			if(ucIsReverseFlag == TRUE)
			{
				ucIsReverseFlag = FALSE;
			}
			else
			{
				ucIsReverseFlag = TRUE;
			}
			ucRepUpdateFlag = TRUE;
			ucCountRepCase = 4;
		}
		break;
#endif
	}
}

static int32_t abs_32(int32_t iVal)
{
	if(iVal < 0){
		iVal = iVal * (-1.0);
	}
return iVal;
}
/* USER CODE END 0 */
