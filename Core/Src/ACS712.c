/*
 * ACS712.c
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
float fMotorCurrentVal = 0.0;
float fMotorCurrentLimitVal = 8.8;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */
void ConvertMvToCurrent(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void ConvertMvToCurrent(void)
{
	fMotorCurrentVal = ((CURR_ZERO_READ)-(uiAdcCh0MilliVolts));
	fMotorCurrentVal = fMotorCurrentVal / (CURR_SENSITIVITY);
//	fMotorCurrentVal = fMotorCurrentVal - 1.7;
//	fMotorCurrentVal = fMotorCurrentVal / 1.8;
//	fMotorCurrentVal = fMotorCurrentVal * 1.12;


}
/* USER CODE END 0 */
