/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdint.h>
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
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
uint8_t contador1 = 0;
uint8_t contador2 = 0;
uint8_t contador3 = 0;

uint32_t ultimo_tiempo_pb1 = 0;
uint32_t ultimo_tiempo_pb2 = 0;
uint32_t ultimo_tiempo_pb3 = 0;

uint8_t pb1_presionado = 0;
uint8_t pb2_presionado = 0;
uint8_t pb3_presionado = 0;
const uint32_t tiempo_debounce = 500;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */
void encenderLEDS(GPIO_PinState s1, GPIO_PinState s2, GPIO_PinState s3, GPIO_PinState s4);
void encenderLEDS2(GPIO_PinState a1, GPIO_PinState a2, GPIO_PinState a3);



/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  uint32_t tiempo_actual = HAL_GetTick();

	  if(HAL_GPIO_ReadPin(PB1_GPIO_Port, PB1_Pin)==0){
		  if (!pb1_presionado && (tiempo_actual - ultimo_tiempo_pb1 > tiempo_debounce)) {
			  contador1++;
			  pb1_presionado=1;
			  ultimo_tiempo_pb1 = tiempo_actual;
			  if(contador1>1){
				  contador1=0;
			  }
		  }
	  }else{
		  pb1_presionado=0;
	  }


	  if(contador1==0){
		  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);
		  if(HAL_GPIO_ReadPin(PB2_GPIO_Port, PB2_Pin)==0){
			  if (!pb2_presionado && (tiempo_actual - ultimo_tiempo_pb2 > tiempo_debounce)) {
				  contador2++;
				  pb2_presionado=1;
				  ultimo_tiempo_pb2 = tiempo_actual;
				  if(contador2>4){
					  contador2=0;
				  }
			  }
			  }else{
				  pb2_presionado=0;
		  }

		  if(HAL_GPIO_ReadPin(PB3_GPIO_Port, PB3_Pin)==0){
			  if (!pb3_presionado && (tiempo_actual - ultimo_tiempo_pb3 > tiempo_debounce)) {
				  contador2--;
				  pb3_presionado=1;
				  ultimo_tiempo_pb3 = tiempo_actual;
				  if(contador2<0){
					  contador2=4;
				  }
			  }
		  	  }else{
		  		  pb3_presionado=0;
		  }
		  switch (contador2){
			case 0:
			  encenderLEDS(GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET);
			  break;
			case 1:
			  encenderLEDS(GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_SET);
			  break;
			case 2:
			  encenderLEDS(GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_SET, GPIO_PIN_RESET);
			  break;
			case 3:
			  encenderLEDS(GPIO_PIN_RESET, GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET);
			  break;
			case 4:
			  encenderLEDS(GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET);
			  break;
			}
	  }

	  if(contador1==1){
		  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_SET);
	  		  if(HAL_GPIO_ReadPin(PB2_GPIO_Port, PB2_Pin)==0){
	  			if (!pb2_presionado && (tiempo_actual - ultimo_tiempo_pb2 > tiempo_debounce)) {
					  contador3++;
					  pb2_presionado=1;
					  ultimo_tiempo_pb2 = tiempo_actual;
					  if(contador3>6){
						  contador3=0;
					  }
	  			}
	  			}else{
	  				pb2_presionado=0;
	  			}

	  		  if(HAL_GPIO_ReadPin(PB3_GPIO_Port, PB3_Pin)==0  && (tiempo_actual - ultimo_tiempo_pb3 > tiempo_debounce)){
	  			 if (!pb3_presionado && (tiempo_actual - ultimo_tiempo_pb3 > tiempo_debounce)) {
					  contador3--;
					  pb3_presionado=1;
					  ultimo_tiempo_pb3 = tiempo_actual;
					  if(contador3<0){
						  contador3=6;
					  }
	  			 }
	  			 }else{
	  				 pb3_presionado=0;

	  		  }
	  		  switch (contador3){
				case 0:
				  encenderLEDS2(GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET);
				  break;
				case 1:
				  encenderLEDS2(GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET);
				  break;
				case 2:
				  encenderLEDS2(GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_SET);
				  break;
				case 3:
				  encenderLEDS2(GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_SET);
				  break;
				case 4:
				  encenderLEDS2(GPIO_PIN_RESET, GPIO_PIN_SET, GPIO_PIN_SET);
				  break;
				case 5:
				  encenderLEDS2(GPIO_PIN_RESET, GPIO_PIN_SET, GPIO_PIN_RESET);
				  break;
				case 6:
				  encenderLEDS2(GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_RESET);
				  break;
	  		  }
	  	  }

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 180;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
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
  if (HAL_UART_Init(&huart2) != HAL_OK)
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
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, LD2_Pin|LED1_Pin|LED2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LEDR_Pin|LEDG_Pin|LEDB_Pin|LED3_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED4_GPIO_Port, LED4_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : PB1_Pin */
  GPIO_InitStruct.Pin = PB1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(PB1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LD2_Pin LED1_Pin LED2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin|LED1_Pin|LED2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : LEDR_Pin LEDG_Pin LEDB_Pin LED3_Pin */
  GPIO_InitStruct.Pin = LEDR_Pin|LEDG_Pin|LEDB_Pin|LED3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : LED4_Pin */
  GPIO_InitStruct.Pin = LED4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED4_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : PB2_Pin PB3_Pin */
  GPIO_InitStruct.Pin = PB2_Pin|PB3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

void encenderLEDS(GPIO_PinState s1, GPIO_PinState s2, GPIO_PinState s3, GPIO_PinState s4){
	HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, s1);
	HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, s2);
	HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, s3);
	HAL_GPIO_WritePin(LED4_GPIO_Port, LED4_Pin, s4);
}

void encenderLEDS2(GPIO_PinState a1, GPIO_PinState a2, GPIO_PinState a3){
	HAL_GPIO_WritePin(LEDR_GPIO_Port, LEDR_Pin, a1);
	HAL_GPIO_WritePin(LEDG_GPIO_Port, LEDG_Pin, a2);
	HAL_GPIO_WritePin(LEDB_GPIO_Port, LEDB_Pin, a3);
}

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
#ifdef USE_FULL_ASSERT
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
