/*
 * oled_menu.c
 *
 *  Created on: Feb 21, 2026
 *      Author: Balapriyan
 */


#include "oled_menu.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include "stm32f4xx_hal.h"
//#include "pid_flash.h"
#include "sensors.h"


/* ================= SYSTEM MODE ================= */

volatile SystemMode systemMode = MODE_MENU;
//extern uint8_t s;
/* ================= MENU PAGE ================= */

MenuPage currentPage = PAGE_PID_Kp;
extern uint16_t sensor_adc[SENSOR_COUNT];

/* ================= PARAMETERS ================= */

extern float Kp;
extern float Kd;
extern float Ki;
extern int base_speed;
uint8_t speed_mode_index = 4;

uint16_t speed_modes[5] = {200,300,400,500,600};

uint8_t calibration_done = 0;

/* ================= BUTTON DEBOUNCE ================= */

uint32_t last_btn_time = 0;
#define DEBOUNCE_TIME 150

/* ================= BUTTON READ ================= */

uint8_t read_button(GPIO_TypeDef *port, uint16_t pin)
{
    static uint8_t prev_state[4] = {1,1,1,1};
    uint8_t index = 0;

    if(port==GPIOA && pin==GPIO_PIN_8) index = 0;
    if(port==GPIOB && pin==GPIO_PIN_2) index = 1;
    if(port==GPIOB && pin==GPIO_PIN_10) index = 2;

    uint8_t current = HAL_GPIO_ReadPin(port,pin);

    if(prev_state[index] == 1 && current == 0)
    {
        HAL_Delay(20);   // debounce
        prev_state[index] = 0;
        return 1;
    }

    if(current == 1)
        prev_state[index] = 1;

    return 0;
}

/* ================= FAST SENSOR READ ================= */

//static inline uint8_t read_sensors()
//{
//    uint32_t idr = GPIOA->IDR;
//
//    uint8_t s1 = !(idr >> 2) & 1;
//    uint8_t s2 = !(idr >> 3) & 1;
//    uint8_t s3 = !(idr >> 4) & 1;
//    uint8_t s4 = !(idr >> 5) & 1;
//    uint8_t s5 = !(idr >> 6) & 1;
//
//    return (s1<<4)|(s2<<3)|(s3<<2)|(s4<<1)|s5;
//}
static inline uint16_t read_sensor(uint8_t index)
{
    return sensor_adc[index];
}

/* ================= OLED INTEGER PRINT ================= */

void oled_print_int(int x, int y, int value)
{
    char buf[6];
    int i=0;

    if(value==0)
    {
        buf[i++]='0';
    }
    else
    {
        char temp[6];
        int j=0;

        if(value<0)
        {
            buf[i++]='-';
            value=-value;
        }

        while(value>0)
        {
            temp[j++]=(value%10)+'0';
            value/=10;
        }

        while(j>0)
        {
            buf[i++]=temp[--j];
        }
    }

    buf[i]='\0';

    ssd1306_SetCursor(x,y);
    ssd1306_WriteString(buf,Font_7x10,White);
}

/* ================= FLOAT PRINT ================= */

void oled_print_float2(int x,int y,float value)
{
    int v=(int)(value*100);

    int integer=v/100;
    int decimal=v%100;

    oled_print_int(x,y,integer);

    ssd1306_SetCursor(x+18,y);
    ssd1306_WriteString(".",Font_7x10,White);

    oled_print_int(x+25,y,decimal);
}

/* ================= MENU BUTTON CONTROL ================= */

void menu_buttons()
{
    /* NEXT PAGE */

    if(read_button(GPIOB,GPIO_PIN_10))
    {
        currentPage++;

        if(currentPage>PAGE_CALIB)
            currentPage=PAGE_PID_Kp;
    }

    /* INCREASE */

    if(read_button(GPIOB,GPIO_PIN_2))
    {
        switch(currentPage)
        {
        case PAGE_PID_Kp:
//            Kp=1.1;
//            PID_SaveToFlash( Kp, Ki,Kd);
            break;
        case PAGE_PID_Kd:
                    Kd+=0.5;
//                    PID_SaveToFlash( Kp, Ki,Kd);
        break;
        case PAGE_PID_Ki:
                           Ki+=0.001;
//                           PID_SaveToFlash( Kp, Ki,Kd);
               break;


        case PAGE_SPEED:
            if(speed_mode_index<4)
                speed_mode_index++;
            base_speed =speed_modes[speed_mode_index];

        break;

        case PAGE_CALIB:
            calibration_done=1;
        break;

        default:
        break;
        }
    }

    /* DECREASE */

    if(read_button(GPIOA,GPIO_PIN_8))
    {
        switch(currentPage)
        {
        case PAGE_PID_Kp:
            if(Kp>0.1){
                Kp-=1.1;
//                PID_SaveToFlash( Kp, Ki,Kd);
            }
            break;
        case PAGE_PID_Kd:
        	 if(Kd>0.1){
			 	 Kd-=0.5;
//			 	 PID_SaveToFlash( Kp, Ki,Kd);
        	 }
        	 break;
        case PAGE_PID_Ki:
        	 if(Ki>0.001){
        		 Ki-=0.001;
//        		 PID_SaveToFlash( Kp, Ki,Kd);
        	 }
              break;
        case PAGE_SPEED:
            if(speed_mode_index>0)
                speed_mode_index--;
             base_speed =speed_modes[speed_mode_index];
              break;

        default:
        break;
        }
    }
}

/* ================= OLED DRAW ================= */

uint32_t oled_timer=0;

void draw_menu()
{
    if(HAL_GetTick()-oled_timer<100)
        return;

    oled_timer=HAL_GetTick();

    ssd1306_Fill(Black);

    /* ===== PAGE 1 PID ===== */

    if(currentPage==PAGE_PID_Kp||currentPage==PAGE_PID_Kd||currentPage==PAGE_PID_Ki)
    {
        ssd1306_SetCursor(0,0);
        ssd1306_WriteString("PID TUNING",Font_7x10,White);

        ssd1306_SetCursor(0,20);
        ssd1306_WriteString("Kp:",Font_7x10,White);

        oled_print_float2(25,20,Kp);

        ssd1306_SetCursor(0,35);
        ssd1306_WriteString("Kd:",Font_7x10,White);

        oled_print_float2(25,35,Kd);

        ssd1306_SetCursor(0,50);
        ssd1306_WriteString("Ki:",Font_7x10,White);

        oled_print_float2(25,50,Ki*100);

    }

    /* ===== PAGE 2 SENSOR ===== */
    else if(currentPage == PAGE_SENSOR)
    {
        ssd1306_SetCursor(0,0);
        ssd1306_WriteString("SENSOR TEST", Font_7x10, White);

        for(int i = 0; i < 8; i++)
        {
            ssd1306_SetCursor(0, 12 + i*8);

            ssd1306_WriteString("S", Font_6x8, White);
            oled_print_int(8, 12 + i*8, i+1);

            ssd1306_WriteString(":", Font_6x8, White);

            oled_print_int(20, 12 + i*8, sensor_adc[i]);
            uint16_t value = sensor_adc[i];

            oled_print_int(20, 12 + i*8, value);

            ssd1306_SetCursor(70, 12 + i*8);

            if(value > LINE_THRESHOLD)
                ssd1306_WriteString("B", Font_6x8, White);
            else
                ssd1306_WriteString("W", Font_6x8, White);
        }


    }

    /* ===== PAGE 3 SPEED ===== */

    else if(currentPage==PAGE_SPEED)
    {
        ssd1306_SetCursor(0,0);
        ssd1306_WriteString("SPEED MODE",Font_7x10,White);

        ssd1306_SetCursor(0,20);

        if(speed_mode_index==0)
            ssd1306_WriteString("LOW",Font_11x18,White);

        if(speed_mode_index==1)
            ssd1306_WriteString("MED_LOW",Font_11x18,White);

        if(speed_mode_index==2)
            ssd1306_WriteString("MED",Font_11x18,White);
        if(speed_mode_index==3)
            ssd1306_WriteString("MED_HIGH",Font_11x18,White);
        if(speed_mode_index==4)
            ssd1306_WriteString("HIGH",Font_11x18,White);

        ssd1306_SetCursor(0,50);
        ssd1306_WriteString("PWM:",Font_7x10,White);

        oled_print_int(35,50,speed_modes[speed_mode_index]);
    }

    /* ===== PAGE 4 CALIBRATION ===== */

    else if(currentPage==PAGE_CALIB)
    {
        ssd1306_SetCursor(0,0);
        ssd1306_WriteString("CALIBRATION",Font_7x10,White);

        if(calibration_done)
        {
            ssd1306_SetCursor(0,25);
            ssd1306_WriteString("DONE",Font_11x18,White);
        }
        else
        {
            ssd1306_SetCursor(0,25);
            ssd1306_WriteString("PRESS BTN2",Font_7x10,White);
        }
    }

    ssd1306_UpdateScreen();
}

/* ================= MENU LOOP ================= */

void menu_loop()
{
    menu_buttons();

    draw_menu();
}
