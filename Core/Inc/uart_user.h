/*
 * uart_user.h
 *
 *  Created on: Dec 20, 2023
 *      Author: Admin
 */

#ifndef INC_UART_USER_H_
#define INC_UART_USER_H_

/* Includes ------------------------------------------------------------------*/


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern uint8_t ucUart2RxData;
extern uint8_t ucUart2RxBuff[];
extern uint8_t ucUart2RxIntFlag;
extern uint8_t ucNewLine[2];
extern uint8_t ucUart2RxByteCout;
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */



/* Exported functions prototypes ---------------------------------------------*/
extern void Flush_UART_Receive_Buffer(UART_HandleTypeDef *huart);

/* USER CODE BEGIN EFP */
extern uint8_t AckApplicationCmd(void);
extern void SendVersionInfo(void);
extern void EncoderCal(uint8_t ucBytenum);
extern uint16_t GetDataByte(uint8_t ucBytenum);
extern void SendModeInfo(uint8_t ucModeNum);
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/


/* USER CODE BEGIN Private defines */
#define EOC				(0x25)               // '%'   : End Of Command
#define SOC             (0x24)               // '$'   : Start Of Command
#define VER             (0x23)               // '#'   : Version Info
#define BLU_DISC        (0x3A)               // ':'   : Disconnect Bluetooth
#define OLD_CALIB       (0x7E)               // '~'   : Old Calibration
#define NEW_CALIB       (0x27)               // '''   : New Calibration
#define CURR_LIMIT      (0x21)               // '!'   : Current Limit
#define TORQ_CALIB      (0x79)               // 'y'   : Torque calibration Mode
#define DIAG_MODE       (0x78)               // 'x'   : Diagnostic Mode
#define PAUSE           (0x76)               // 'v'   : PAUSE
#define STRGTH          (0x75)               // 'u'   : Strength assessment
#define ROM             (0x74)               // 't'   : Rom Assessment
#define ELASTIC         (0x73)               // 's'   : Elastic Mode
#define ISOMETRIC       (0x72)               // 'r'   : Isometric Mode
#define TRIG_PASSIVE    (0x71)               // 'q'   : Triggered Passive MOde
#define PASSIVE         (0x70)               // 'p'   : Passive Mode
#define UNITY           (0x6F)               // 'o'   : Unity Games
#define ACTIVE_MODE     (0x6D)               // 'm'   : Active Mode / Game Mode
#define ACTIVE_ASSIST   (0x6C)               // 'l'   : Active Assist Mode
#define CALIB_MODE      (0x6B)               // 'k'   : Calibration Mode
#define DYNM_RES        (0x6A)               // 'j'   : Dynamic Resistance Mode
#define THRE_HLD        (0x5E)               // '^'   : Threshold
#define SLW_SPEED       (0x2D)               // '-'   : Slow Speed
#define MED_SPEED       (0x5F)               // '_'   : Medium Speed
#define FAST_SPEED      (0x2B)               // '+'   : Fast Speed
#define STOP_RST        (0x7A)               // 'z'   : Stop/Reset
#define MIN_MAX_ANG     (0x66)               // 'f'   : Min and Max angle
#define ACW_RES         (0x40)               // '@'   : Anti Clock Wise Resistance
#define CW_RES          (0x65)               // 'e'   : Clock Wise Resistance
#define RES_N           (0x6E)
#define RES_D           (0x64)               // 'd'   : used for target speed in dynamic mode
#define RES_W           (0x77)
#define SET_ENC         (0x61)               // 'a'   : Set encoder offset
#define NO_OF_REPS      (0x62)               // 'b'   : Number of Repetitions
#define ATTACH_INFO     (0x63)               // 'c'   : Attachment Information
#define ASSIST_RESIST   (0x41)               // 'A'   : Assist Resistive Mode
#define ASSIST_GAME     (0x47)               // 'G'   : Assist Game Mode Left
#define ENC_CHECK       (0x48)               // 'H'   : Encoder Check Command
#define BTLD_RST        (0x52)               // 'R'   : Reset for Boot-loader Application

#define SOC_BYTENUM        (0)
#define FN_CODE_BYTENUM    (1)
#define BYTECNT_BYTENUM    (2)
#define BUFF_SIZE          (25)
//#define DEBUG_UART1
//#define DEBUG_UART
/* USER CODE END Private defines */




#endif /* INC_UART_USER_H_ */
