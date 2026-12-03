/*
 * Application.h
 *
 *  Created on: Dec 20, 2023
 *      Author: Admin
 */

#ifndef INC_APPLICATION_H_
#define INC_APPLICATION_H_

/* Includes ------------------------------------------------------------------*/


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern int16_t iMotorSpped;
extern uint8_t ucFnCodeReceivedFlg;
extern uint8_t ucRunModeRequestFlag;
extern int16_t ucDynamicResistancePwmVal;
extern uint8_t ucUpdatePidFlag;
extern uint8_t ucTargetSpeedDynamic;
extern int16_t iEncoderSpeedCurr;
extern uint8_t ucCluctchPWM;
extern int16_t iEncoderPositionCurr;
extern int16_t iEncoderPositionPrev;
extern int16_t iEncoderSpeedCurrSlow;
extern int16_t iEncoderSpeedPrev;
extern int16_t iEncoderAccCurr;
extern int16_t iEncoderAccPrev;
extern int16_t iMaxAngleVal;
extern int16_t iMinAngleVal;
extern int16_t iTorqueTresh;
extern int16_t iTorqueOffset;
extern int32_t iStrength;
extern uint8_t ucAssessmentPwm;
extern uint16_t uiRepCount;
extern uint8_t ucPrevModeNo;
extern int16_t ucDynamicResistancePWM;
extern int16_t ucDynamicResistanceCCWPWM;
extern uint8_t ucReverseClutchPWM;
extern uint8_t ucTargetSpeedAssistive;
extern uint8_t ucTargetSpeedPassive;
extern uint8_t ucModeNo;
extern int16_t uiMotorPWM;
extern uint16_t uiAttachment;
extern uint16_t uiMoveCW;
extern uint16_t uiMoveCCW;
extern uint8_t ucTriggerPassCase;
extern int16_t TempStrength;
extern uint16_t uiOffset;
extern uint8_t ucVerInfo;
extern uint8_t ucRepUpdateFlag;
extern uint8_t ucIsReverseFlag;
extern uint16_t uiNoOfRepetitions;
extern uint8_t ucAssessmentCase;
extern uint8_t ucCountRepCase;
extern uint16_t uiMaxAngleValArray[];
extern uint16_t uiMinAngleValArray[];

extern uint8_t ucDirectionSenseFlag;
extern uint8_t ucPostitiveExtremeDetectFlag;
extern uint8_t ucNegativeExtremeDetectFlag;
extern uint8_t uchalfRotationCpltFlag;
extern uint8_t ucFullRotationCpltFlag;

extern int32_t iEncoderValueInPrecisionCurr;
extern int32_t iEncoderValueInPrecisionPrev;
extern int32_t iEncoderValueInPrecisionPrevSlow;

extern int32_t iHX711ZeroOffset;
extern int16_t ucClutchReducingPwmVal;
extern uint8_t ucStartReducingClutchPWM;
extern uint8_t ucEmergencySwitchFlag;
extern uint8_t ucOverloadFlag;
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */



/* Exported functions prototypes ---------------------------------------------*/


/* USER CODE BEGIN EFP */
extern void Run_App(void);
extern void DynamicResistanceMode(void);
extern void RangeStrenghtCalibMode(void);
extern int16_t CheckVarLimit(int16_t uiVar, int16_t uiLowLim, int16_t uiHighLim);
extern int16_t MapVar(int16_t in_value, int16_t in_min, int16_t in_max, int16_t out_min, int16_t out_max);

extern void CheckEndRange();
extern void AssistiveMode();
extern int16_t CheckStrenghtAssistive();
extern void ElasticMode();
extern void RomAssessment();
extern void StrenghtAssessement();
extern void AssistiveResistiveMode();
extern int16_t CheckStrenghtPassive();
extern void TriggeredPassiveMode();
extern void PassiveMode(void);
extern void CountRep(uint8_t ucBool);
extern void GetMotorAcc(void);
extern void GetMotorSlowAcc(void);
extern void AssistiveGamingMode(void);
extern int32_t GetHX711ZeroOffsetAtPowerOn(void);
extern uint8_t CheckForEncoderConnectionAtPowerOn();
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/


/* USER CODE BEGIN Private defines */
#define VER_INFO               (0x31)
#define READ_OFFSET            (500)

#define SLOW_SPEED_PASSIVE     (2)
#define MEDIUM_SPEED_PASSIVE   (3)
#define FAST_SPEED_PASSIVE     (4)

#define SLOW_SPPED_ASSISTIVE   (2)
#define MEDIUM_SPEED_ASSISTIVE (3)
#define FAST_SPEED_ASSISTIVE   (4)

#define NEW_PROTO
#define REP_COUNT_NEW_ALGO

#define HX711_READ_SPIKE_THRESHOLD   (10000)
/* USER CODE END Private defines */

#endif /* INC_APPLICATION_H_ */
