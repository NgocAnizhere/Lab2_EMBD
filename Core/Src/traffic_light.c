/*
 * traffic_light.c
 *
 *  Created on: Nov 5, 2025
 *      Author: GitHub Copilot
 */

#include "traffic_light.h"
#include "main.h"
#include "lcd.h"
#include "button.h"
#include "software_timer.h"
#include "button.h"
#include "lcd.h"
#include "software_timer.h"

// Global variables
TrafficMode_t current_mode = MODE_NORMAL;
TrafficState_t current_state = STATE_ROAD1_GREEN_ROAD2_RED;
uint8_t red_duration = 7;       // Default 7 seconds (green + yellow)
uint8_t green_duration = 4;     // Default 4 seconds  
uint8_t yellow_duration = 3;    // Default 3 seconds
uint8_t temp_duration = 7;      // Temporary value for modification
uint16_t state_timer = 0;       // Timer for traffic light states (in 50ms units)
uint16_t blink_timer = 0;       // Timer for blinking effect (in 50ms units)
uint8_t lcd_update_flag = 0;    // Flag to prevent constant LCD redrawing
uint8_t last_temp_duration = 0; // Track changes in config mode
TrafficMode_t last_mode = MODE_NORMAL; // Track mode changes

void traffic_light_init(void) {
    current_mode = MODE_NORMAL;
    current_state = STATE_ROAD1_GREEN_ROAD2_RED;
    state_timer = 0;
    blink_timer = 0;
    temp_duration = red_duration;
    last_temp_duration = temp_duration;
    last_mode = MODE_NORMAL;
    lcd_update_flag = 0;
    
    // Draw static screen elements once
    draw_static_screen();
    
    // Draw initial traffic lights
    draw_traffic_lights();
    
    // Display mode info
    display_mode_info();
}

void traffic_light_run(void) {
    // Handle button inputs
    handle_buttons();
    
    // Track state and mode changes
    static TrafficState_t last_state = STATE_ROAD1_RED_ROAD2_YELLOW; // Initialize to different state to force first draw
    static uint8_t first_run = 1;
    TrafficState_t previous_state = current_state;
    
    // Update timers
    state_timer++;
    blink_timer++;
    if(blink_timer >= 10) {  // Reset blink timer for 2Hz (10 cycles = 500ms, so full cycle is 500ms)
        blink_timer = 0;
    }
    
    // Run current mode - this may change current_state
    switch(current_mode) {
        case MODE_NORMAL:
            mode_normal();
            break;
        case MODE_RED_CONFIG:
        case MODE_GREEN_CONFIG:
        case MODE_YELLOW_CONFIG:
            mode_config(current_mode);
            break;
    }
    
    // Check if state or mode changed AFTER running the mode logic
    uint8_t state_changed = (last_state != current_state) || first_run;
    uint8_t mode_changed = (last_mode != current_mode);
    
    // Display update logic
    if(current_mode == MODE_NORMAL) {
        // In normal mode, update display every 20 cycles (1 second for countdown)
        lcd_update_flag++;
        if(lcd_update_flag >= 20 || state_changed || mode_changed) {
            lcd_update_flag = 0;
            display_mode_info();  // Update countdown
        }
        
        // Redraw traffic lights only when state changes or mode enters
        if(state_changed || mode_changed) {
            draw_traffic_lights();
        }
    } else {
        // In config modes
        // Full screen redraw only when mode changes
        if(mode_changed) {
            draw_static_screen();
            display_mode_info();
            // Draw all lights in off state initially
            uint16_t road1_x = 60;
            uint16_t road1_y = 100;
            uint16_t road2_x = 180;
            uint16_t road2_y = 100;
            draw_light(road1_x, road1_y, LIGHT_RED, 0);
            draw_light(road1_x, road1_y + 30, LIGHT_YELLOW, 0);
            draw_light(road1_x, road1_y + 60, LIGHT_GREEN, 0);
            draw_light(road2_x, road2_y, LIGHT_RED, 0);
            draw_light(road2_x, road2_y + 30, LIGHT_YELLOW, 0);
            draw_light(road2_x, road2_y + 60, LIGHT_GREEN, 0);
        }
        
        // Update mode info only when value changes
        if(last_temp_duration != temp_duration) {
            display_mode_info();
            last_temp_duration = temp_duration;
        }
        
        // Blink only the specific circles being configured at 2Hz
        // Redraw only when blink state changes (every 5 cycles = 250ms)
        static uint8_t last_blink_state = 0;
        uint8_t current_blink_state = (blink_timer < 5) ? 1 : 0;
        
        if(current_blink_state != last_blink_state || mode_changed) {
            uint16_t road1_x = 60;
            uint16_t road1_y = 100;
            uint16_t road2_x = 180;
            uint16_t road2_y = 100;
            
            // Only redraw the specific light being configured
            if(current_mode == MODE_RED_CONFIG) {
                draw_light(road1_x, road1_y, LIGHT_RED, current_blink_state);
                draw_light(road2_x, road2_y, LIGHT_RED, current_blink_state);
            } else if(current_mode == MODE_YELLOW_CONFIG) {
                draw_light(road1_x, road1_y + 30, LIGHT_YELLOW, current_blink_state);
                draw_light(road2_x, road2_y + 30, LIGHT_YELLOW, current_blink_state);
            } else if(current_mode == MODE_GREEN_CONFIG) {
                draw_light(road1_x, road1_y + 60, LIGHT_GREEN, current_blink_state);
                draw_light(road2_x, road2_y + 60, LIGHT_GREEN, current_blink_state);
            }
            
            last_blink_state = current_blink_state;
        }
    }
    
    last_state = current_state;
    last_mode = current_mode;
    first_run = 0;  // Clear first run flag
}

void mode_normal(void) {
    uint16_t duration_in_cycles;
    
    switch(current_state) {
        case STATE_ROAD1_GREEN_ROAD2_RED:
            duration_in_cycles = green_duration * 20; // Convert seconds to 50ms cycles
            if(state_timer >= duration_in_cycles) {
                current_state = STATE_ROAD1_YELLOW_ROAD2_RED;
                reset_state_timer();
            }
            break;
            
        case STATE_ROAD1_YELLOW_ROAD2_RED:
            duration_in_cycles = yellow_duration * 20;
            if(state_timer >= duration_in_cycles) {
                current_state = STATE_ROAD1_RED_ROAD2_GREEN;
                reset_state_timer();
            }
            break;
            
        case STATE_ROAD1_RED_ROAD2_GREEN:
            duration_in_cycles = green_duration * 20;
            if(state_timer >= duration_in_cycles) {
                current_state = STATE_ROAD1_RED_ROAD2_YELLOW;
                reset_state_timer();
            }
            break;
            
        case STATE_ROAD1_RED_ROAD2_YELLOW:
            duration_in_cycles = yellow_duration * 20;
            if(state_timer >= duration_in_cycles) {
                current_state = STATE_ROAD1_GREEN_ROAD2_RED;
                reset_state_timer();
            }
            break;
    }
}

void mode_config(TrafficMode_t mode) {
    // In configuration mode, all lights are off except the one being configured
    // The configured light blinks at 2Hz (toggle every 10 cycles of 50ms)
    if(blink_timer >= 10) {
        blink_timer = 0;
    }
}

void handle_buttons(void) {
    // Button 0: Mode selection (cycles through modes 1-4)
    if(button_count[0] == 1) {
        current_mode++;
        if(current_mode > MODE_YELLOW_CONFIG) {
            current_mode = MODE_NORMAL;
        }
        
        // Reset timers when changing mode
        reset_state_timer();
        blink_timer = 0;
        lcd_update_flag = 0;  // Force immediate update
        
        // Set temp_duration based on current mode
        switch(current_mode) {
            case MODE_RED_CONFIG:
                temp_duration = red_duration;
                break;
            case MODE_GREEN_CONFIG:
                temp_duration = green_duration;
                break;
            case MODE_YELLOW_CONFIG:
                temp_duration = yellow_duration;
                break;
            default:
                break;
        }
    }
    
    // Button 1: Increase value (only in config modes, including RED mode)
    if(button_count[1] == 1 && current_mode != MODE_NORMAL) {
        temp_duration++;
        if(temp_duration > 99) {
            temp_duration = 1;
        }
        lcd_update_flag = 0;  // Force immediate update
        last_temp_duration = temp_duration - 1; // Force display update
    }
    
    // Button 2: Confirm value (only in config modes)
    if(button_count[2] == 1 && current_mode != MODE_NORMAL) {
        // Validate before saving
        uint8_t is_valid = 0;
        
        switch(current_mode) {
            case MODE_RED_CONFIG:
                // Check if red = green + yellow
                if(temp_duration == (green_duration + yellow_duration)) {
                    red_duration = temp_duration;
                    is_valid = 1;
                } else {
                    // Invalid - keep old value, don't save
                    temp_duration = red_duration;
                    is_valid = 0;
                }
                break;
            case MODE_GREEN_CONFIG:
                // When changing green, update red accordingly
                green_duration = temp_duration;
                red_duration = green_duration + yellow_duration;
                is_valid = 1;
                break;
            case MODE_YELLOW_CONFIG:
                // When changing yellow, update red accordingly
                yellow_duration = temp_duration;
                red_duration = green_duration + yellow_duration;
                is_valid = 1;
                break;
            default:
                break;
        }
        
        if(is_valid) {
            // Return to normal mode after confirming
            current_mode = MODE_NORMAL;
            reset_state_timer();
            lcd_update_flag = 0;  // Force immediate update
            last_temp_duration = 0;
            // Don't set last_mode here - let traffic_light_run() detect the mode change
        } else {
            // If invalid, force update to show rejected value returned to old value
            lcd_update_flag = 0;
            last_temp_duration = temp_duration - 1;
        }
    }
}

// Draw static elements once (background, labels, instructions)
void draw_static_screen(void) {
    // Clear entire display area
    lcd_Fill(0, 0, 240, 320, WHITE);
    
    // Draw labels for traffic lights
    lcd_ShowStr(25, 65, "Road 1", BLACK, WHITE, 16, 0);
    lcd_ShowStr(145, 65, "Road 2", BLACK, WHITE, 16, 0);
}

void draw_traffic_lights(void) {
    // Road 1 traffic lights (left side)
    uint16_t road1_x = 60;
    uint16_t road1_y = 100;
    
    // Road 2 traffic lights (right side)  
    uint16_t road2_x = 180;
    uint16_t road2_y = 100;
    
    if(current_mode == MODE_NORMAL) {
        // Clear traffic light area and redraw labels to prevent artifacts
        lcd_Fill(0, 50, 240, 200, WHITE);
        lcd_ShowStr(25, 65, "Road 1", BLACK, WHITE, 16, 0);
        lcd_ShowStr(145, 65, "Road 2", BLACK, WHITE, 16, 0);
        
        // Normal operation - draw lights based on current state
        switch(current_state) {
            case STATE_ROAD1_GREEN_ROAD2_RED:
                draw_light(road1_x, road1_y, LIGHT_RED, 0);
                draw_light(road1_x, road1_y + 30, LIGHT_YELLOW, 0);
                draw_light(road1_x, road1_y + 60, LIGHT_GREEN, 1);
                
                draw_light(road2_x, road2_y, LIGHT_RED, 1);
                draw_light(road2_x, road2_y + 30, LIGHT_YELLOW, 0);
                draw_light(road2_x, road2_y + 60, LIGHT_GREEN, 0);
                break;
                
            case STATE_ROAD1_YELLOW_ROAD2_RED:
                draw_light(road1_x, road1_y, LIGHT_RED, 0);
                draw_light(road1_x, road1_y + 30, LIGHT_YELLOW, 1);
                draw_light(road1_x, road1_y + 60, LIGHT_GREEN, 0);
                
                draw_light(road2_x, road2_y, LIGHT_RED, 1);
                draw_light(road2_x, road2_y + 30, LIGHT_YELLOW, 0);
                draw_light(road2_x, road2_y + 60, LIGHT_GREEN, 0);
                break;
                
            case STATE_ROAD1_RED_ROAD2_GREEN:
                draw_light(road1_x, road1_y, LIGHT_RED, 1);
                draw_light(road1_x, road1_y + 30, LIGHT_YELLOW, 0);
                draw_light(road1_x, road1_y + 60, LIGHT_GREEN, 0);
                
                draw_light(road2_x, road2_y, LIGHT_RED, 0);
                draw_light(road2_x, road2_y + 30, LIGHT_YELLOW, 0);
                draw_light(road2_x, road2_y + 60, LIGHT_GREEN, 1);
                break;
                
            case STATE_ROAD1_RED_ROAD2_YELLOW:
                draw_light(road1_x, road1_y, LIGHT_RED, 1);
                draw_light(road1_x, road1_y + 30, LIGHT_YELLOW, 0);
                draw_light(road1_x, road1_y + 60, LIGHT_GREEN, 0);
                
                draw_light(road2_x, road2_y, LIGHT_RED, 0);
                draw_light(road2_x, road2_y + 30, LIGHT_YELLOW, 1);
                draw_light(road2_x, road2_y + 60, LIGHT_GREEN, 0);
                break;
        }
    } else {
        // Configuration mode - show lights in their proper colors but dimmed (off state)
        // Only the configured light blinks
        uint8_t blink_state = (blink_timer < 5) ? 1 : 0; // Blink at 2Hz
        
        // Draw the blinking light being configured
        switch(current_mode) {
            case MODE_RED_CONFIG:
                // Red lights blink, others stay off
                draw_light(road1_x, road1_y, LIGHT_RED, blink_state);
                draw_light(road1_x, road1_y + 30, LIGHT_YELLOW, 0);
                draw_light(road1_x, road1_y + 60, LIGHT_GREEN, 0);
                
                draw_light(road2_x, road2_y, LIGHT_RED, blink_state);
                draw_light(road2_x, road2_y + 30, LIGHT_YELLOW, 0);
                draw_light(road2_x, road2_y + 60, LIGHT_GREEN, 0);
                break;
            case MODE_GREEN_CONFIG:
                // Green lights blink, others stay off
                draw_light(road1_x, road1_y, LIGHT_RED, 0);
                draw_light(road1_x, road1_y + 30, LIGHT_YELLOW, 0);
                draw_light(road1_x, road1_y + 60, LIGHT_GREEN, blink_state);
                
                draw_light(road2_x, road2_y, LIGHT_RED, 0);
                draw_light(road2_x, road2_y + 30, LIGHT_YELLOW, 0);
                draw_light(road2_x, road2_y + 60, LIGHT_GREEN, blink_state);
                break;
            case MODE_YELLOW_CONFIG:
                // Yellow lights blink, others stay off
                draw_light(road1_x, road1_y, LIGHT_RED, 0);
                draw_light(road1_x, road1_y + 30, LIGHT_YELLOW, blink_state);
                draw_light(road1_x, road1_y + 60, LIGHT_GREEN, 0);
                
                draw_light(road2_x, road2_y, LIGHT_RED, 0);
                draw_light(road2_x, road2_y + 30, LIGHT_YELLOW, blink_state);
                draw_light(road2_x, road2_y + 60, LIGHT_GREEN, 0);
                break;
            default:
                break;
        }
    }
}

void draw_light(uint16_t x, uint16_t y, LightColor_t color, uint8_t is_on) {
    uint16_t light_color;
    
    if(is_on) {
        switch(color) {
            case LIGHT_RED:
                light_color = RED;
                break;
            case LIGHT_GREEN:
                light_color = GREEN;
                break;
            case LIGHT_YELLOW:
                light_color = YELLOW;
                break;
            default:
                light_color = GRAY;
                break;
        }
    } else {
        light_color = GRAY; // Off state
    }
    
    // Draw circle for traffic light
    lcd_DrawCircle(x, y, light_color, 12, 1);
}

void display_mode_info(void) {
    // Clear info area - top section
    lcd_Fill(0, 0, 240, 50, WHITE);
    
    // Display current mode
    switch(current_mode) {
        case MODE_NORMAL:
            lcd_StrCenter(0, 5, "MODE: NORMAL", BLACK, WHITE, 16, 1);
            // Display remaining time for current state
            uint16_t remaining_time = 0;
            uint16_t total_duration = 0;
            switch(current_state) {
                case STATE_ROAD1_GREEN_ROAD2_RED:
                case STATE_ROAD1_RED_ROAD2_GREEN:
                    total_duration = green_duration * 20;
                    remaining_time = (total_duration > state_timer) ? (total_duration - state_timer) / 20 : 0;
                    break;
                case STATE_ROAD1_YELLOW_ROAD2_RED:
                case STATE_ROAD1_RED_ROAD2_YELLOW:
                    total_duration = yellow_duration * 20;
                    remaining_time = (total_duration > state_timer) ? (total_duration - state_timer) / 20 : 0;
                    break;
            }
            lcd_ShowStr(80, 25, "Time:", BLACK, WHITE, 16, 1);
            lcd_ShowIntNum(120, 25, remaining_time, 2, BLACK, WHITE, 16);
            lcd_ShowStr(150, 25, "s", BLACK, WHITE, 16, 1);
            lcd_StrCenter(0, 45, "RED SHOULD EQUAL GREEN PLUS RED BEFORE SAVE", BLACK, WHITE, 16, 1);
            break;
            
        case MODE_RED_CONFIG:
            lcd_StrCenter(0, 5, "RED CONFIG", BLACK, WHITE, 16, 0);
            lcd_ShowStr(20, 25, "Red:", BLACK, WHITE, 16, 0);
            lcd_ShowIntNum(60, 25, temp_duration, 2, BLACK, WHITE, 16);
            lcd_ShowStr(85, 25, "s", BLACK, WHITE, 16, 0);
            break;
            
        case MODE_GREEN_CONFIG:
            lcd_StrCenter(0, 5, "GREEN CONFIG", BLACK, WHITE, 16, 0);
            lcd_ShowStr(20, 25, "Green:", BLACK, WHITE, 16, 0);
            lcd_ShowIntNum(75, 25, temp_duration, 2, BLACK, WHITE, 16);
            lcd_ShowStr(100, 25, "s", BLACK, WHITE, 16, 0);
            break;
            
        case MODE_YELLOW_CONFIG:
            lcd_StrCenter(0, 5, "YELLOW CONFIG", BLACK, WHITE, 16, 0);
            lcd_ShowStr(20, 25, "Yellow:", BLACK, WHITE, 16, 0);
            lcd_ShowIntNum(85, 25, temp_duration, 2, BLACK, WHITE, 16);
            lcd_ShowStr(110, 25, "s", BLACK, WHITE, 16, 0);
            break;
    }
}

void reset_state_timer(void) {
    state_timer = 0;
}