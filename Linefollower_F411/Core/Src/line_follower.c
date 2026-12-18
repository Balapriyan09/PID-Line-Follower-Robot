///*
// * line_follower.c
// *
// *  Created on: Feb 21, 2026
// *      Author: Balapriyan
// */

#include "line_follower.h"
#include "sensors.h"
#include "motor.h"

#define turn_delay 150
extern int sum_active;
extern int sensor_weight;

extern float Kp;
extern float Kd;
float pid;
extern int base_speed;
extern float center;
extern float error;
float line_position;
extern uint16_t sensor_adc[SENSOR_COUNT];

static int16_t previous_error = 0;
static int8_t last_direction = 0;

 int turn_speed=850;
int right_speed;
int left_speed;
int dir=0;

extern int bit_sensor;


float derivative;

//static uint32_t lost_timer = 0;
//static uint8_t reverse_mode = 0;
/* ---------- STATES ---------- */

void PID_Controller(){

	read_sensors();
	if(sum_active>0) line_position=sensor_weight/sum_active;
	error=center-line_position;

	switch(bit_sensor){
	case 0b01110000: dir=-1;break;
	case 0b01111000: dir=-1;break;
	case 0b01111100: dir=-1;break;
	case 0b00001111: dir=1;break;
	case 0b00011111: dir=1;break;
	case 0b00111111: dir=1;break;
	}
	if(bit_sensor==0){

		if(dir!=0){
			HAL_Delay(turn_delay);
		if(dir==0)
//			while(1){
//			motor_stop();
//			}
			{turnRight(turn_speed,turn_speed);}

		if(dir==1){
			turnRight(turn_speed,turn_speed);
		}
		else
		{
			turnLeft(turn_speed,turn_speed);
		}
//		while(1){
//		motor_stop();
//		}
		}
	}
	else if(bit_sensor==255){

		distance(10);
		read_sensors();
		while(bit_sensor==255){
			motor_stop();
			read_sensors();
		}
		if(bit_sensor==0){
			dir=1;
		}
		else{
			if(bit_sensor>=0&&bit_sensor<=255){
				dir=0;
			}
		}
	}
	derivative=error-previous_error;

	pid=(error*Kp)+(derivative*Kd);
	right_speed=base_speed+pid;
	left_speed=base_speed-pid;

	previous_error=error;

	motor(left_speed,right_speed);

}









































typedef enum
{
    STATE_LINE_FOLLOW,
    STATE_TURN_LEFT,
    STATE_TURN_RIGHT
} RobotState;

//static RobotState state = STATE_LINE_FOLLOW;

uint8_t all_white()
{
    for(int i=0;i<8;i++)
    {
        if(sensor_adc[i] > LINE_THRESHOLD)
            return 0;
    }
    return 1;
}

uint8_t all_black()
{
    for(int i=0;i<8;i++)
    {
        if(sensor_adc[i] < LINE_THRESHOLD)
            return 0;
    }

    return 1;
}
uint8_t center_on_line()
{
    int center = (sensor_adc[3] + sensor_adc[4]) / 2;

    if(center > LINE_THRESHOLD)
        return 1;

    return 0;
}

/* ---------- CORNER DETECTION ---------- */

uint8_t detect_left_corner()
{
    if((sensor_adc[0] > LINE_THRESHOLD &&
       sensor_adc[1] > LINE_THRESHOLD &&
       sensor_adc[2] > LINE_THRESHOLD)||(sensor_adc[0] > LINE_THRESHOLD &&
       sensor_adc[1] > LINE_THRESHOLD)||(sensor_adc[0] > LINE_THRESHOLD && sensor_adc[4] > LINE_THRESHOLD &&sensor_adc[3] > LINE_THRESHOLD &&
    		   sensor_adc[2] > LINE_THRESHOLD&& sensor_adc[1] > LINE_THRESHOLD))
        return 1;

    return 0;
}

uint8_t detect_right_corner()
{
    if((sensor_adc[5] > LINE_THRESHOLD &&sensor_adc[6] > LINE_THRESHOLD &&sensor_adc[7] > LINE_THRESHOLD) ||
    		(sensor_adc[5] > LINE_THRESHOLD && sensor_adc[6] > LINE_THRESHOLD &&sensor_adc[3] > LINE_THRESHOLD && sensor_adc[4] > LINE_THRESHOLD &&
    	       sensor_adc[7] > LINE_THRESHOLD) ||
			   (sensor_adc[6] > LINE_THRESHOLD &&sensor_adc[7] > LINE_THRESHOLD))
        return 1;

    return 0;
}






/* ---------- PID ---------- */

int16_t compute_pid(int16_t error)
{
    int16_t derivative = error - previous_error;
    previous_error = error;

    float raw_pid = (Kp * error) + (Kd * derivative);

    if(raw_pid > 700) raw_pid = 700;
    if(raw_pid < -700) raw_pid = -700;

    return (int16_t)raw_pid;
}


/* ---------- SPEED CONTROL ---------- */

int compute_speed(int16_t error)
{
    if(error < 0) error = -error;

    int speed = base_speed - error/ 2;

    if(speed < 200)
        speed = 200;

    return speed;
}


/* ---------- CORNER SPEED REDUCTION ---------- */

int corner_speed_adjust(uint8_t sensors, int speed)
{
    if(sensors == 0b11000 || sensors == 0b10000 || sensors == 0b11100)
        speed = (speed * 6) / 10;

    if(sensors == 0b00011 || sensors == 0b00001 || sensors == 0b00111)
        speed = (speed * 6) / 10;

    return speed;
}

void handle_line_lost()
{
    static uint32_t lost_timer = 0;
    static uint32_t black_timer = 0;
    static uint8_t reverse_mode = 0;

    /* ---------- LINE LOST (ALL WHITE) ---------- */

    if(all_white())
    {
        if(lost_timer == 0)
            lost_timer = HAL_GetTick();

        /* short loss -> search */

        if((HAL_GetTick() - lost_timer) < 250)
        {
            if(last_direction >= 0)
                hard_right_turn();
            else
                hard_left_turn();

            return;
        }

        /* long loss -> dead end */

        reverse_mode = 1;
    }

    /* ---------- DEAD END RECOVERY ---------- */

    if(reverse_mode)
    {
        motor_update(0,-350);   // reverse slowly

        if(center_on_line())
        {
            reverse_mode = 0;
            lost_timer = 0;
        }

        return;
    }

    /* ---------- INTERSECTION / FINISH ---------- */

    if(all_black())
    {
        if(black_timer == 0)
            black_timer = HAL_GetTick();

        /* short black -> intersection */

        if((HAL_GetTick() - black_timer) < 300)
        {
            motor_update(0, base_speed);
        }
        else
        {
            /* finish line */

            motor_stop();
        }

        return;
    }
    else
    {
        black_timer = 0;
    }

    lost_timer = 0;
}
/* ---------- LINE LOST ---------- */
//
//void handle_line_lost(void){
////{
////    int recovery_pid;
////    int recovery_speed = 250;
////
////    if(previous_error > 0)
////        recovery_pid = 50;
////    else
////        recovery_pid = -250;
////
////    motor_update(recovery_pid, recovery_speed);
////
//	state= STATE_TURN_LEFT;
//}


/* ---------- CORNER ANTICIPATION ---------- */

int corner_anticipation(uint8_t sensors)
{
    if(sensors == 0b11000 || sensors == 0b11100 || sensors == 0b10000)
        return -200;

    if(sensors == 0b00011 || sensors == 0b00111 || sensors == 0b00001)
        return 200;

    return 0;
}


void line_follow_loop()
{
    /* ---------- TURN LEFT MODE ---------- */

//    if(state == STATE_TURN_LEFT)
//    {
//       hard_left_turn();
////    	if(detect_left_corner())
////    	{
////    	    while(!center_on_line())
////    	        hard_left_turn();
////    	}
//        if(center_on_line())
//            state = STATE_LINE_FOLLOW;
//
//        return;
//    }
//
//    /* ---------- TURN RIGHT MODE ---------- */
//
//    if(state == STATE_TURN_RIGHT)
//    {
//       hard_right_turn();
////    	if(detect_right_corner())
////        	{
////        	    while(!center_on_line())
////        	        hard_right_turn();
////        	}
//        if(center_on_line())
//            state = STATE_LINE_FOLLOW;
//
//        return;
//    }

    /* ---------- CORNER DETECTION ---------- */

//    if(detect_left_corner())
//    {
//        state = STATE_TURN_LEFT;
//        return;
//    }
//
//    if(detect_right_corner())
//    {
//        state = STATE_TURN_RIGHT;
//        return;
//    }
	if(detect_left_corner())
    	{
			motor_stop();
    	    while(!center_on_line())

    	        hard_left_turn();
    	}
	if(detect_right_corner())
    	{
		motor_stop();
    	    while(!center_on_line())

    	        hard_right_turn();
    	}

    /* ---------- NORMAL PID ---------- */

    int16_t error = compute_error_com(previous_error);

    if(error == 32767)
    {
        handle_line_lost();
        return;
    }

    int pid = compute_pid(error);
    if(pid > 0)
        last_direction = 1;

    if(pid < 0)
        last_direction = -1;

    int speed = compute_speed(error);
//    speed = corner_speed_adjust(sensors, speed);
    motor_update(pid, speed);

    previous_error = error;
}


/* ---------- MAIN LOOP ---------- */
//
//void line_follow_loop()
//{
//    uint8_t sensors = read_sensors();
//
//    /* ---------- TURN LOCK MODE ---------- */
//
//    if(state == STATE_TURN_LEFT)
//    {
//        hard_left_turn();
//
//        if(sensors & 0b00100) // center sensor found line
//            state = STATE_LINE_FOLLOW;
//
//        return;
//    }
//
//    if(state == STATE_TURN_RIGHT)
//    {
//        hard_right_turn();
//
//        if(sensors & 0b00100)
//            state = STATE_LINE_FOLLOW;
//
//        return;
//    }
//
//    /* ---------- CORNER DETECTION ---------- */
//
//    if((sensors & 0b11000) == 0b11000)
//    {
//        state = STATE_TURN_LEFT;
//        return;
//    }
//
//    if((sensors & 0b00011) == 0b00011)
//    {
//        state = STATE_TURN_RIGHT;
//        return;
//    }
//
//    /* ---------- NORMAL PID ---------- */
//
//    int16_t error = compute_error_weighted(sensors, previous_error);
//
//    if(error == 32767)
//    {
//        handle_line_lost();
//        return;
//    }
//
//    int pid = compute_pid(error);
//
//    pid += corner_anticipation(sensors);
//
//    int speed = compute_speed(error);
//
//    speed = corner_speed_adjust(sensors, speed);
//
//    motor_update(pid, speed);
//}


/* ---------- MAIN LOOP ---------- */

//void line_follow_loop()
//{
//	/* ---------- NORMAL LINE FOLLOW ---------- */
//
//    int16_t error = compute_error_com(previous_error);
//    if(error == 32767)
//     {
//         handle_line_lost();
//         return;
//     }
//
//    int pid = compute_pid(error);
//
//    int speed = compute_speed(error);
//
//    motor_update(pid, speed);
//}

