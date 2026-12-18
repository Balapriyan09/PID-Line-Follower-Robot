# Pin map — STM32F411CEU6

The mapping below is derived from `Linefollower_F411.ioc`, `main.c`, `stm32f4xx_hal_msp.c`, `motor.c`, and `ssd1306_conf.h`. Verify against the PCB/wiring before powering the robot.

| Function | MCU pin / peripheral | Evidence in supplied source |
|---|---|---|
| Sensor 0 (DMA rank 1) | PA7 / ADC1_IN7 | ADC rank 1 is channel 7; GPIO mapping in HAL MSP |
| Sensor 1 | PA6 / ADC1_IN6 | ADC rank 2 is channel 6 |
| Sensor 2 | PA5 / ADC1_IN5 | ADC rank 3 is channel 5 |
| Sensor 3 | PA4 / ADC1_IN4 | ADC rank 4 is channel 4 |
| Sensor 4 | PA3 / ADC1_IN3 | ADC rank 5 is channel 3 |
| Sensor 5 | PA2 / ADC1_IN2 | ADC rank 6 is channel 2 |
| Sensor 6 | PA1 / ADC1_IN1 | ADC rank 7 is channel 1 |
| Sensor 7 (DMA rank 8) | PA0 / ADC1_IN0 | ADC rank 8 is channel 0 |
| Left motor PWM | PB4 / TIM3_CH1 | `motor.c` updates TIM3 channel 1 |
| Right motor PWM | PB5 / TIM3_CH2 | `motor.c` updates TIM3 channel 2 |
| Left motor direction | PB14, PB15 | `motor.c` writes GPIOB pins 14/15 |
| Right motor direction | PB13, PB12 | `motor.c` writes GPIOB pins 13/12 |
| OLED SCL / SDA | PB8 / PB9, I2C1 | `.ioc` and SSD1306 config |
| OLED address | `0x3C` (HAL uses shifted address `0x3C << 1`) | `ssd1306_conf.h` |
| Start / mode toggle | PA9 | `check_start_button()` in `main.c` |
| Menu buttons | PA8, PB2, PB10 | `oled_menu.c` and GPIO init |
| Status LED | PC13 | GPIO init and main application |

**Important:** ADC DMA rank order is intentionally recorded as PA7 → PA0. Do not assume `sensor_adc[0]` is the leftmost physical sensor until the board layout is checked. PB0/PB1 are configured as analog-capable pins in MSP code, but the active ADC regular sequence in `main.c` contains only channels 7 through 0 (PA7 through PA0).
