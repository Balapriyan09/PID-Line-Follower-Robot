/*
 * motor.h
 *
 *  Created on: Feb 21, 2026
 *      Author: Balapriyan
 */

#ifndef MOTOR_H
#define MOTOR_H

#include "stm32f4xx_hal.h"
void motor_stop(void);
void motor_update(int pid,int speed);
void hard_right_turn();
void hard_left_turn();
void turnLeft(int L, int R);
void turnRight(int L, int R);

void distance(uint16_t dist);
void motor(int LPWM,int RPWM);

#endif
