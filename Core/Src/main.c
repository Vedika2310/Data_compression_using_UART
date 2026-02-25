/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE BEGIN PTD */
/* USER CODE BEGIN PD */

#define BMS_MAX_CELL_CAPACITY 16
#define MAX_SIZE 200

/* USER CODE END PD */
typedef struct __attribute__((packed))
{
    uint8_t SD_SOF[2];

    int16_t stackVoltage;
    int32_t batteryCapacity;
    uint32_t faultBits;
    uint32_t BMS_Uptime;

    int32_t CC2_Current;
    uint32_t cycleCount;
    uint32_t balanceFlag;
    uint32_t screenshotTimeStamp;

    int16_t PACK_PinVoltage;

    uint16_t client_id;
    uint16_t softwareUpdateVersion;

    int16_t controller_TS1_Temp;
    int16_t controller_TS2_Temp;
    int16_t controller_TS3_Temp;
    int16_t controller_TS4_Temp;
    int16_t controller_TS5_Temp;
    int16_t controller_TS6_Temp;

    int16_t BQ_InternalTemp;
    int16_t BQ_TS3_Temp;

    int16_t cellVoltage[BMS_MAX_CELL_CAPACITY];

    uint8_t configModifyCount;
    uint8_t minorRevision;
    uint8_t projectSeries;
    uint8_t SOC_ChargePercentage;
    uint8_t SOH;
    uint8_t StatusBits;
    uint8_t fileNumber;

    uint8_t SD_EOF[2];

} Struct_SD_Card_Data;

/* USER CODE END PTD */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */


/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
Struct_SD_Card_Data *sdData;;   // 10 different BMS blocks

uint8_t rawBuffer[10][MAX_SIZE];
uint8_t compBuffer[10][MAX_SIZE];

int rawSize[10];
int compSize[10];

char msg[150];

int rawBlockSizes[10] = {180, 160, 200, 150, 190, 170, 200, 140, 180, 160};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE BEGIN 0 */

void FillDummyData()
{
    for(int k=0;k<10;k++)
    {
        sdData[k].SD_SOF[0] = '<';
        sdData[k].SD_SOF[1] = '+';

        sdData[k].stackVoltage = 5200 + (k*10);
        sdData[k].batteryCapacity = 45000 + (k*100);
        sdData[k].faultBits = k;
        sdData[k].BMS_Uptime = 1000 + k*50;

        sdData[k].CC2_Current = -1200 + (k*20);
        sdData[k].cycleCount = 10 + k;

        sdData[k].balanceFlag = 3 + k;
        sdData[k].screenshotTimeStamp = 500 + k*10;

        sdData[k].PACK_PinVoltage = 5100 + k*5;

        sdData[k].client_id = 101 + k;
        sdData[k].softwareUpdateVersion = 1;

        sdData[k].controller_TS1_Temp = 30 + k;
        sdData[k].controller_TS2_Temp = 31 + k;
        sdData[k].controller_TS3_Temp = 32 + k;
        sdData[k].controller_TS4_Temp = 33 + k;
        sdData[k].controller_TS5_Temp = 34 + k;
        sdData[k].controller_TS6_Temp = 35 + k;

        sdData[k].BQ_InternalTemp = 36 + k;
        sdData[k].BQ_TS3_Temp = 37 + k;

        for(int i=0;i<16;i++)
        {
            sdData[k].cellVoltage[i] = 3600 + i + k;
        }

        sdData[k].configModifyCount = 1;
        sdData[k].minorRevision = 1;
        sdData[k].projectSeries = 1;

        sdData[k].SOC_ChargePercentage = 80 - k;
        sdData[k].SOH = 95 - k;

        sdData[k].StatusBits = 5;
        sdData[k].fileNumber = k;

        sdData[k].SD_EOF[0] = '\r';
        sdData[k].SD_EOF[1] = '\n';
    }
}
void PrintOriginalData()
{
    sprintf(msg,"\r\n------ ORIGINAL BMS DATA ------\r\n");
    HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

    sprintf(msg,"Stack Voltage = %d mV\r\n",sdData->stackVoltage);
    HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

    sprintf(msg,"Battery Capacity = %ld\r\n",sdData->batteryCapacity);
    HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

    sprintf(msg,"Pack Voltage = %d mV\r\n",sdData->PACK_PinVoltage);
    HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

    sprintf(msg,"Current = %ld mA\r\n",sdData->CC2_Current);
    HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

    sprintf(msg,"SOC = %d %%\r\n",sdData->SOC_ChargePercentage);
    HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

    sprintf(msg,"SOH = %d %%\r\n",sdData->SOH);
    HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

    sprintf(msg,"Temp1 = %d C\r\n",sdData->controller_TS1_Temp);
    HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

    sprintf(msg,"Temp2 = %d C\r\n",sdData->controller_TS2_Temp);
    HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

    sprintf(msg,"Internal Temp = %d C\r\n",sdData->BQ_InternalTemp);
    HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

    for(int i=0;i<16;i++)
    {
        sprintf(msg,"Cell[%d] Voltage = %d mV\r\n",i+1,sdData->cellVoltage[i]);
        HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);
    }
}

int compress_level(uint8_t *input,int len,uint8_t *output,int step)
{
    int j=0;

    for(int i=0;i<len;i+=step)
        output[j++]=input[i];

    return j;
}
int decompress_level(uint8_t *input, int compLen, uint8_t *output, int step, int rawLen)
{
    // Clear the output buffer first
    memset(output, 0, rawLen);

    for(int i=0; i<compLen; i++)
    {
        output[i*step] = input[i];  // restore sampled bytes
    }

    return rawLen;  // return decompressed size
}
void PrintCompression(int compSize,int level)
{
    int raw = sizeof(sdData);
    int saved = raw - compSize;

    sprintf(msg,
    "COMP%d SIZE = %d | SAVED = %d bytes\r\n",
    level,compSize,saved);

    HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);
}
/* USER CODE END 0 */
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  sdData = (Struct_SD_Card_Data*)malloc(sizeof(Struct_SD_Card_Data));
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  FillDummyData();

	  for(int i=0;i<10;i++)
	  {
		  rawSize[i] = rawBlockSizes[i];  // use different size per block

	      memcpy(rawBuffer[i],&sdData[i],rawSize[i]);

	      compSize[i] = compress_level(rawBuffer[i],rawSize[i],compBuffer[i],i+1);

	      sprintf(msg,"\r\n------ BLOCK %d ------\r\n",i+1);
	      HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

	      // --- Decompression step ---
	      uint8_t decompBuffer[MAX_SIZE];
	      int decompSize = decompress_level(compBuffer[i], compSize[i], decompBuffer, i+1, rawSize[i]);


	      sprintf(msg,"Voltage = %d mV\r\n",sdData[i].stackVoltage);
	      HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

	      sprintf(msg,"Temp1 = %d C\r\n",sdData[i].controller_TS1_Temp);
	      HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

	      sprintf(msg,"SOC = %d %%\r\n",sdData[i].SOC_ChargePercentage);
	      HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

	      sprintf(msg,"RAW SIZE = %d bytes\r\n",rawSize[i]);
	      HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

	      sprintf(msg,"COMP SIZE = %d bytes\r\n",compSize[i]);
	      HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

	      sprintf(msg,"SAVED = %d bytes\r\n",rawSize[i]-compSize[i]);
	      HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

	      sprintf(msg,"DECOMP SIZE = %d bytes\r\n", decompSize);
	      HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),100);

	  }

	  HAL_Delay(5000);
  }

  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart2, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart2, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();

}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

