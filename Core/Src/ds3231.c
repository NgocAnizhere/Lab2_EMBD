/*
 * ds3231.c
 *
 *  Created on: Sep 26, 2023
 *      Author: HaHuyen
 */

#include "ds3231.h"
#include "uart.h"

#define DS3231_ADDRESS 0x68<<1

uint8_t ds3231_buffer[7];

uint8_t ds3231_hours = 12;
uint8_t ds3231_min = 0;
uint8_t ds3231_sec = 0;
uint8_t ds3231_date = 5;
uint8_t ds3231_day = 2;
uint8_t ds3231_month = 11;
uint8_t ds3231_year = 25;

// Flag to indicate if DS3231 hardware is available
uint8_t ds3231_hardware_available = 0;

void ds3231_init(){
	ds3231_buffer[0] = DEC2BCD(0); //second
	ds3231_buffer[1] = DEC2BCD(0); //minute
	ds3231_buffer[2] = DEC2BCD(12); //hour
	ds3231_buffer[3] = DEC2BCD(2);  //day
	ds3231_buffer[4] = DEC2BCD(5); //date
	ds3231_buffer[5] = DEC2BCD(11);  //month
	ds3231_buffer[6] = DEC2BCD(25); //year
	
	// Check if DS3231 is connected
	HAL_StatusTypeDef status = HAL_I2C_IsDeviceReady(&hi2c1, DS3231_ADDRESS, 3, 50);
	if(status != HAL_OK){
		// DS3231 not found - use software time instead
		ds3231_hardware_available = 0;
		uart_Rs232SendString((uint8_t*)"DS3231 not found - using software time\r\n");
		return;
	}
	
	// DS3231 hardware is available
	ds3231_hardware_available = 1;
	uart_Rs232SendString((uint8_t*)"DS3231 hardware detected\r\n");
	
	// Write initial time to DS3231
	HAL_I2C_Mem_Write(&hi2c1, DS3231_ADDRESS, 0x00, I2C_MEMADD_SIZE_8BIT, ds3231_buffer, 7, 100);
}

void ds3231_Write(uint8_t address, uint8_t value){
	// Update software time variables directly
	switch(address){
		case ADDRESS_SEC:
			ds3231_sec = value;
			break;
		case ADDRESS_MIN:
			ds3231_min = value;
			break;
		case ADDRESS_HOUR:
			ds3231_hours = value;
			break;
		case ADDRESS_DAY:
			ds3231_day = value;
			break;
		case ADDRESS_DATE:
			ds3231_date = value;
			break;
		case ADDRESS_MONTH:
			ds3231_month = value;
			break;
		case ADDRESS_YEAR:
			ds3231_year = value;
			break;
	}
	
	// If hardware is available, write to it too
	if(ds3231_hardware_available){
		uint8_t temp = DEC2BCD(value);
		HAL_I2C_Mem_Write(&hi2c1, DS3231_ADDRESS, address, I2C_MEMADD_SIZE_8BIT, &temp, 1, 100);
	}
}

void ds3231_ReadTime(){
	// If hardware is available, read from it
	if(ds3231_hardware_available){
		HAL_StatusTypeDef status = HAL_I2C_Mem_Read(&hi2c1, DS3231_ADDRESS, 0x00, I2C_MEMADD_SIZE_8BIT, ds3231_buffer, 7, 100);
		
		if(status == HAL_OK){
			// Mask out control bits before BCD conversion
			ds3231_sec = BCD2DEC(ds3231_buffer[0] & 0x7F);
			ds3231_min = BCD2DEC(ds3231_buffer[1] & 0x7F);
			ds3231_hours = BCD2DEC(ds3231_buffer[2] & 0x3F);
			ds3231_day = BCD2DEC(ds3231_buffer[3] & 0x07);
			ds3231_date = BCD2DEC(ds3231_buffer[4] & 0x3F);
			ds3231_month = BCD2DEC(ds3231_buffer[5] & 0x1F);
			ds3231_year = BCD2DEC(ds3231_buffer[6]);
		}
	}
	// Otherwise, the software time variables are already up-to-date
}

void ds3231_TickSecond(){
	// Increment seconds
	ds3231_sec++;
	
	// Handle second overflow
	if(ds3231_sec >= 60){
		ds3231_sec = 0;
		ds3231_min++;
		
		// Handle minute overflow
		if(ds3231_min >= 60){
			ds3231_min = 0;
			ds3231_hours++;
			
			// Handle hour overflow (24-hour format)
			if(ds3231_hours >= 24){
				ds3231_hours = 0;
				// Could add date increment here if needed
			}
		}
	}
}
