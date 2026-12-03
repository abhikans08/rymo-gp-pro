/*
 * ESP_BLE.c
 *
 *  Created on: Dec 20, 2023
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
uint8_t ucEchoOffCommand[]="ATE0\r\n";
uint8_t ucBleRestartCommand[]="AT+RST\r\n";
uint8_t ucBleInitCommand[]="AT+BLEINIT=2\r\n";    //INit as Server
uint8_t ucBleAddCommand[] ="AT+BLEADDR\r\n";
uint8_t ucBleNameCommand[]="AT+BLENAME=\"MOBI_L\"\r\n";
uint8_t ucBleParamCommand[]="AT+BLESCANPARAM\r\n";
uint8_t ucBleScanCommand[]="AT+BLESCAN\r\n";
uint8_t ucBleRespCommand[]="AT+BLESCANRSPDATA\r\n";
uint8_t ucBleAdvParamCommand[]="AT+BLEADVPARAM\r\n";
uint8_t ucBleAdvDataCommand[]="AT+BLEADVDATA\r\n";
uint8_t ucBleSetAdvDataCommand[]="AT+BLEADVDATAEX\r\n";
uint8_t ucBleAdvStartCommand[]="AT+BLEADVSTART\r\n";
uint8_t ucBleAdvStopCommand[]="AT+BLEADVSTOP\r\n";
uint8_t ucBleConnEstCommand[]="AT+BLECONN\r\n";
uint8_t ucBleConnParamCommand[]="AT+BLECONNPARAM\r\n";
uint8_t ucBleDiscCommand[]="AT+BLEDISCONN\r\n";
uint8_t ucBleDtlenCommand[]="AT+BLEDATALEN\r\n";
uint8_t ucBleMtulenCommand[]="AT+BLECFGMTU\r\n";
uint8_t ucGATTSerCreateComand[]="AT+BLEGATTSSRVCRE\r\n";
uint8_t ucGAATTSSerStartCommand[]="AT+BLEGATTSSRVSTART\r\n";
uint8_t ucGATTSSerStopCommand[]="AT+BLEGATTSSRVSTOP\r\n";
uint8_t ucGATTSDiscSerCommand[]="AT+BLEGATTSSRV\r\n";
uint8_t ucGATTSDiscCharCommand[]="AT+BLEGATTSCHAR\r\n";
uint8_t ucGATTSNotifyCommand[]="AT+BLEGATTSNTFY\r\n";
uint8_t ucGATTSIndicateCommand[]="AT+BLEGATTSIND\r\n";
uint8_t ucGATTSSetCharCommand[]="AT+BLEGATTSSETATTR\r\n";
uint8_t ucGATTSCDiscPriSerCommand[]="AT+BLEGATTCPRIMSRV\r\n";
uint8_t ucGATTSCDiscIncSerCommand[]="AT+BLEGATTCINCLSRV\r\n";
uint8_t ucGATTSCDiscCharCommand[]="AT+BLEGATTCCHAR\r\n";
uint8_t ucGATTSCReadCharCommand[]="AT+BLEGATTCRD\r\n";
uint8_t ucGATTSCWriteCharCommand[]="AT+BLEGATTCWR\r\n";
uint8_t ucBLESPPParamCommand[]="AT+BLESPPCFG\r\n";
//uint8_t ucBLESPPSendDataCommand[]="AT+BLESPP\r\n";
uint8_t ucServiceUUID[]= "0000a002-0000-1000-8000-00805f9b34fb";
uint8_t ucCharRxUUID[]= "0000c305-0000-1000-8000-00805f9b34fb";
uint8_t ucCharTxUUID[]= "0000c304-0000-1000-8000-00805f9b34fb";

uint8_t ucSPPConfigCommand[]="AT+BLESPPCFG=1,1,6,1,3\r\n";
uint8_t ucSetAdvData[]="AT+BLEADVDATAEX=\"MOBI_L\",\"A002\",\"11223344\",0\r\n";
uint8_t ucMTULen[]="AT+BLECFGMTU=0,517\r\n";
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */
void UX_ESP_BLE_Init(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void UX_ESP_BLE_Init(void)
{


	HAL_UART_Transmit(&huart2,&ucBleRestartCommand[0],(sizeof(ucBleRestartCommand)-1),100);    //Restart BLE Module
	//HAL_UART_Transmit(&huart1,&ucBleRestartCommand[0],(sizeof(ucBleRestartCommand)-1),100);    //Restart BLE Module
	HAL_Delay(1500);

/*
	HAL_UART_Transmit(&huart2,&ucEchoOffCommand[0],(sizeof(ucEchoOffCommand)-1),100);    //Restart BLE Module
	HAL_Delay(500);

	HAL_UART_Transmit(&huart2,&ucEchoOffCommand[0],(sizeof(ucEchoOffCommand)-1),100);    //Restart BLE Module
	HAL_Delay(500);
	HAL_UART_Transmit(&huart2,&ucEchoOffCommand[0],(sizeof(ucEchoOffCommand)-1),100);    //Restart BLE Module
	HAL_Delay(500);
	HAL_UART_Transmit(&huart2,&ucEchoOffCommand[0],(sizeof(ucEchoOffCommand)-1),100);    //Restart BLE Module

	HAL_Delay(2500);

*/

	HAL_UART_Transmit(&huart2,&ucBleInitCommand[0],(sizeof(ucBleInitCommand)-1),100);   //Init as Server
	//HAL_UART_Transmit(&huart1,&ucBleInitCommand[0],(sizeof(ucBleInitCommand)-1),100);   //Init as Server
	HAL_Delay(1500);

/*
	HAL_UART_Transmit(&huart2,&ucBleNameCommand[0],(sizeof(ucBleNameCommand)-1),100);   //Set BLE NAME
	HAL_Delay(5000);
*/


	HAL_UART_Transmit(&huart2,&ucGATTSerCreateComand[0],(sizeof(ucGATTSerCreateComand)-1),100);    //Create Service
	//HAL_UART_Transmit(&huart1,&ucGATTSerCreateComand[0],(sizeof(ucGATTSerCreateComand)-1),100);    //Create Service
	HAL_Delay(1500);
	HAL_UART_Transmit(&huart2,&ucGAATTSSerStartCommand[0],(sizeof(ucGAATTSSerStartCommand)-1),100);    //Start Service
	//HAL_UART_Transmit(&huart1,&ucGAATTSSerStartCommand[0],(sizeof(ucGAATTSSerStartCommand)-1),100);    //Start Service
	HAL_Delay(1500);
	HAL_UART_Transmit(&huart2,&ucSPPConfigCommand[0],(sizeof(ucSPPConfigCommand)-1),100);    //SPP COnfig
	//HAL_UART_Transmit(&huart1,&ucSPPConfigCommand[0],(sizeof(ucSPPConfigCommand)-1),100);    //Start Service
	HAL_Delay(1500);
	HAL_UART_Transmit(&huart2,&ucSetAdvData[0],(sizeof(ucSetAdvData)-1),100);   //Set ADV Data
	HAL_Delay(1500);
	HAL_UART_Transmit(&huart2,&ucMTULen[0],(sizeof(ucMTULen)-1),100);   //Set ADV Data
	HAL_Delay(1500);

/*	HAL_UART_Transmit(&huart2,&ucBleAdvStartCommand[0],sizeof(ucBleAdvStartCommand),100);    //Start ADV
	//HAL_UART_Transmit(&huart1,&ucBleAdvStartCommand[0],sizeof(ucBleAdvStartCommand),100);    //Start Service
	HAL_Delay(5000);*/

/*	HAL_Delay(5000);
	HAL_Delay(5000);*/
/*	HAL_Delay(5000);
	HAL_Delay(5000);
	HAL_Delay(5000);
	HAL_Delay(5000);*/
/*
	HAL_UART_Transmit(&huart2,&ucBLESPPSendDataCommand[0],sizeof(ucBLESPPSendDataCommand),100);    //Start ADV
	HAL_Delay(500);
	HAL_UART_Transmit(&huart2,"HELLO WORLD\r\n",13,100);
	HAL_Delay(500);
	HAL_UART_Transmit(&huart2,"HELLO WORLD\r\n",13,100);
	HAL_Delay(500);
	HAL_UART_Transmit(&huart2,"HELLO WORLD\r\n",13,100);
	HAL_Delay(500);
	HAL_UART_Transmit(&huart2,"+++",3,100);*/



}

/* USER CODE END 0 */
