/*
 * Cluch_Brake_Interface.h
 *
 *  Created on: Dec 20, 2023
 *      Author: Admin
 */

#ifndef INC_CLUCH_BRAKE_INTERFACE_H_
#define INC_CLUCH_BRAKE_INTERFACE_H_

/* Includes ------------------------------------------------------------------*/


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */


/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */



/* Exported functions prototypes ---------------------------------------------*/


/* USER CODE BEGIN EFP */
extern void UX_Cluch_Break_Init(void);
extern int16_t GetEncoderPositionInDegrees(void);
extern void SetBreakResistance(uint8_t ucResVal);
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/


/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#endif /* INC_CLUCH_BRAKE_INTERFACE_H_ */
