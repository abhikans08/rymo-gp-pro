/*
 * Encoder_Interface.h
 *
 *  Created on: Dec 20, 2023
 *      Author: Admin
 */

#ifndef INC_ENCODER_INTERFACE_H_
#define INC_ENCODER_INTERFACE_H_

/* Includes ------------------------------------------------------------------*/


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern volatile int32_t uiCounter;
extern uint8_t ucReadEncoderRequestFlag;
extern uint16_t uiLowRange;
extern uint16_t uiHighRange;
extern uint8_t ucPwmRunningFlag;

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */



/* Exported functions prototypes ---------------------------------------------*/


/* USER CODE BEGIN EFP */
extern void UX_Encoder_Init(void);
extern int32_t Read_Encoder_count(void);
extern void SetEncoderOffset(void);
extern int16_t GetEncoderPositionInDegrees(void);
extern void DriveMotor(int16_t iCount);
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/


/* USER CODE BEGIN Private defines */
//#define CAP_INT
#define ENC_CPR                     (4000)
#define ENC_RES_DEG                 (360/ENC_CPR)
#define CAP_INT
#define ENCODER_OFFSET              (32768)
//#define NEW_MOTOR_DRIVER
/* USER CODE END Private defines */

#endif /* INC_ENCODER_INTERFACE_H_ */
