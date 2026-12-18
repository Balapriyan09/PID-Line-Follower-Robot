# STM32F411 Line-Follower Robot

Firmware for an **STM32F411CEU6** two-motor line-following robot, prepared from the supplied `Linefollower_F411.zip` source archive. The project uses an eight-channel reflectance sensor array, ADC1 with DMA, weighted line-position estimation, PD steering, TIM3 PWM motor commands, and an SSD1306 OLED menu over I2C1.

> **Status:** Source import / repository preparation only. No new STM32CubeIDE or GNU Arm build and no hardware test was performed during this preparation. The original `Debug/` binaries and intermediate build products are excluded.

## Controller description — important accuracy note

The active `PID_Controller()` equation in `Core/Src/line_follower.c` is:

```text
error = center - line_position
u = Kp * error + Kd * (error - previous_error)
left_speed  = base_speed - u
right_speed = base_speed + u
```

`Ki` exists in the menu and stored tuning structure, but is not included in the active controller calculation in this source version. This repository therefore calls the implemented steering law **PD**, not a complete PID controller. The uploaded source contains STM32F411 firmware only; no ESP32 firmware was present in the supplied line-follower archive.

## Hardware / configuration summary

| Block | Configured resource |
|---|---|
| MCU | STM32F411CEU6 |
| Reflectance array | 8 ADC inputs, ADC1 scan + DMA2 Stream 0; rank order PA7 through PA0 |
| Motor PWM | TIM3 CH1 / PB4 and CH2 / PB5 |
| Motor direction | PB14/PB15 (left); PB13/PB12 (right) |
| OLED | SSD1306, I2C1 on PB8/PB9, address `0x3C` |
| Buttons | PA9 run/menu; PA8, PB2 and PB10 menu inputs |
| Status LED | PC13 |
| Firmware package | STM32Cube FW_F4 V1.28.3 |

See `docs/architecture.md`, `docs/pin-map.md`, and `docs/validation-notes.md` for the source-derived design, pin assignments and review notes.

## Repository structure

```text
.
├── README.md
├── docs/
│   ├── architecture.md
│   ├── pin-map.md
│   └── validation-notes.md
└── Linefollower_F411/
    ├── .project / .cproject / .mxproject
    ├── Linefollower_F411.ioc
    ├── Core/                  # application and startup sources
    ├── Drivers/               # ST CMSIS + STM32F4 HAL dependencies
    └── STM32F411CEUX_*.ld     # linker scripts
```

`Linefollower_F411/Drivers/` is included as vendor source from ST's STM32CubeF4 v1.28.3 distribution, so this archive is self-contained and does not require a submodule checkout. Retain the ST copyright and licence notices in those files. Official package repository: https://github.com/STMicroelectronics/STM32CubeF4/tree/v1.28.3

## Open and build

1. Install STM32CubeIDE with its GNU Arm Embedded toolchain.
2. Open the workspace and import `Linefollower_F411/` as an existing STM32 project.
3. Check that the project resolves the checked-in `Drivers/` headers and sources; regenerate from `Linefollower_F411.ioc` only if the installed CubeMX package matches the project's FW_F4 v1.28.3 configuration.
4. Build Debug or Release in STM32CubeIDE. No successful build is claimed here.

## Review before powering the robot

- Confirm actual physical sensor order and polarity; the DMA ranks run PA7 to PA0 and the binary threshold is `2200`.
- The `motor()` helper maps an input of zero to a compare value of 400 (`map(0)`), so verify the intended zero-command/deadband behavior before motor operation. Use `motor_stop()` for the explicit zero-PWM stop path.
- Several turn / line-recovery paths use blocking loops without bounded timeouts.
- `pid_flash.c` erases sector 7 at `0x08060000`; the supplied linker script exposes all 512 KiB as application flash. Reserve sector 7 or prove the firmware image cannot overlap the stored calibration data.
- `Core/Inc/delay.h` contains a declaration that should be reviewed before use; it is not referenced by the current source files.
- Verify H-bridge polarity, motor current, power supply, startup state, emergency stop, and fail-safe behavior.

No sensor calibration, motor tuning or track performance claim is made.
