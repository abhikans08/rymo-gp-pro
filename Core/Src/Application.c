/*
 * Application.c
 *
 *  Created on: Dec 20, 2023
 *      Author: Admin
 */

/* Includes ------------------------------------------------------------------*/
#include <stdlib.h>
#include "main.h"
#include "stdio.h"
#include "uart_user.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define OFFSET (-340)
#define HX711_FILTER_SAMPLE_ARRAY_SIZE      (7)
#define ENCODER_CHECK_INTERVAL_IN_SEC   	(3)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/


/* USER CODE BEGIN PV */
uint8_t ucVerInfo = 222;                            //Initial release version.

uint8_t ucFnCodeToExecute = 0U;
uint8_t ucFnCodeReceivedFlg = 0U;
//uint8_t ucFnCodeToExecute = DYNM_RES;
//uint8_t ucFnCodeReceivedFlg = 1;
uint8_t ucRunModeRequestFlag = 0U;
uint8_t ucEmergencySwitchFlag = 0U;
uint8_t ucOverloadFlag = 0U;
uint8_t ucIsReverseFlag = 0U;
uint8_t ucUpdatePidFlag = 0U;
uint8_t ucDirectionSenseFlag = 0U;
uint8_t ucPostitiveExtremeDetectFlag=0U;
uint8_t ucNegativeExtremeDetectFlag=0U;
uint8_t uchalfRotationCpltFlag = 0U;
uint8_t ucFullRotationCpltFlag =0U;
uint8_t ucTargetSpeedDynamic = 0U;
uint8_t ucCluctchPWM = 0U;
uint8_t ucReverseClutchPWM = 0U;
uint8_t ucStartReducingClutchPWM = 0U;
uint8_t ucTargetSpeedAssistive = MEDIUM_SPEED_ASSISTIVE;
uint8_t ucTargetSpeedPassive   = MEDIUM_SPEED_PASSIVE;
uint8_t ucPrevModeNo = 0U;
uint8_t ucModeNo = 255;
uint8_t ucTriggerPassCase = 0;
uint8_t ucArmDeviceFrontFlag = 1U;                                 //Initialized as TRUE in earlier Fw
uint8_t ucCalibrationFlag = 1U;
uint8_t ucHX711ReadFilteringCplt = 0U;                             //HX711 Filtering Complete Flag


uint16_t uiAttachment = 0U;
uint16_t uiNoOfRepetitions = 0U;
uint16_t uiMoveCW = 0U;
uint16_t uiMoveCCW = 0U;
uint16_t uiThreshOne = 0U;
uint16_t uiThreshTwo = 0U;
int16_t ucDynamicResistancePWM = 0;
int16_t ucDynamicResistanceCCWPWM = 0;
int16_t iMaxAngleVal = 500;
int16_t iMinAngleVal = 500;
int16_t iMotorSpped = 0;
int16_t iTorqueTresh = 0;
int16_t iTorqueOffset = 0;
int16_t iEncoderPositionCurr = 500;
int16_t iEncoderPositionPrev = 500;
int16_t iEncoderSpeedCurr = 0;
int16_t iEncoderSpeedCurrSlow = 0;
int16_t iEncoderSpeedPrev = 0;
int16_t iEncoderAccCurr = 0;
int16_t iEncoderAccPrev = 0;
int16_t uiMotorPWM = 0;
int16_t TempStrength = 0;
int16_t iStallPwm = 5;
//Dynamic Resistance Mode Variables
int16_t ucDynamicResistancePwmVal = 0U;
int16_t ucClutchReducingPwmVal = 0U;
uint16_t uiOffset = 500;


int32_t iStrength = 0;
int32_t iEncoderValueInPrecisionCurr = 0;
int32_t iEncoderValueInPrecisionPrev = 0;
int32_t iEncoderValueInPrecisionPrevSlow = 0;
int32_t iHX711ZeroOffset = 0;
int32_t iHX711ValArray[HX711_FILTER_SAMPLE_ARRAY_SIZE];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */
void Run_App(void);
void Run_Fast_Process(void);
void Run_Medi_Process(void);
void Run_Slow_Process(void);
void ProcessFnCode(uint8_t ucFnCode);
void SetNoOfRepetitions(void);
void GetAttachInfo(void);
void SetTargetDynamicSpeed(void);
void SetThreshold(uint16_t uiattachment);
void SetCWResistanceVal();
void SetCCWResistanceVal();
void SetFPSRate();
void GetMinMaxAngle();
void RunMode();
void GetMotorAcc(void);
void ResetParam(void);
void SetFPSRate(void);
uint16_t GetThresholdVal(void);
int16_t CheckVarLimit(int16_t uiVar, int16_t uiLowLim, int16_t uiHighLim);

int32_t GetHX711ZeroOffsetAtPowerOn(void);
int32_t ProcessHX711ValueForFiltering(int32_t);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void Run_App(void)
{

	if(ucFastProcessFlag == 1)
	{
		Run_Fast_Process();
		ucFastProcessFlag = 0;
	}
	else if(ucMediProcessFlag == 1)
	{
		Run_Medi_Process();
		ucMediProcessFlag = 0;
	}
	else if(ucSlowProcessFlag == 1)
	{
		Run_Slow_Process();
		ucSlowProcessFlag = 0;
	}
}

void Run_Fast_Process(void)
{

	/*Read ACS712 Current Sensor*/
	if(ucReadADCRequestFlag == 1)
	{
	  AdcRoutine();
	}
	/*Read HX711*/
	if(ucHX711ReadRequestFlag == 1)
	{
		/*
		 * Read HX711 every alternate 10ms Interrupt
		 * This is because we are using HX711 at 80SPS
		 * rate => it takes 12.5 ms for new reading to
		 * be available
		 * */
		if(0 == ucHX711ReadFlag)
		{
			iHX711RawVal = UX_HX_711_Read();
			iHX711ProcessedVal = ReturnValfromTwosCompl(iHX711RawVal);
			iHX711ProcessedVal = iHX711ProcessedVal / HX711_SCALE;
            iHX711ProcessedVal = iHX711ProcessedVal - (iHX711ZeroOffset);
            //iStrength = iHX711ProcessedVal;
			//ProcessHX711ValueForFiltering(iHX711ProcessedVal);
			iStrength = (ProcessHX711ValueForFiltering(iHX711ProcessedVal));
			ucHX711ReadFlag = 1;
		}
		else
		{
			ucHX711ReadFlag = 0;
		}
	}
	/*Read Encoder Count*/
	if(ucReadEncoderRequestFlag == 1)
	{
		uiCounter = Read_Encoder_count();
	}

    if((int16_t)(uiAdcCh1Reading*1) > 2050 || (int16_t)(uiAdcCh1Reading*1) < 1950){
        ucEmergencySwitchFlag = 0;
    }else{
        ucEmergencySwitchFlag = 1;
    }

	if((ucRunModeRequestFlag == 1) && (ucFpsProcessFlag == 1))
	{
		SendModeInfo(ucModeNo);
		ucFpsProcessFlag = 0;
	}

	if(ucRunModeRequestFlag == 1)
	{
		// Flush the UART RX buffer
		Flush_UART_Receive_Buffer(&huart2);
		RunMode();
	}
	GetMotorSlowAcc();
}

void Run_Medi_Process(void)
{
	if(ucUart2RxIntFlag == 1)
	{
		ucFnCodeToExecute = AckApplicationCmd();
		ucFnCodeReceivedFlg = 1;
		ucUart2RxByteCout = 0;
		ucUart2RxIntFlag = 0;
	}

	if(ucFnCodeReceivedFlg == 1)
	{
		ProcessFnCode(ucFnCodeToExecute);
		ucFnCodeReceivedFlg = 0;
	}

	if(ucRunModeRequestFlag == 0)
	{
		HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
	}
	if (ucStartReducingClutchPWM == 1) {
		if (ucClutchReducingPwmVal > 150) {
			ucClutchReducingPwmVal -= 10;
		} else {
			ucClutchReducingPwmVal -= 1;
		}
		if (ucClutchReducingPwmVal <= 0) {
			ucClutchReducingPwmVal = 0;
			SetBreakResistance(0);
			ucStartReducingClutchPWM = 0;
		}
		SetBreakResistance(ucClutchReducingPwmVal);
	}

}

void Run_Slow_Process(void)
{
	ucUpdatePidFlag = 1;
	if(!ucEncCheckPassedFlag){
		ucEncCheckCount++;
		if(ucEncCheckCount > ENC_CHECK_TIMEOUT_CNT)
		{
			ucEncCheckPassedFlag = ENC_CHECK_ERR;
		}
	}
}


void ProcessFnCode(uint8_t ucFnCode)
{
	switch(ucFnCode)
	{
		case VER:                                //Give Version Info
			SendVersionInfo();
			break;

		case SET_ENC:                            // Set Encoder Offset
			SetEncoderOffset();
			break;

		case NO_OF_REPS:                         // Number of Repetitions
			SetNoOfRepetitions();
			break;

		case RES_W:
			//NOT USED
			break;

		case RES_D:
			SetTargetDynamicSpeed();
			break;

		case ATTACH_INFO:                        // attachment Information
			GetAttachInfo();
			break;

		case CW_RES:
			SetCWResistanceVal();
			break;

		case ACW_RES:
			SetFPSRate();
			break;

		case MIN_MAX_ANG:
			GetMinMaxAngle();
			break;

		case STOP_RST:
			ResetParam();
		ucStartReducingClutchPWM = 1;
            DriveMotor(0);
			SetEncoderOffset();
			ucRunModeRequestFlag = 0;
			break;

		case BLU_DISC:
			//Disconnect BLE
			break;

		case FAST_SPEED:
			if (ucPrevModeNo == 6 || ucPrevModeNo == 7)
			{
				ucTargetSpeedPassive   = FAST_SPEED_PASSIVE;
			}
			else if (ucPrevModeNo == 2 || ucPrevModeNo == 65 || ucPrevModeNo == 16)
			{
				ucTargetSpeedAssistive = FAST_SPEED_ASSISTIVE;
			}
			break;

		case SLW_SPEED:
			if(ucPrevModeNo == 6 || ucPrevModeNo == 7)
			{
				ucTargetSpeedPassive = SLOW_SPEED_PASSIVE;
			}
			else if(ucPrevModeNo == 2 || ucPrevModeNo == 65 || ucPrevModeNo == 16)
			{
				ucTargetSpeedAssistive = SLOW_SPPED_ASSISTIVE;
			}

			break;

		case MED_SPEED:
			if (ucPrevModeNo == 6 || ucPrevModeNo == 7)
			{
				ucTargetSpeedPassive = MEDIUM_SPEED_PASSIVE;
			}
			else if (ucPrevModeNo == 2 || ucPrevModeNo == 65 || ucPrevModeNo == 16)
			{
				ucTargetSpeedAssistive = MEDIUM_SPEED_ASSISTIVE;
			}
			break;

		case THRE_HLD:
			GetThresholdVal();
			if(ucCalibrationFlag)
			{
				SetThreshold(GetThresholdVal());
			}

			break;

		case CURR_LIMIT:

			break;

		case NEW_CALIB:
			ucCalibrationFlag = SET;
			break;

		case OLD_CALIB:
			ucCalibrationFlag = RESET;
			break;

		case DYNM_RES:
            SetBreakResistance(0);
            if (ucModeNo == 255) {
                SetEncoderOffset();
            }
            ucModeNo = 0;
            ucRunModeRequestFlag = 1;
			break;

		case CALIB_MODE:
			ucModeNo = 1;
			SetEncoderOffset();
			SetBreakResistance(0);
			ucRunModeRequestFlag = 1;
			break;

		case ACTIVE_ASSIST:
			SetBreakResistance(0);
            if (ucModeNo == 255) {
                SetEncoderOffset();
            }
            ucModeNo = 2;
			ucRunModeRequestFlag = 1;
			break;

		case ACTIVE_MODE:
			SetBreakResistance(0);
            if (ucModeNo == 255) {
                SetEncoderOffset();
            }
            ucModeNo = 3;
			ucRunModeRequestFlag = 1;
			break;

		case UNITY:
			ucModeNo = 5;
			SetEncoderOffset();
			SetBreakResistance(0);
			ucRunModeRequestFlag = 1;
			break;

		case PASSIVE:
			SetBreakResistance(0);
            if (ucModeNo == 255) {
                SetEncoderOffset();
            }
            ucModeNo = 6;
			ucRunModeRequestFlag = 1;
			break;

		case TRIG_PASSIVE:
			SetBreakResistance(0);
            if (ucModeNo == 255) {
                SetEncoderOffset();
            }
            ucModeNo = 7;
			ucRunModeRequestFlag = 1;
			break;

		case ISOMETRIC:
			ucModeNo = 8;
			SetEncoderOffset();
			SetBreakResistance(0);
			ucRunModeRequestFlag = 1;
			break;

		case ELASTIC:
			SetBreakResistance(0);
            if (ucModeNo == 255) {
                SetEncoderOffset();
            }
            ucModeNo = 9;
			ucRunModeRequestFlag = 1;
			break;

		case ROM:
			ucModeNo = 10;
			SetEncoderOffset();
			SetBreakResistance(0);
			ucRunModeRequestFlag = 1;
			break;

		case STRGTH:
			ucModeNo = 11;
			SetEncoderOffset();
			SetBreakResistance(0);
			ucRunModeRequestFlag = 1;
			break;

		case PAUSE:
			ucModeNo = 12;
            ucStartReducingClutchPWM = 1;
			ucRunModeRequestFlag = 1;
			break;

		case DIAG_MODE:
			ucModeNo = 14;
			SetEncoderOffset();
			SetBreakResistance(0);
			ucRunModeRequestFlag = 1;
			break;

		case TORQ_CALIB:
			ucModeNo = 15;
			SetEncoderOffset();
			SetBreakResistance(0);
			ucRunModeRequestFlag = 1;
			break;

		case ASSIST_RESIST:
			SetBreakResistance(0);
            if (ucModeNo == 255) {
                SetEncoderOffset();
            }
            ucModeNo = 65;
			ucRunModeRequestFlag = 1;
			break;

		case ASSIST_GAME:
			uint16_t uiAns = (uint16_t)(GetDataByte(1));
			 if(uiAns > 500){
				 iMaxAngleVal = uiAns;
				 ucDirectionSenseFlag = POSITIVE;
			 }else{
				 iMinAngleVal = uiAns;
				 ucDirectionSenseFlag = NEGATIVE;
			 }
			 ucModeNo = 16;
			 SetEncoderOffset();
			 SetBreakResistance(0);
			 ucGameAssistModeCplt = 0;
			 ucRunModeRequestFlag = 1;
			 break;

		case ENC_CHECK:
			if (ERROR == CheckForEncoderConnectionAtPowerOn()) {
				EncoderCal(1);
			} else {
				EncoderCal(0);
			}
			break;

		case BTLD_RST:
			NVIC_SystemReset();
			break;


		default:

			break;
	}

}



void RunMode()
{

#ifdef DEBUG_UART1_N
	DisplayADCRead((ucModeNo));
	HAL_UART_Transmit(&huart1,"ucModeNo: ",10,100);
	HAL_UART_Transmit(&huart1,&ucDisplayBuff,5,100);
	HAL_UART_Transmit(&huart1,"\r\n",4,100);
#endif

if(ucModeNo == 0)      //Dynamic Resistance Mode
{
//	SetBreakResistance(0);
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	//Calculate_Torque
	//ucClutchReducingPwmVal = ucDynamicResistancePwmVal;
	GetMotorAcc();
	DynamicResistanceMode();
	CountRep(FALSE);
	TempStrength = ucEmergencySwitchFlag;
//	SendModeInfo(ucModeNo);
}
else if(ucModeNo == 1) //CALIB_MODE
{
//	SetBreakResistance(0);
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	//Calculate_Torque
	//ucClutchReducingPwmVal = ucAssessmentPwm;
	if(uiRepCount!=0)
		CountRep(FALSE);
	GetMotorAcc();
	RangeStrenghtCalibMode();
//	SendModeInfo(ucModeNo);

}
else if(ucModeNo == 2) //ACTIVE_ASSIST
{
	//ResetParam();
	ucPrevModeNo = 2;
	//SetBreakResistance(0);
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	//Calculate_Torque
	//ucClutchReducingPwmVal = ucDynamicResistancePwmVal;
	GetMotorAcc();
	CountRep(TRUE);
	AssistiveMode();
	CheckEndRange();
	TempStrength = CheckStrenghtAssistive();
	if(ucOverloadFlag == 1) TempStrength == 2;
//	SendModeInfo(ucModeNo);

}
else if(ucModeNo == 3) //ACTIVE_MODE
{
	//SetBreakResistance(0);
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	//Calculate_Torque
	if (iStrength > (iTorqueOffset + iTorqueTresh + 10))
		DriveMotor(-iStallPwm);
	else if (iStrength < (iTorqueOffset - iTorqueTresh - 10))
		DriveMotor(iStallPwm);

	if(ucDirectionSenseFlag == POSITIVE)
	{
		SetBreakResistance(ucCluctchPWM);
		ucClutchReducingPwmVal = ucCluctchPWM;
	}
	else if(ucDirectionSenseFlag == NEGATIVE)
	{
		SetBreakResistance(ucReverseClutchPWM);
		ucClutchReducingPwmVal = ucReverseClutchPWM;
	}

	GetMotorAcc();
//	SendModeInfo(ucModeNo);
	CountRep(FALSE);;
	TempStrength = ucEmergencySwitchFlag;
}
else if(ucModeNo == 4) //?
{
	SetBreakResistance(ucCluctchPWM);
    ucClutchReducingPwmVal = ucCluctchPWM;
}
else if(ucModeNo == 5) //UNITY
{
	//SetBreakResistance(0);
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	//Calculate_Torque
	SetBreakResistance(ucCluctchPWM);
	ucClutchReducingPwmVal = ucCluctchPWM;
	GetMotorAcc();
//	SendModeInfo(ucModeNo);
}
else if(ucModeNo == 6) //PASSIVE
{

	ucPrevModeNo = 6;
	//SetBreakResistance(0);
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	//Calculate_Torque
	if(NEGATIVE == ucDirectionSenseFlag)
	{
		SetBreakResistance(ucReverseClutchPWM);
        ucClutchReducingPwmVal = ucReverseClutchPWM;
	}
	else if(POSITIVE == ucDirectionSenseFlag)
	{
		SetBreakResistance(ucCluctchPWM);
		ucClutchReducingPwmVal = ucCluctchPWM;
	}

#ifdef DEBUG_UART1_N
		DisplayADCRead((ucCluctchPWM));
		HAL_UART_Transmit(&huart1,"ucCluctchPWM: ",14,100);
		HAL_UART_Transmit(&huart1,&ucDisplayBuff,5,100);
		HAL_UART_Transmit(&huart1,"\r\n",4,100);
#endif

	GetMotorAcc();
	CountRep(TRUE);
	PassiveMode();
	CheckEndRange();
	TempStrength = CheckStrenghtPassive();
	if(ucOverloadFlag == 1) TempStrength = 2;
//	SendModeInfo(ucModeNo);
}
else if(ucModeNo == 7) //TRIG_PASSIVE
{
	//ResetParam();
	ucPrevModeNo = 7;
//	SetBreakResistance(0);
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	//Calculate_Torque
	if(NEGATIVE == ucDirectionSenseFlag)
	{

		//HAL_UART_Transmit(&huart2,(uint8_t*)"NEG\r\n",1,100);
		SetBreakResistance(ucReverseClutchPWM);
        ucClutchReducingPwmVal = ucReverseClutchPWM;
	}
	else if(POSITIVE == ucDirectionSenseFlag)
	{
		//HAL_UART_Transmit(&huart2,(uint8_t*)"POS\r\n",1,100);
		SetBreakResistance(ucCluctchPWM);
		ucClutchReducingPwmVal = ucCluctchPWM;
	}	GetMotorAcc();
	//current_read();
	CountRep(TRUE);
	TriggeredPassiveMode();
	CheckEndRange();
	TempStrength = CheckStrenghtPassive();
	if(ucOverloadFlag == 1) TempStrength = 2;
//	SendModeInfo(ucModeNo);
}
else if(ucModeNo == 8) //ISOMETRIC
{
//	SetBreakResistance(0);
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	ucCluctchPWM = 255;
	SetBreakResistance(ucCluctchPWM);
	ucClutchReducingPwmVal = ucCluctchPWM;
	uiMotorPWM = 0;
	DriveMotor(uiMotorPWM);
	//Calculate_Torque
	GetMotorAcc();
	TempStrength = ucEmergencySwitchFlag;
//	SendModeInfo(ucModeNo);
}
else if(ucModeNo == 9) //ELASTIC
{
	//ResetParam();
	//SetBreakResistance(0);
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	//Calculate_Torque
	SetBreakResistance(ucDynamicResistancePwmVal);
    ucClutchReducingPwmVal = ucDynamicResistancePwmVal;
	GetMotorAcc();
	//current_read()
	CountRep(TRUE);
	ElasticMode();
	TempStrength = ucEmergencySwitchFlag;
//	SendModeInfo(ucModeNo);
}
else if(ucModeNo == 10) //ROM
{
	SetBreakResistance(0);
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	//Calculate_Torque
	//ucClutchReducingPwmVal = ucAssessmentPwm;
	GetMotorAcc();
	RomAssessment();
//	SendModeInfo(ucModeNo);

}
else if(ucModeNo == 11) //ROM - STRENGTH
{
//	SetBreakResistance(0);
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	//Calculate_Torque
	GetMotorAcc();
	CountRep(FALSE);
	StrenghtAssessement();
//	SendModeInfo(ucModeNo);
}
else if(ucModeNo == 12)  //Pause
{
	//SetBreakResistance(0);
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	DriveMotor(0);
//	SendModeInfo(ucModeNo);
}
else if(ucModeNo == 14) //DIAG_MODE
{
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	ucCluctchPWM = 255;
	SetBreakResistance(ucCluctchPWM);
	ucClutchReducingPwmVal = ucCluctchPWM;
	GetMotorAcc();
	//Current Read
	CountRep(TRUE);
	PassiveMode();
	CheckEndRange();
	TempStrength = CheckStrenghtPassive();
//	SendModeInfo(ucModeNo);
}
else if(ucModeNo == 15) //TORQ_CALIB
{
	ucCluctchPWM = 255;
	SetBreakResistance(ucCluctchPWM);
    ucClutchReducingPwmVal = ucCluctchPWM;
	DriveMotor(0);
	GetMotorAcc();
//	SendModeInfo(ucModeNo);

}
else if(ucModeNo == 65) //ASSIST_RESIST
{
	//if (force_stop)
	//		reset_params();
	ucPrevModeNo = 65;
	//SetBreakResistance(0);
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	//ucClutchReducingPwmVal = ucDynamicResistancePwmVal;
	GetMotorAcc();
	//Current Read
	CountRep(TRUE);
	AssistiveResistiveMode();
	CheckEndRange();
	TempStrength = CheckStrenghtAssistive();
	if(ucOverloadFlag == 1) TempStrength = 2;
//	SendModeInfo(ucModeNo);
}

else if(ucModeNo == 16) //ASSIST_GAME
{
	if(!ucGameAssistModeCplt)
	{
	ucPrevModeNo = 16;
	//ResetParam();
	//ucPrevModeNo = 2;
	//SetBreakResistance(0);
	iEncoderPositionCurr = GetEncoderPositionInDegrees();
	//Calculate_Torque
	//ucClutchReducingPwmVal = ucDynamicResistancePwmVal;
	GetMotorAcc();
	//if(!ucGameAssistModeCplt)
		CountRep(TRUE);
	AssistiveMode();
	CheckEndRange();
	TempStrength = CheckStrenghtAssistive();
//	SendModeInfo(ucModeNo);
	}else{
		ResetParam();
		SetBreakResistance(0);
		DriveMotor(0);
		SetEncoderOffset();
		ucRunModeRequestFlag = 0;
	}

}

}



void SetNoOfRepetitions(void)
{
	uiNoOfRepetitions = GetDataByte(1) - 500;
}


void GetAttachInfo(void)
{
	if(GetDataByte(1) == 600)
	{
		ucArmDeviceFrontFlag = 0;
	}
	else
	{
		ucArmDeviceFrontFlag = 1;
	}

	uiAttachment = GetDataByte(2);
//	SetTargetDynamicSpeed();
	if(!ucCalibrationFlag)
		SetThreshold(uiAttachment);

}


void SetTargetDynamicSpeed(void)
{
	ucTargetSpeedDynamic = GetDataByte(1);
	ucTargetSpeedDynamic = ucTargetSpeedDynamic - 500;

#if 0
	if (uiAttachment <= 500)
		ucTargetSpeedDynamic = 10;
	else if (uiAttachment == 600)
		ucTargetSpeedDynamic = 15;
	else if (uiAttachment == 700)
		ucTargetSpeedDynamic = 20;
	else
		ucTargetSpeedDynamic = 25;
#endif
}


void SetThreshold(uint16_t uiattachment)
{

	if(ucArmDeviceFrontFlag)
	{
		uiMoveCW = 499;
		uiMoveCCW = 498;
	}
	else
	{
		uiMoveCW = 498;
		uiMoveCCW = 499;
	}
	iMotorSpped = 255;

	if (!ucCalibrationFlag) {
		if(uiattachment == 400)
		{
			if(ucArmDeviceFrontFlag)
				iTorqueTresh = 4;
			else
				iTorqueTresh = 4;
		}
		if(uiattachment == 500)
		{
			if(ucArmDeviceFrontFlag)
				iTorqueTresh = 10;
			else
				iTorqueTresh = 8;
		}
		else if(uiattachment == 600)
		{
			if(ucArmDeviceFrontFlag)
				iTorqueTresh = 25;
			else
				iTorqueTresh = 22;
		}
		else if(uiattachment == 700)
		{
			if(ucArmDeviceFrontFlag)
				iTorqueTresh = 45;
			else
				iTorqueTresh = 25;
		}
		else if(uiattachment == 800)
		{
			if(ucArmDeviceFrontFlag)
				iTorqueTresh = 75;
			else
				iTorqueTresh = 55;
		}
		else if(uiattachment  == 900)
		{
			if(ucArmDeviceFrontFlag)
				iTorqueTresh = 140;
			else
				iTorqueTresh = 90;
		}
	}
	else
		iTorqueTresh = uiattachment;
}

void SetCWResistanceVal(void)
{
	ucDynamicResistancePWM = ((uint8_t)(GetDataByte(1) - 500));
	ucDynamicResistancePwmVal = ucDynamicResistancePWM;
	ucCluctchPWM = ucDynamicResistancePWM;
	ucDynamicResistanceCCWPWM = ((uint8_t)(GetDataByte(2) - 500));
	ucReverseClutchPWM = ucDynamicResistanceCCWPWM;
#ifdef DEBUG_UART1_N
	HAL_UART_Transmit(&huart1,"ucCluctchPWM : ",15,100);
	DisplayADCRead((ucDynamicResistancePWM));
	HAL_UART_Transmit(&huart1,&ucDisplayBuff,10,100);
	HAL_UART_Transmit(&huart1,"\r\n",4,100);

	HAL_UART_Transmit(&huart1,"ucReverseClutchPWM : ",21,100);
	DisplayADCRead((ucReverseClutchPWM));
	HAL_UART_Transmit(&huart1,&ucDisplayBuff,10,100);
	HAL_UART_Transmit(&huart1,"\r\n",4,100);
#endif
}

void SetCCWResistanceVal(void)
{
	ucReverseClutchPWM = ((uint8_t)(GetDataByte(1) - 500));
}

void SetFPSRate(void)
{
	ucRequiredFpsRate = ((uint8_t)(GetDataByte(1) - 500));
#ifdef DEBUG_UART1_N
	HAL_UART_Transmit(&huart1,"FPS : ",6,100);
	DisplayADCRead((ucRequiredFpsRate));
	HAL_UART_Transmit(&huart1,&ucDisplayBuff,5,100);
	HAL_UART_Transmit(&huart1,"\r\n",4,100);
#endif
}

void GetMinMaxAngle(void)
{
	iMinAngleVal = (uint16_t)(GetDataByte(1));
	iMaxAngleVal = (uint16_t)(GetDataByte(2));

#ifdef DEBUG_UART1_N
		HAL_UART_Transmit(&huart1,"iMaxAngleVal: ",14,100);
		DisplayADCRead((iMaxAngleVal));
		HAL_UART_Transmit(&huart1,&ucDisplayBuff,10,100);
		HAL_UART_Transmit(&huart1,"\r\n",4,100);

		HAL_UART_Transmit(&huart1,"iMinAngleVal: ",14,100);
		DisplayADCRead((iMinAngleVal));
		HAL_UART_Transmit(&huart1,&ucDisplayBuff,10,100);
		HAL_UART_Transmit(&huart1,"\r\n",4,100);

#endif
}


uint16_t GetThresholdVal(void)
{
	uiThreshOne = GetDataByte(1);
	uiThreshTwo = GetDataByte(2);

	return ((uiThreshOne*1000)+(uiThreshTwo));

}

void GetMotorSlowAcc(void) {
	iEncoderSpeedCurrSlow = iEncoderValueInPrecisionCurr - iEncoderValueInPrecisionPrevSlow;

	if(iEncoderSpeedCurrSlow < 0)
	{
		iEncoderSpeedCurrSlow = iEncoderSpeedCurrSlow * (-1);
	}

	iEncoderValueInPrecisionPrevSlow = iEncoderValueInPrecisionCurr;
}

void GetMotorAcc(void)
{
	iEncoderSpeedCurr = iEncoderValueInPrecisionCurr - iEncoderValueInPrecisionPrev;
	//iEncoderSpeedCurr = ((iEncoderPositionCurr - iEncoderPositionPrev));

	if(iEncoderSpeedCurr < 0)
	{
		iEncoderSpeedCurr = iEncoderSpeedCurr * (-1);
	}

/*
	iEncoderAccCurr = (iEncoderSpeedCurr - iEncoderSpeedPrev) ;
	if(iEncoderAccCurr < 0)
	{
		iEncoderAccCurr = iEncoderAccCurr *(-1);
	}
*/

	iEncoderValueInPrecisionPrev = iEncoderValueInPrecisionCurr;
	iEncoderSpeedPrev = iEncoderSpeedCurr;

}


int16_t CheckVarLimit(int16_t uiVar, int16_t uiLowLim, int16_t uiHighLim)
{
	if (uiVar > uiHighLim)
	{
		uiVar = uiHighLim;
	}
	else if (uiVar < uiLowLim)
	{
		uiVar = uiLowLim;
	}
	return uiVar;
}


int16_t MapVar(int16_t in_value, int16_t in_min, int16_t in_max, int16_t out_min, int16_t out_max)
{
	return (int16_t)((in_value - in_min) * (out_max - out_min) / (in_max - in_min) + out_min);
}

void ResetParam(void)
{
	iEncoderPositionCurr = 500;
	iEncoderPositionPrev = 500;

	iEncoderSpeedCurr = 0;
	iEncoderSpeedPrev = 0;

	iEncoderAccCurr = 0;
	iEncoderAccPrev = 0;

	ucAssessmentCase = 0U;

	ucCountRepCase = 0;
	uiRepCount = 0;

	//	brake_val = 255;
	uiMotorPWM = 0;
	//	prev_motor_pwm = 0;
	ucCluctchPWM = 0U;

	ucPrevModeNo = 0U;
	ucModeNo = 255;
	ucTriggerPassCase = 0;

	ucDynamicResistancePWM = 0U;
	ucReverseClutchPWM = 0U;

	ucIsReverseFlag = FALSE;


	ucTargetSpeedAssistive = MEDIUM_SPEED_ASSISTIVE;
	ucTargetSpeedPassive   = MEDIUM_SPEED_PASSIVE;

	ucDirectionSenseFlag = POSITIVE;

	iMaxAngleVal = 500;
	iMinAngleVal = 500;

}

int32_t GetHX711ZeroOffsetAtPowerOn(void)
{
	uint8_t uSampleSize = 100;
	int32_t iRetVal = 0;
	int32_t iSum = 0;
	int32_t iSampleArray[uSampleSize];
	int32_t iReadValue = 0;
	for (uint8_t ucLoop = 0;ucLoop < uSampleSize; ucLoop++ )
	{
		iReadValue = UX_HX_711_Read();
        iReadValue = ReturnValfromTwosCompl(iReadValue);
        iReadValue = iReadValue / HX711_SCALE;
        iSampleArray[ucLoop] = ProcessHX711ValueForFiltering(iReadValue);
        iSum = iSum + iSampleArray[ucLoop];
		HAL_Delay(10);
	}
    HAL_Delay(100);
    iRetVal = (int32_t)(iSum/uSampleSize);
//    HAL_UART_Transmit(&huart2,"ABCD",4,100);
//    DisplayADCRead((int32_t)(iRetVal));
//    HAL_UART_Transmit(&huart2,&ucDisplayBuff,15,100);
//    HAL_UART_Transmit(&huart2,"\r\n",2,100);
    return (iRetVal);
}

int32_t ProcessHX711ValueForFiltering(int32_t iVal)
{
	iHX711FilteredVal_Curr = iVal;
	if (abs(iHX711FilteredVal_Curr - iHX711FilteredVal_Prev) > HX711_READ_SPIKE_THRESHOLD) {
		// Spike detected, return previous valid reading
		iHX711FilteredVal = iHX711FilteredVal_Prev;
	} else {
		// No spike, return current reading
		iHX711FilteredVal = iHX711FilteredVal_Curr;
	}
	iHX711FilteredVal_Prev = iHX711FilteredVal;
	return iHX711FilteredVal;
}

uint8_t CheckForEncoderConnectionAtPowerOn()
{
	HAL_UART_Transmit(&huart1,(uint8_t*)"CheckForEncoderConnectionAtPowerOn\r\n",36,100);
	uint8_t ucEncoderCheckRunning = TRUE;
	uint8_t ucHalfRotCmplt = 0;
	uint8_t ucRetval = 0;
	int16_t iMaxAngleValLoc = 520;
	//iMinAngleVal = 400;
	ucMilliSecondsCount = 0;
	uiMotorPWM = 125;
	ucTargetSpeedPassive = SLOW_SPEED_PASSIVE;

	SetEncoderOffset();
    DriveMotor(-1.0 * uiMotorPWM);
    SetBreakResistance(255);

	while(ucEncoderCheckRunning){
		iEncoderPositionCurr = GetEncoderPositionInDegrees();

		if(iEncoderPositionCurr >= (iMaxAngleValLoc)){
			DriveMotor(uiMotorPWM);
			ucHalfRotCmplt = TRUE;
			ucMilliSecondsCount = 0;
		}
		if((ucHalfRotCmplt)&&(iEncoderPositionCurr <= 500)){
			DriveMotor(0);
			SetBreakResistance(0);
			ucMilliSecondsCount = 0;
			ucEncoderCheckRunning = FALSE;
			ucRetval = SUCCESS;
		}
		if(ucMilliSecondsCount > ENCODER_CHECK_INTERVAL_IN_SEC){
			DriveMotor(0);
			SetBreakResistance(0);
			ucEncoderCheckRunning = FALSE;
			ucMilliSecondsCount = 0;
			ucRetval = ERROR;
		}
	}
	return ucRetval;
}
/* USER CODE END 0 */
