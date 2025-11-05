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
uint8_t count_led_debug = 0;

// State machine states
typedef enum {
    MODE_VIEW_TIME,
    MODE_SET_TIME,
    MODE_SET_ALARM
} SystemMode;

// Set time sub-states
typedef enum {
    SET_HOUR,
    SET_MIN,
    SET_SEC,
    SET_DAY,
    SET_DATE,
    SET_MONTH,
    SET_YEAR
} SetTimeState;

SystemMode current_mode = MODE_VIEW_TIME;
SetTimeState set_state = SET_HOUR;
SetTimeState alarm_state = SET_HOUR;

// Temporary variables for setting time
uint8_t temp_hours = 0;
uint8_t temp_min = 0;
uint8_t temp_sec = 0;
uint8_t temp_day = 1;
uint8_t temp_date = 1;
uint8_t temp_month = 1;
uint8_t temp_year = 0;

// Alarm variables
uint8_t alarm_hours = 0;
uint8_t alarm_min = 0;
uint8_t alarm_sec = 0;
uint8_t alarm_enabled = 0;
uint8_t alarm_triggered = 0;

// Blink control (2Hz = 500ms period = 250ms on, 250ms off)
uint8_t blink_counter = 0;
uint8_t blink_state = 0;

// Button hold counter for auto increment
uint16_t button_hold_counter = 0;
uint8_t auto_increment_active = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void system_init();
void test_LedDebug();
void displayTime();
void updateTime();

// New function prototypes
void processButtons();
void displayModeStatus();
void displayTimeView();
void displaySetTime();
void displaySetAlarm();
void incrementParameter();
void saveParameter();
void switchMode();
void checkAlarm();
void displayAlarmEffect();
uint8_t isButtonMode();
uint8_t isButtonUp();
uint8_t isButtonE();
uint8_t isButtonDown();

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
  /* USER CODE BEGIN 2 */
  system_init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  lcd_Clear(BLACK);
  updateTime();
  while (1)
  {
	  while(!flag_timer2);
	  flag_timer2 = 0;
	  button_Scan();
	  
	  // Update blink counter for 2Hz blinking (500ms period with 50ms timer)
	  blink_counter++;
	  if (blink_counter >= 5) { // 5 * 50ms = 250ms
		  blink_counter = 0;
		  blink_state = !blink_state;
	  }
	  
	  // Process button inputs
	  processButtons();
	  
	  // Read current time from DS3231
	  if (current_mode == MODE_VIEW_TIME) {
		  ds3231_ReadTime();
		  checkAlarm();
	  }
	  
	  // Display based on current mode
	  switch(current_mode) {
		  case MODE_VIEW_TIME:
			  displayTimeView();
			  break;
		  case MODE_SET_TIME:
			  displaySetTime();
			  break;
		  case MODE_SET_ALARM:
			  displaySetAlarm();
			  break;
	  }
	  
	  // Always display mode status
	  displayModeStatus();
	  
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
	  ds3231_init();
	  setTimer2(50);
}

void test_LedDebug(){
	count_led_debug = (count_led_debug + 1)%20;
	if(count_led_debug == 0){
		HAL_GPIO_TogglePin(DEBUG_LED_GPIO_Port, DEBUG_LED_Pin);
	}
}

void test_7seg(){
	led7_SetDigit(0, 0, 0);
	led7_SetDigit(5, 1, 0);
	led7_SetDigit(4, 2, 0);
	led7_SetDigit(7, 3, 0);
}
void test_button(){
	for(int i = 0; i < 16; i++){
		if(button_count[i] == 1){
			led7_SetDigit(i/10, 2, 0);
			led7_SetDigit(i%10, 3, 0);
		}
	}
}

void updateTime(){
	ds3231_Write(ADDRESS_YEAR, 25);
	ds3231_Write(ADDRESS_MONTH, 11);
	ds3231_Write(ADDRESS_DATE, 5);
	ds3231_Write(ADDRESS_DAY, 3);
	ds3231_Write(ADDRESS_HOUR, 10);
	ds3231_Write(ADDRESS_MIN, 30);
	ds3231_Write(ADDRESS_SEC, 30);
}

// Button detection functions
uint8_t isButtonMode() {
    return (button_count[0] == 1); // Button 0 for mode switching
}

uint8_t isButtonUp() {
    return (button_count[3] == 1 || (button_count[3] > 40 && button_count[3] % 4 == 0)); // Button 3 (up arrow)
}

uint8_t isButtonE() {
    return (button_count[12] == 1); // Button 12 (E) for save/next
}

uint8_t isButtonDown() {
    return (button_count[7] == 1);
}

void displayTime(){
	lcd_ShowIntNum(70, 100, ds3231_hours, 2, GREEN, BLACK, 24);
	lcd_ShowIntNum(110, 100, ds3231_min, 2, GREEN, BLACK, 24);
	lcd_ShowIntNum(150, 100, ds3231_sec, 2, GREEN, BLACK, 24);
	lcd_ShowIntNum(20, 130, ds3231_day, 2, YELLOW, BLACK, 24);
	lcd_ShowIntNum(70, 130, ds3231_date, 2, YELLOW, BLACK, 24);
	lcd_ShowIntNum(110, 130, ds3231_month, 2, YELLOW, BLACK, 24);
	lcd_ShowIntNum(150, 130, ds3231_year, 2, YELLOW, BLACK, 24);
}

// Process button inputs
void processButtons() {
    // Mode switching button
    if (isButtonMode()) {
        switchMode();
    }
    
    // Up button for increment
    if (isButtonUp()) {
        incrementParameter();
    }
    
    // E button for save/next
    if (isButtonE()) {
        saveParameter();
    }
}

// Switch between modes
void switchMode() {
    lcd_Clear(BLACK);
    
    if (current_mode == MODE_VIEW_TIME) {
        current_mode = MODE_SET_TIME;
        set_state = SET_HOUR;
        // Load current time to temp variables
        temp_hours = ds3231_hours;
        temp_min = ds3231_min;
        temp_sec = ds3231_sec;
        temp_day = ds3231_day;
        temp_date = ds3231_date;
        temp_month = ds3231_month;
        temp_year = ds3231_year;
    } else if (current_mode == MODE_SET_TIME) {
        current_mode = MODE_SET_ALARM;
        alarm_state = SET_HOUR;
    } else {
        current_mode = MODE_VIEW_TIME;
        alarm_enabled = 1; // Enable alarm when exiting alarm mode
        alarm_triggered = 0;
    }
}

// Increment parameter based on current state
void incrementParameter() {
    if (current_mode == MODE_SET_TIME) {
        switch(set_state) {
            case SET_HOUR:
                temp_hours = (temp_hours + 1) % 24;
                break;
            case SET_MIN:
                temp_min = (temp_min + 1) % 60;
                break;
            case SET_SEC:
                temp_sec = (temp_sec + 1) % 60;
                break;
            case SET_DAY:
                temp_day = (temp_day % 7) + 1;
                break;
            case SET_DATE:
                temp_date = (temp_date % 31) + 1;
                break;
            case SET_MONTH:
                temp_month = (temp_month % 12) + 1;
                break;
            case SET_YEAR:
                temp_year = (temp_year + 1) % 100;
                break;
        }
    } else if (current_mode == MODE_SET_ALARM) {
        switch(alarm_state) {
            case SET_HOUR:
                alarm_hours = (alarm_hours + 1) % 24;
                break;
            case SET_MIN:
                alarm_min = (alarm_min + 1) % 60;
                break;
            case SET_SEC:
                alarm_sec = (alarm_sec + 1) % 60;
                break;
            default:
                break;
        }
    }
}

// Save parameter and move to next
void saveParameter() {
    if (current_mode == MODE_SET_TIME) {
        // Save current parameter immediately
        switch(set_state) {
            case SET_HOUR:
                ds3231_Write(ADDRESS_HOUR, temp_hours);
                break;
            case SET_MIN:
                ds3231_Write(ADDRESS_MIN, temp_min);
                break;
            case SET_SEC:
                ds3231_Write(ADDRESS_SEC, temp_sec);
                break;
            case SET_DAY:
                ds3231_Write(ADDRESS_DAY, temp_day);
                break;
            case SET_DATE:
                ds3231_Write(ADDRESS_DATE, temp_date);
                break;
            case SET_MONTH:
                ds3231_Write(ADDRESS_MONTH, temp_month);
                break;
            case SET_YEAR:
                ds3231_Write(ADDRESS_YEAR, temp_year);
                break;
        }
        
        // Move to next parameter
        if (set_state == SET_YEAR) {
            set_state = SET_HOUR; // Wrap around to beginning
        } else {
            set_state = (SetTimeState)(set_state + 1);
        }
    } else if (current_mode == MODE_SET_ALARM) {
        // Save alarm parameter (stored in variables, not DS3231)
        // Already saved in incrementParameter function
        
        // Move to next parameter
        if (alarm_state == SET_SEC) {
            alarm_state = SET_HOUR; // Wrap around to beginning
        } else {
            alarm_state = (SetTimeState)(alarm_state + 1);
        }
    }
}

// Display mode status
void displayModeStatus() {
    lcd_ShowStr(10, 10, (uint8_t*)"MODE:", WHITE, BLACK, 16, 0);
    
    switch(current_mode) {
        case MODE_VIEW_TIME:
            lcd_ShowStr(60, 10, (uint8_t*)"VIEW TIME  ", GREEN, BLACK, 16, 0);
            if (alarm_enabled && !alarm_triggered) {
                lcd_ShowStr(10, 30, (uint8_t*)"ALARM ON ", YELLOW, BLACK, 16, 0);
            }
            break;
        case MODE_SET_TIME:
            lcd_ShowStr(60, 10, (uint8_t*)"SET TIME   ", CYAN, BLACK, 16, 0);
            break;
        case MODE_SET_ALARM:
            lcd_ShowStr(60, 10, (uint8_t*)"SET ALARM  ", MAGENTA, BLACK, 16, 0);
            break;
    }
}

// Display time view mode
void displayTimeView() {
    // Labels
    lcd_ShowStr(10, 60, (uint8_t*)"TIME:", WHITE, BLACK, 16, 0);
    lcd_ShowStr(10, 90, (uint8_t*)"DATE:", WHITE, BLACK, 16, 0);
    
    // Time display HH:MM:SS
    lcd_ShowIntNum(60, 60, ds3231_hours, 2, GREEN, BLACK, 24);
    lcd_ShowStr(90, 60, (uint8_t*)":", GREEN, BLACK, 24, 0);
    lcd_ShowIntNum(100, 60, ds3231_min, 2, GREEN, BLACK, 24);
    lcd_ShowStr(130, 60, (uint8_t*)":", GREEN, BLACK, 24, 0);
    lcd_ShowIntNum(140, 60, ds3231_sec, 2, GREEN, BLACK, 24);
    
    // Date display DAY DD/MM/YY
    const char* days[] = {"", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    lcd_ShowStr(60, 90, (uint8_t*)days[ds3231_day], YELLOW, BLACK, 16, 0);
    lcd_ShowIntNum(100, 90, ds3231_date, 2, YELLOW, BLACK, 16);
    lcd_ShowStr(116, 90, (uint8_t*)"/", YELLOW, BLACK, 16, 0);
    lcd_ShowIntNum(124, 90, ds3231_month, 2, YELLOW, BLACK, 16);
    lcd_ShowStr(140, 90, (uint8_t*)"/", YELLOW, BLACK, 16, 0);
    lcd_ShowIntNum(148, 90, ds3231_year, 2, YELLOW, BLACK, 16);
    
    // Display alarm effect if triggered
    if (alarm_triggered) {
        displayAlarmEffect();
    }
}

// Display set time mode
void displaySetTime() {
    lcd_ShowStr(10, 50, (uint8_t*)"Setting Time:", CYAN, BLACK, 16, 0);
    
    // Show which parameter is being adjusted
    const char* param_names[] = {"HOUR", "MIN", "SEC", "DAY", "DATE", "MONTH", "YEAR"};
    lcd_ShowStr(10, 70, (uint8_t*)"Adjust: ", WHITE, BLACK, 16, 0);
    lcd_ShowStr(80, 70, (uint8_t*)param_names[set_state], YELLOW, BLACK, 16, 0);
    lcd_ShowStr(80, 70, (uint8_t*)"       ", BLACK, BLACK, 16, 0); // Clear
    lcd_ShowStr(80, 70, (uint8_t*)param_names[set_state], YELLOW, BLACK, 16, 0);
    
    // Display time with blinking effect on current parameter
    uint16_t color_hour = (set_state == SET_HOUR && blink_state) ? BLACK : CYAN;
    uint16_t color_min = (set_state == SET_MIN && blink_state) ? BLACK : CYAN;
    uint16_t color_sec = (set_state == SET_SEC && blink_state) ? BLACK : CYAN;
    
    lcd_ShowIntNum(20, 100, temp_hours, 2, color_hour, BLACK, 24);
    lcd_ShowStr(50, 100, (uint8_t*)":", CYAN, BLACK, 24, 0);
    lcd_ShowIntNum(60, 100, temp_min, 2, color_min, BLACK, 24);
    lcd_ShowStr(90, 100, (uint8_t*)":", CYAN, BLACK, 24, 0);
    lcd_ShowIntNum(100, 100, temp_sec, 2, color_sec, BLACK, 24);
    
    // Display date with blinking
    uint16_t color_day = (set_state == SET_DAY && blink_state) ? BLACK : YELLOW;
    uint16_t color_date = (set_state == SET_DATE && blink_state) ? BLACK : YELLOW;
    uint16_t color_month = (set_state == SET_MONTH && blink_state) ? BLACK : YELLOW;
    uint16_t color_year = (set_state == SET_YEAR && blink_state) ? BLACK : YELLOW;
    
    lcd_ShowIntNum(20, 130, temp_day, 2, color_day, BLACK, 16);
    lcd_ShowIntNum(50, 130, temp_date, 2, color_date, BLACK, 16);
    lcd_ShowStr(66, 130, (uint8_t*)"/", YELLOW, BLACK, 16, 0);
    lcd_ShowIntNum(74, 130, temp_month, 2, color_month, BLACK, 16);
    lcd_ShowStr(90, 130, (uint8_t*)"/", YELLOW, BLACK, 16, 0);
    lcd_ShowIntNum(98, 130, temp_year, 2, color_year, BLACK, 16);
}

// Display set alarm mode
void displaySetAlarm() {
    lcd_ShowStr(10, 50, (uint8_t*)"Setting Alarm:", MAGENTA, BLACK, 16, 0);
    
    const char* param_names[] = {"HOUR", "MIN", "SEC"};
    lcd_ShowStr(10, 70, (uint8_t*)"Adjust: ", WHITE, BLACK, 16, 0);
    lcd_ShowStr(80, 70, (uint8_t*)"       ", BLACK, BLACK, 16, 0); // Clear
    lcd_ShowStr(80, 70, (uint8_t*)param_names[alarm_state], YELLOW, BLACK, 16, 0);
    
    // Display alarm time with blinking
    uint16_t color_hour = (alarm_state == SET_HOUR && blink_state) ? BLACK : MAGENTA;
    uint16_t color_min = (alarm_state == SET_MIN && blink_state) ? BLACK : MAGENTA;
    uint16_t color_sec = (alarm_state == SET_SEC && blink_state) ? BLACK : MAGENTA;
    
    lcd_ShowStr(10, 100, (uint8_t*)"Alarm:", WHITE, BLACK, 16, 0);
    lcd_ShowIntNum(20, 120, alarm_hours, 2, color_hour, BLACK, 24);
    lcd_ShowStr(50, 120, (uint8_t*)":", MAGENTA, BLACK, 24, 0);
    lcd_ShowIntNum(60, 120, alarm_min, 2, color_min, BLACK, 24);
    lcd_ShowStr(90, 120, (uint8_t*)":", MAGENTA, BLACK, 24, 0);
    lcd_ShowIntNum(100, 120, alarm_sec, 2, color_sec, BLACK, 24);
}

// Check if alarm time matches current time
void checkAlarm() {
    if (alarm_enabled && !alarm_triggered) {
        if (ds3231_hours == alarm_hours && 
            ds3231_min == alarm_min && 
            ds3231_sec == alarm_sec) {
            alarm_triggered = 1;
        }
    }
    
    // Reset alarm if user presses any button
    if (alarm_triggered && (isButtonMode() || isButtonUp() || isButtonE())) {
        alarm_triggered = 0;
        lcd_Clear(BLACK);
    }
}

// Display alarm effect
void displayAlarmEffect() {
    static uint8_t effect_counter = 0;
    effect_counter++;
    
    uint16_t color = (effect_counter % 2 == 0) ? RED : YELLOW;
    
    lcd_ShowStr(30, 120, (uint8_t*)"*** ALARM ***", color, BLACK, 24, 0);
    lcd_ShowStr(20, 150, (uint8_t*)"Press any button", color, BLACK, 16, 0);
    
    // Draw flashing rectangles
    if (effect_counter % 2 == 0) {
        lcd_DrawRectangle(5, 115, 235, 175, RED);
        lcd_DrawRectangle(7, 117, 233, 173, RED);
    } else {
        lcd_DrawRectangle(5, 115, 235, 175, YELLOW);
        lcd_DrawRectangle(7, 117, 233, 173, YELLOW);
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
