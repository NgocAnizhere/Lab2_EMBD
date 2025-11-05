/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "fsmc.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "software_timer.h"
#include "led_7seg.h"
#include "button.h"
#include "lcd.h"
#include "picture.h"
#include "ds3231.h"
#include "uart.h"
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

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void system_init();
void test_LedDebug();
void test_Uart();
void uart_process_data();
void handle_mode_switch();
void display_current_mode();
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
  MX_TIM2_Init();
  MX_SPI1_Init();
  MX_FSMC_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  system_init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
	  while(!flag_timer2);
	  flag_timer2 = 0;
	  button_Scan();
	  test_LedDebug();
	  ds3231_ReadTime();
	  handle_mode_switch();
	  display_current_mode();
	  test_Uart();
	  uart_process_data();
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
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
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV4;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void system_init(){
	  HAL_GPIO_WritePin(OUTPUT_Y0_GPIO_Port, OUTPUT_Y0_Pin, 0);
	  HAL_GPIO_WritePin(OUTPUT_Y1_GPIO_Port, OUTPUT_Y1_Pin, 0);
	  HAL_GPIO_WritePin(DEBUG_LED_GPIO_Port, DEBUG_LED_Pin, 0);
	  timer_init();
	  led7_init();
	  button_init();
	  lcd_init();
	  uart_init_rs232();
	  setTimer2(50);
}

uint16_t count_led_debug = 0;

void test_LedDebug(){
	count_led_debug = (count_led_debug + 1)%20;
	if(count_led_debug == 0){
		HAL_GPIO_TogglePin(DEBUG_LED_GPIO_Port, DEBUG_LED_Pin);
	}
}

void test_button(){
	for(int i = 0; i < 16; i++){
		if(button_count[i] == 1){
			led7_SetDigit(i/10, 2, 0);
			led7_SetDigit(i%10, 3, 0);
		}
	}
}

void test_Uart(){
	if(button_count[12] == 1){
		uart_Rs232SendNum(ds3231_hours);
		uart_Rs232SendString(":");
		uart_Rs232SendNum(ds3231_min);
		uart_Rs232SendString(":");
		uart_Rs232SendNum(ds3231_sec);
		uart_Rs232SendString("\n");
	}
}

void uart_process_data(){
	// Call the appropriate exercise function based on mode
	switch(current_exercise_mode){
		case EXERCISE_1:
			exc1();
			break;
		case EXERCISE_2:
			exc2();
			break;
		case EXERCISE_3:
			exc3();
			break;
	}
}

void handle_mode_switch(){
	// Button 0: Switch to Exercise 1
	if(button_count[0] == 1){
		current_exercise_mode = EXERCISE_1;
		reset_update_state();
		uart_Rs232SendString("\n=== Exercise 1 Mode ===\n");
		uart_Rs232SendString("Simple echo with ring buffer\n");
	}
	
	// Button 1: Switch to Exercise 2
	if(button_count[1] == 1){
		current_exercise_mode = EXERCISE_2;
		reset_update_state();
		uart_Rs232SendString("\n=== Exercise 2 Mode ===\n");
		uart_Rs232SendString("Time update via RS232\n");
	}
	
	// Button 2: Switch to Exercise 3
	if(button_count[2] == 1){
		current_exercise_mode = EXERCISE_3;
		reset_update_state();
		uart_Rs232SendString("\n=== Exercise 3 Mode ===\n");
		uart_Rs232SendString("Time update with timeout and retry\n");
	}
	
	// Button 3: Start time update (for Exercise 2 and 3)
	if(button_count[3] == 1){
		if(current_exercise_mode == EXERCISE_2 || current_exercise_mode == EXERCISE_3){
			if(update_state == UPDATE_IDLE){
				uart_Rs232SendString("\n--- Starting Time Update ---\n");
				update_state = UPDATE_REQUEST_HOURS;
			}
		}
	}
}

void display_current_mode(){
	static uint16_t display_counter = 0;
	static ExerciseMode_t last_mode = EXERCISE_1;
	static UpdateState_t last_update_state = UPDATE_IDLE;
	
	display_counter++;
	
	// Update LCD every 2 seconds (2000ms / 50ms = 40 counts)
	if(display_counter >= 40 || last_mode != current_exercise_mode || last_update_state != update_state){
		display_counter = 0;
		last_mode = current_exercise_mode;
		last_update_state = update_state;
		
		// Display mode on LCD
		lcd_Fill(0, 0, 240, 30, BLACK);
		
		if(current_exercise_mode == EXERCISE_1){
			lcd_ShowStr(10, 5, (uint8_t*)"Mode: Exercise 1", WHITE, BLACK, 16, 0);
		}
		else if(current_exercise_mode == EXERCISE_2){
			lcd_ShowStr(10, 5, (uint8_t*)"Mode: Exercise 2", WHITE, BLACK, 16, 0);
			
			// Display update status
			if(update_state != UPDATE_IDLE){
				lcd_Fill(0, 30, 240, 50, BLACK);
				if(update_state == UPDATE_WAIT_HOURS || update_state == UPDATE_REQUEST_HOURS){
					lcd_ShowStr(10, 30, (uint8_t*)"Updating hours...", YELLOW, BLACK, 16, 0);
				}
				else if(update_state == UPDATE_WAIT_MINUTES || update_state == UPDATE_REQUEST_MINUTES){
					lcd_ShowStr(10, 30, (uint8_t*)"Updating minutes...", YELLOW, BLACK, 16, 0);
				}
				else if(update_state == UPDATE_WAIT_SECONDS || update_state == UPDATE_REQUEST_SECONDS){
					lcd_ShowStr(10, 30, (uint8_t*)"Updating seconds...", YELLOW, BLACK, 16, 0);
				}
				else if(update_state == UPDATE_ERROR){
					lcd_ShowStr(10, 30, (uint8_t*)"Update Error!", RED, BLACK, 16, 0);
				}
			}
		}
		else if(current_exercise_mode == EXERCISE_3){
			lcd_ShowStr(10, 5, (uint8_t*)"Mode: Exercise 3", WHITE, BLACK, 16, 0);
			
			// Display update status
			if(update_state != UPDATE_IDLE){
				lcd_Fill(0, 30, 240, 70, BLACK);
				if(update_state == UPDATE_WAIT_HOURS || update_state == UPDATE_REQUEST_HOURS){
					lcd_ShowStr(10, 30, (uint8_t*)"Updating hours...", YELLOW, BLACK, 16, 0);
				}
				else if(update_state == UPDATE_WAIT_MINUTES || update_state == UPDATE_REQUEST_MINUTES){
					lcd_ShowStr(10, 30, (uint8_t*)"Updating minutes...", YELLOW, BLACK, 16, 0);
				}
				else if(update_state == UPDATE_WAIT_SECONDS || update_state == UPDATE_REQUEST_SECONDS){
					lcd_ShowStr(10, 30, (uint8_t*)"Updating seconds...", YELLOW, BLACK, 16, 0);
				}
				else if(update_state == UPDATE_ERROR){
					lcd_ShowStr(10, 30, (uint8_t*)"Update Error!", RED, BLACK, 16, 0);
				}
				
				// Show retry count
				if(request_retry_count > 0){
					lcd_ShowStr(10, 50, (uint8_t*)"Retry: ", WHITE, BLACK, 16, 0);
					lcd_ShowIntNum(70, 50, request_retry_count, 1, WHITE, BLACK, 16);
				}
			}
		}
	}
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
