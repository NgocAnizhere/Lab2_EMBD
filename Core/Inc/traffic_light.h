/*
 * traffic_light.h
 *
 *  Created on: Nov 5, 2025
 *      Author: GitHub Copilot
 */

#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

// Forward declarations - actual includes will be in the .c file
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

// Traffic light modes
typedef enum {
    MODE_NORMAL = 1,
    MODE_RED_CONFIG = 2,
    MODE_GREEN_CONFIG = 3,
    MODE_YELLOW_CONFIG = 4
} TrafficMode_t;

// Traffic light states for normal operation
typedef enum {
    STATE_ROAD1_GREEN_ROAD2_RED,
    STATE_ROAD1_YELLOW_ROAD2_RED,
    STATE_ROAD1_RED_ROAD2_GREEN,
    STATE_ROAD1_RED_ROAD2_YELLOW
} TrafficState_t;

// Light colors
typedef enum {
    LIGHT_RED,
    LIGHT_GREEN,
    LIGHT_YELLOW
} LightColor_t;

// Global variables
extern TrafficMode_t current_mode;
extern TrafficState_t current_state;
extern uint8_t red_duration;
extern uint8_t green_duration;
extern uint8_t yellow_duration;
extern uint8_t temp_duration;
extern uint16_t state_timer;
extern uint16_t blink_timer;

// Function prototypes
void traffic_light_init(void);
void traffic_light_run(void);
void draw_static_screen(void);
void draw_traffic_lights(void);
void draw_light(uint16_t x, uint16_t y, LightColor_t color, uint8_t is_on);
void display_mode_info(void);
void handle_buttons(void);
void mode_normal(void);
void mode_config(TrafficMode_t mode);
void reset_state_timer(void);

#endif /* INC_TRAFFIC_LIGHT_H_ */