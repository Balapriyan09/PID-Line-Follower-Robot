/*
 * sensor.h
 *
 *  Created on: Feb 21, 2026
 *      Author: Balapriyan
 */
#ifndef SENSORS_H
#define SENSORS_H

#include "main.h"

#define SENSOR_COUNT 8
#define LINE_THRESHOLD 2200
extern uint16_t sensor_adc[SENSOR_COUNT];
void read_sensors();
int16_t compute_error_com(int16_t previous_error);

#endif
