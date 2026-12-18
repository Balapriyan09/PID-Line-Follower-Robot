/*
 * sensor.c
 *
 *  Created on: Feb 21, 2026
 *      Author: Balapriyan
 */

#include "sensors.h"

extern uint16_t sensor_adc[SENSOR_COUNT];
extern uint8_t sensor[SENSOR_COUNT];
int value;
static uint8_t lost_counter = 0;
int sum_active;
int sensor_weight;
int16_t weight[SENSOR_COUNT] = {10,20,30,40,50,60,70,80};
int bit_weight[SENSOR_COUNT]={1,2,4,8,16,32,64,128};
int bit_sensor;
void read_sensors(){
	sum_active=0;
	sensor_weight=0;
	bit_sensor=0;
    for(int i=0;i<SENSOR_COUNT;i++)
    {


        if(sensor_adc[i] <LINE_THRESHOLD) sensor[i]= 0;
        else sensor[i]=1;

        sum_active+=sensor[i];
        sensor_weight+=sensor[i]*weight[i];
        bit_sensor+=sensor[i]*bit_weight[i];

    }

}
//
//int16_t compute_error_com(int16_t previous_error)
//{
//    int16_t weights[SENSOR_COUNT] =
//    {-350,-250,-150,-50,50,150,250,350};
//
//    int32_t numerator = 0;
//    int32_t denominator = 0;
//
//    for(int i=0;i<SENSOR_COUNT;i++)
//    {
//        int value = 4095 - sensor_adc[i];
//
//        if(value < 0) value = 0;
//
//        numerator += value * weights[i];
//        denominator += value;
//    }
//
//    if(denominator < 500)
//    {
//        lost_counter++;
//
//        if(lost_counter > 10)
//            return 32767;
//
//        return previous_error;
//    }
//
//    lost_counter = 0;
//
//    return numerator / denominator;
//}
