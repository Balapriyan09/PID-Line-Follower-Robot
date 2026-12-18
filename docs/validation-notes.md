# Validation notes — STM32F411 line follower

These are source-review findings, not evidence of hardware testing.

## Build / configuration

- `.ioc` and `.cproject` identify STM32F411CEUx, STM32CubeIDE, GNU Arm GCC, and STM32Cube FW_F4 V1.28.3.
- ADC1 scans eight channels in continuous mode with DMA2 Stream 0.
- TIM3 PWM is configured with prescaler 3 and period 999; channel 1/2 are used for the motor commands.
- I2C1 is configured for 100 kHz and drives the SSD1306 at address `0x3C`.

## Review before hardware operation

- Confirm actual sensor orientation and analog output polarity; the code marks an input active when `sensor_adc[i] >= 2200`.
- Confirm line position weights and the centre reference `45` match sensor geometry.
- The active controller is PD (`Kp` and `Kd`); `Ki` is exposed by the menu but not used in the control output.
- The line-loss / all-sensors branches contain blocking loops and fixed delays; test recovery on every expected track pattern and add a timeout or safe-stop strategy where required.
- Review `motor()` mapping and zero/negative command behavior, H-bridge direction polarity, PWM range and motor current limits.
- `PID_FLASH_ADDRESS` is `0x08060000`, and the code erases `FLASH_SECTOR_7`. The supplied Flash linker script currently declares 512 KiB as application flash. Reserve sector 7 (application region ends before `0x08060000`) to prevent the application image from colliding with saved tuning data.
- `PID_SaveToFlash()` / `PID_LoadFromFlash()` should be exercised with erased, valid and corrupted records; check erase/program return statuses and power-loss behavior.
- Validate emergency stop, boot state, watchdog/fault response, battery undervoltage and motor-driver thermal/current limits.

## Additional observations from the supplied source

- `motor()` uses `map(input) = input * 400 / 950 + 400`; consequently, `motor(0, 0)` selects the reverse-direction branches and a compare value of 400. `motor_stop()` explicitly sets both compares to zero. Confirm that callers cannot accidentally use `motor(0, 0)` as a stop command.
- `Core/Inc/delay.h` contains `static void DWT_Init(void)` without a terminating semicolon or body. It is not included by the current source files, but fix the declaration before using this header.
- `turnLeft()`, `turnRight()`, `distance()` and the line-loss/crossing handling contain blocking loops or timing assumptions. Add bounded recovery and stop conditions for the robot's real operating environment.
