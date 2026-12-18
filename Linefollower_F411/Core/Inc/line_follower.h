/*
 * line_follower.h
 *
 *  Created on: Feb 21, 2026
 *      Author: Balapriyan
 */
/*
 * line_follower.h
 *
 *  Created on: Feb 2026
 *      Author: Balapriyan
 */

#ifndef INC_LINE_FOLLOWER_H_
#define INC_LINE_FOLLOWER_H_

#include "main.h"
#include "sensors.h"
#include "motor.h"

/* ---------------- CONFIGURATION ---------------- */

#define SENSOR_COUNT        8
#define LINE_THRESHOLD      2200

/* ---------------- PID PARAMETERS ---------------- */

extern float Kp;
extern float Ki;
extern float Kd;

/* ---------------- SPEED ---------------- */

extern int base_speed;

/* ---------------- SENSOR DATA ---------------- */

extern uint16_t sensor_adc[SENSOR_COUNT];

/* ---------------- PID VARIABLES ---------------- */

//extern int32_t error;


/* ---------------- FUNCTION PROTOTYPES ---------------- */

/* main control loop */
void line_follow_loop(void);

/* PID computation */
int16_t compute_pid(int16_t error);

/* speed control */
int adaptive_speed(int32_t error);

/* line detection */
uint8_t center_on_line(void);
uint8_t all_white(void);
uint8_t all_black(void);

/* line recovery */
void handle_line_lost(void);

void PID_Controller();

#endif /* INC_LINE_FOLLOWER_H_ */
