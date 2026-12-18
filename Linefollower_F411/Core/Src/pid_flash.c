/*
 * pid_flash.c
 *
 *  Created on: Feb 22, 2026
 *      Author: Balapriyan
 */


#include "stm32f4xx_hal.h"
#include "pid_flash.h"

// Use last flash sector (STM32F411, 128KB Flash => Sector 11 at 0x080E0000)

#define PID_MAGIC 0xDEADBEEF
#define PID_FLASH_ADDRESS 0x08060000

static uint32_t PID_CalculateChecksum(PID_Data_t *data)
{
    uint32_t *ptr = (uint32_t*)data;
    uint32_t sum = 0;

    for(int i = 0; i < 4; i++)
    {
        sum ^= ptr[i];
    }

    return sum;
}

void PID_SaveToFlash(float Kp, float Ki, float Kd)
{
    PID_Data_t pid;

    pid.magic = PID_MAGIC;
    pid.Kp = Kp;
    pid.Ki = Ki;
    pid.Kd = Kd;
    pid.checksum = PID_CalculateChecksum(&pid);

    HAL_FLASH_Unlock();

    FLASH_EraseInitTypeDef erase;
    uint32_t SectorError;

    erase.TypeErase = FLASH_TYPEERASE_SECTORS;
    erase.Sector = FLASH_SECTOR_7;
    erase.NbSectors = 1;
    erase.VoltageRange = FLASH_VOLTAGE_RANGE_3;

    if(HAL_FLASHEx_Erase(&erase, &SectorError) != HAL_OK)
    {
        HAL_FLASH_Lock();
        return;
    }

    uint32_t *data = (uint32_t*)&pid;

    for(int i = 0; i < sizeof(PID_Data_t)/4; i++)
    {
        HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD,
                          PID_FLASH_ADDRESS + (i * 4),
                          data[i]);
    }

    HAL_FLASH_Lock();
}
void PID_LoadFromFlash(float *Kp, float *Ki, float *Kd)
{
    PID_Data_t *pid = (PID_Data_t*)PID_FLASH_ADDRESS;

    if(pid->magic != PID_MAGIC)
    {
        // Flash empty or corrupted
        *Kp = 0.6f;
        *Ki = 0.0f;
        *Kd = 4.0f;
        return;
    }

    uint32_t calculated = PID_CalculateChecksum((PID_Data_t*)pid);

    if(calculated != pid->checksum)
    {
        // Corrupted data
        *Kp = 0.6f;
        *Ki = 0.0f;
        *Kd = 4.0f;
        return;
    }

    *Kp = pid->Kp;
    *Ki = pid->Ki;
    *Kd = pid->Kd;
}
