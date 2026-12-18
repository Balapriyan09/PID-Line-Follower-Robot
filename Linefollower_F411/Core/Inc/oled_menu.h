/*
 * oled_menu.h
 *
 *  Created on: Feb 21, 2026
 *      Author: Balapriyan
 */
#ifndef OLED_MENU_H
#define OLED_MENU_H

#include "stm32f4xx_hal.h"
//#include <stdint.h>

/* ====== System Modes ====== */

typedef enum
{
    MODE_RUN = 0,
    MODE_MENU
}SystemMode;

extern volatile SystemMode systemMode;

/* ===== Menu Pages ===== */

typedef enum
{
    PAGE_PID_Kp = 0,PAGE_PID_Kd,PAGE_PID_Ki,
    PAGE_SENSOR,
    PAGE_SPEED,
    PAGE_CALIB
}MenuPage;


/* ===== Variables ===== */

extern float Kp;
extern float Kd;

extern uint8_t speed_mode_index;
extern uint16_t speed_modes[5];

extern uint8_t calibration_done;


/* ===== Functions ===== */

void menu_loop(void);
void menu_buttons(void);
void draw_menu(void);

uint8_t read_button(GPIO_TypeDef *port, uint16_t pin);

#endif
