/*
 * pid_flash.h
 *
 *  Created on: Feb 22, 2026
 *      Author: Balapriyan
 */
#ifndef __PID_FLASH_H
#define __PID_FLASH_H

#include "stm32f4xx_hal.h"

#define PID_FLASH_ADDRESS 0x08060000
#define PID_MAGIC 0xDEADBEEF

typedef struct
{
    uint32_t magic;
    float Kp;
    float Ki;
    float Kd;
    uint32_t checksum;
} PID_Data_t;

void PID_SaveToFlash(float Kp, float Ki, float Kd);
void PID_LoadFromFlash(float *Kp, float *Ki, float *Kd);

#endif
