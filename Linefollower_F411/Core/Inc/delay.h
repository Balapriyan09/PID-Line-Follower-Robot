/*
 * delay.h
 *
 *  Created on: Feb 22, 2026
 *      Author: Balapriyan
 */

#ifndef DWT_DELAY_H
#define DWT_DELAY_H

#include "stdint.h"      // for uint32_t
#include "stm32f4xx_hal.h"

// Initialize DWT cycle counter (call once in main)

static void DWT_Init(void)
// Delay in microseconds
void delay_us(uint32_t us);

#endif
