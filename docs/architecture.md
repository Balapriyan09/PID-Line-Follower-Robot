# STM32F411 line-follower architecture

## Hardware and firmware data path

```mermaid
flowchart TD
    IR[8-channel IR reflectance sensor array] --> ADC[ADC1 scan sequence\nPA7 to PA0]
    ADC --> DMA[DMA2 Stream 0\ncontinuous ADC buffer]
    DMA --> SENS[sensors.c\nthreshold and binary pattern]
    SENS --> POS[Weighted line position\nweights 10,20,...,80]
    POS --> PD[line_follower.c\nerror + proportional and derivative terms]
    PD --> MIX[left = base - u\nright = base + u]
    MIX --> MOTOR[motor.c\nH-bridge direction + PWM]
    MOTOR --> HBRIDGE[Dual H-bridge driver]
    HBRIDGE --> WHEELS[Left and right motors]
    MENU[PA8/PA9/PB2/PB10 buttons] --> OLED_MENU[OLED menu / mode control]
    OLED_MENU <--> OLED[SSD1306 OLED]
    OLED[SSD1306 OLED] --- I2C[I2C1 on PB8/PB9]
    FLASH[Internal Flash sector 7\nPID tuning data] <--> PIDSTORE[pid_flash.c]
    OLED_MENU --> PIDSTORE
    MAIN[main.c superloop] --> ADC
    MAIN --> SENS
    MAIN --> PD
```

## Execution flow

1. `main()` calls `HAL_Init()`, configures the system clock, then initializes GPIO, DMA, ADC1, I2C1, TIM3 and TIM2.
2. SSD1306 initialization runs over I2C1. ADC1 starts continuous 8-rank conversion with DMA2 Stream 0; TIM3 channel 1 and channel 2 start PWM.
3. The superloop debounces the start/mode button on PA9. In menu mode, the firmware samples sensors, stops the motors and runs the OLED menu. In run mode, it calls `PID_Controller()`.
4. `read_sensors()` thresholds the eight DMA values using `LINE_THRESHOLD`, creates the binary sensor pattern, and accumulates the weighted sensor position.
5. `PID_Controller()` computes position error and derivative correction, handles special all-zero/all-one patterns, and asks the motor layer to apply the left/right commands.
6. The motor layer sets direction GPIO and PWM compare values. The OLED menu displays/tunes controller values and speed/calibration pages.

## Control equation actually used

The supplied active `PID_Controller()` uses:

\[
\begin{aligned}
\text{position} &= \frac{\sum_i s_i w_i}{\sum_i s_i} \\
 e &= 45 - \text{position} \\
 u &= K_p e + K_d(e-e_{prev}) \\
 L &= v_{base}-u, \quad R = v_{base}+u
\end{aligned}
\]

The `Ki` variable and menu controls exist, but the current active control equation has no integral accumulation or `Ki` term. Describe the source as PD steering unless an integral term is implemented and tested.

## Design boundaries

This diagram describes the current uploaded firmware only. It does not specify the external sensor board schematic, motor-driver part number, motor ratings, chassis, or power distribution; those must be documented from the actual robot hardware.
