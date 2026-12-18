/*
 * delay.c
 *
 *  Created on: Feb 22, 2026
 *      Author: Balapriyan
 */

#include "stm32f4xx.h"     // STM32 registers, CoreDebug, DWT, etc.
#include "stdint.h"        // uint32_t
#include "stm32f4xx_hal.h" // optional if using HAL types

static void DWT_Init(void)
{
    if (!(CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk))
        CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void delay_us(uint32_t us)
{
    uint32_t cycles = (HAL_RCC_GetHCLKFreq() / 1000000L) * us;
    uint32_t start = DWT->CYCCNT;
    while ((DWT->CYCCNT - start) < cycles);
}
