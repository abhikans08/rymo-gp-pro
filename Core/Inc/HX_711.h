/*
 * HX_711.h
 *
 *  Created on: Dec 20, 2023
 *      Author: Admin
 */

#ifndef INC_HX_711_H_
#define INC_HX_711_H_
#define BYTECOUNT          (24)
#define HX711_SCALE        (200)
/* Includes ------------------------------------------------------------------*/


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern uint8_t ucNewHxDataFlag;
extern uint8_t ucStartHxReadFlag;
extern uint8_t ucHX711ReadRequestFlag;
extern uint8_t ucHX711ReadFlag;
extern int32_t iHX711RawVal;
extern int32_t iHX711ProcessedVal;
extern int32_t iHX711FilteredVal;
extern int32_t iHX711FilteredVal_Curr;
extern int32_t iHX711FilteredVal_Prev;
extern float fCalculatedTorque ;
extern uint8_t ucHX711DispBuff[];
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */



/* Exported functions prototypes ---------------------------------------------*/


/* USER CODE BEGIN EFP */
extern void UX_HX_711_Init(void);
extern void UX_HX_711_Calib(void);
extern int32_t UX_HX_711_Read(void);
extern int32_t ReturnValfromTwosCompl(int32_t iVal);
extern float calculatedTorque(int32_t iVal);
extern void DisplayHX711Read(int32_t uiVar);
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/


/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#endif /* INC_HX_711_H_ */
