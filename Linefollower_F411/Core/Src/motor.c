/*
 * motor.c
 *
 *  Created on: Feb 21, 2026
 *      Author: Balapriyan
 */


#include "motor.h"
#include "sensors.h"
extern uint8_t sensor[SENSOR_COUNT];

extern TIM_HandleTypeDef htim3;
extern int base_speed;
extern int32_t left;
extern int32_t right;
extern int dir;



extern uint16_t test_time;
extern int measured_distance;

void motor_stop(void){
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);

    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
}

void hard_left_turn()
{
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 500);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 500);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_SET);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_RESET);
}


void hard_right_turn()
{
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 500);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2,0);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET);
}
/* ---------------- MOTOR UPDATE ---------------- */
uint16_t map(int input)
{
//    if(input > 900) input = 900;   // safety clamp
    return (input * 400) / 950 + 400;
}

void motor(int RPWM,int LPWM){
	 if(LPWM > 950) LPWM = 950;
	 if(LPWM < -950) LPWM = -950;

	 if(RPWM > 950) RPWM = 950;
	 if(RPWM < -950) RPWM = -950;
	if(LPWM>0){
//		if(LPWM < 500) LPWM = 500;

		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET);

		 __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1,map(LPWM));
	}
	else{
//		if(LPWM >-500) LPWM = -500;

        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET);   // AIN1
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_RESET); // AIN2
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, map(-LPWM));
	}

	if(RPWM>0){
		//if(RPWM < 500) RPWM = 500;

		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_SET);   // BIN1
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET); // BIN2

		__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2,map( RPWM));
	}
	else{
		//if(RPWM >-500) RPWM = -500;

		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);


        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, map(-RPWM));
	}

}
uint32_t millis(void)
{
    return HAL_GetTick();
}

void distance_calibration(uint16_t test_time){
	unsigned long startTime=millis();
	while(millis()-startTime<test_time){
		motor(base_speed,base_speed);

	}
	while(1){
	motor_stop();}
}

void distance(uint16_t dist){
	int time_per_cm = test_time/measured_distance;
	unsigned long moveTime = dist * time_per_cm;
	unsigned long startTime=millis();
	while(millis()-startTime<moveTime){
		motor(base_speed,base_speed);
	}

}

void turnLeft(int L, int R){
	while(sensor[5]!=1){
		motor(L,-R);
		read_sensors();
		dir=0;
	}
}
void turnRight(int L, int R){
	while(sensor[3]!=1){
		motor(-L,R);
		read_sensors();
		dir=0;
	}
}



void motor_update(int pid, int speed)
{
    left  = speed - pid;
    right = speed + pid;

    /* limit */

//    if(left > 700) left = 700;
//    if(left < -700) left = -700;
//
//    if(right > 700) right = 700;
//    if(right < -700) right = -700;


    /* LEFT MOTOR */

    if(left < 0)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET);   // AIN1
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_RESET); // AIN2
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, -left);
    }
    else
    {

    		 HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET);
    		 HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET);
    		 __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, left);
    }

    /* RIGHT MOTOR */

    if(right < 0)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_SET);   // BIN1
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET); // BIN2
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, -right);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, right);
    }
}
