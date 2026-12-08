# STM32 Bluetooth RC Car (FreeRTOS)

[한국어](README.ko.md)

A 4WD RC car driven from a smartphone app over Bluetooth. Single-character commands from
the app are received by UART interrupt, passed through FreeRTOS queues, and applied by a
motor state machine.

**KCC AI Semiconductor program, 2-person team project (Nov 2026).** The team built two
cars on the same kit: this manual (Bluetooth) car, which is my part, and an ultrasonic
self-driving car built by my teammate. This repository contains only the manual car.

**My part:** motor PWM and direction control, HC-06 Bluetooth receive path, button and LCD
code, pin assignment and wiring.

<img src="img/manual_car.jpg" width="360">

## Hardware

- NUCLEO-F411RE (STM32F411RE, 100 MHz)
- HC-06 Bluetooth on USART1 (PA15 TX, PB7 RX), 9600 bps, one byte per receive interrupt
- TIM3 PWM 1 kHz, 2 channels for the left and right wheels; motor driver for 4 DC motors
- 3 buttons (PC0–PC2), 16×2 LCD on I2C1
- Motors run from a separate battery; only GND is shared with the board

![HW structure](img/hw_structure.png)

## Software

| Part | Role |
|---|---|
| USART1 ISR | Puts each received character into `rxQueue` (32) and restarts reception |
| CommTask | Waits on `rxQueue`, decodes `F` / `S` / `L` / `R` / `0`–`9`, sends a state-and-speed message to `commQueue` (16) |
| MotorTask (10 ms) | Reads `btnQueue` and `commQueue` and drives the motors through a STOP / RUN / LEFT / RIGHT state machine |
| ButtonTask | Sends button releases to `btnQueue` (16) |
| `lcdMutex` | The LCD is shared by four tasks, so only one writes at a time |

![SW structure](img/sw_structure.png)

**Commands:** `F` run, `S` stop, `L` / `R` turn (one side stops, the other runs forward),
`0`–`9` speed (digit × 111 → PWM 0–999). The starting speed is PWM 900 (90 % duty).
Button 1 toggles RUN / STOP.

![command flow](img/command_flow.png)

## Verification

All four commands were checked with the wheels lifted and while driving on the floor.
To check the Bluetooth link, the board sent `'A'` to the app every 500 ms
(`StartDefaultTask`), which separated the send and receive sides when debugging.

## Files

```
Core/Src/ap/task/comm_task/           Bluetooth command decoding
Core/Src/ap/task/motor_control_task/  motor state machine
Core/Src/ap/task/button_task/
Core/Src/ap/message.*                 queue message format (state + speed in one value)
Core/Src/driver/{dc_motor,button,lcd}/
Core/Src/freertos.c                   tasks, queues, mutex
Core/Src/*.c                          STM32CubeMX-generated init code
```

Only `Core/Src` is included, so the project does not build on its own; the headers in
`Core/Inc`, the `.ioc` file and the HAL drivers come from STM32CubeIDE.

## Limitations

- The car keeps moving if the Bluetooth connection drops. A receive timeout that stops
  the motors is the next step.
