/*
 * adc_user.h
 *
 *  Created on: Dec 22, 2023
 *      Author: Admin
 */

#ifndef INC_ADC_USER_H_
#define INC_ADC_USER_H_


/* Includes ------------------------------------------------------------------*/


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

extern uint16_t uiAdcReadBuffer[];
extern uint16_t uiAdcCh0Buffer[];
extern uint16_t uiAdcCh1Buffer[];
extern uint16_t uiAdcCh0Reading;
extern uint16_t uiAdcCh1Reading;
extern uint8_t ucAdcConvCmpltFlag;
extern uint16_t uiAdcCh0MilliVolts;
extern uint16_t uiAdcCh1MilliVolts;
extern float fMotorCurrentVal;
extern float fMotorCurrentLimitVal;
extern uint8_t ucReadADCRequestFlag;
extern uint8_t ucDisplayBuff[];
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */



/* Exported functions prototypes ---------------------------------------------*/


/* USER CODE BEGIN EFP */
extern void ReadAdcDMA(void);
extern void FilterAdcRead(void);
extern void SortAdcReadBuffer(void);
extern void AdcRoutine(void);
extern void ConvertMvToCurrent(void);
extern void DisplayADCRead(int32_t uiVar);
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/


/* USER CODE BEGIN Private defines */
#define ADC_BUFF        (10)
#define ADC_CH0
#define ADC_CH1
#define ADC_VOLT_FACT    (0.805)
#define CURR_ZERO_READ   (1600)
#define CURR_SENSITIVITY (66)
/* USER CODE END Private defines */

#endif /* INC_ADC_USER_H_ */
