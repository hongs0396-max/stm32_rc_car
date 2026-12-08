# STM32 블루투스 RC카 (FreeRTOS)

[English](README.md)

스마트폰 앱에서 블루투스로 조종하는 4WD RC카입니다. 앱이 보낸 문자 하나를 UART
인터럽트로 받아 FreeRTOS Queue로 넘기고, 모터 상태 머신이 적용합니다.

**KCC AI 반도체 과정 2인 팀 프로젝트 (2026.11).** 같은 키트로 차 두 대를 만들었습니다.
이 저장소는 본인 담당인 수동(블루투스) 주행 차만 담고 있고, 초음파 자율 주행 차는
팀원이 만들었습니다.

**본인 담당:** 모터 PWM·방향 제어, HC-06 블루투스 수신, 버튼·LCD 코드, 핀 배치와 배선

<img src="img/manual_car.jpg" width="360">

## 하드웨어

- NUCLEO-F411RE (STM32F411RE, 100 MHz)
- HC-06 블루투스: USART1 (PA15 TX, PB7 RX), 9600 bps, 1바이트마다 수신 인터럽트
- TIM3 PWM 1 kHz 2채널로 좌우 바퀴 속도 제어, 모터 드라이버로 DC 모터 4개 구동
- 버튼 3개 (PC0~PC2), I2C1 16×2 LCD
- 모터는 별도 배터리 전원, 보드와는 GND만 공통

![HW 구조](img/hw_structure.png)

## 소프트웨어

| 구성 | 역할 |
|---|---|
| USART1 ISR | 받은 문자를 `rxQueue`(32)에 넣고 다시 수신 대기 |
| CommTask | `rxQueue`에서 문자를 꺼내 `F` / `S` / `L` / `R` / `0`~`9`를 해석, 상태와 속도를 묶은 값을 `commQueue`(16)로 전달 |
| MotorTask (10 ms) | `btnQueue`와 `commQueue`를 확인하고 STOP / RUN / LEFT / RIGHT 상태 머신으로 모터 출력 |
| ButtonTask | 버튼을 뗄 때 `btnQueue`(16)로 전달 |
| `lcdMutex` | 태스크 4개가 LCD를 같이 쓰므로 한 번에 하나만 쓰도록 보호 |

![SW 구조](img/sw_structure.png)

**명령:** `F` 출발, `S` 정지, `L` / `R` 회전(한쪽 정지·반대쪽 정회전), `0`~`9` 속도
(숫자 × 111 → PWM 0~999). 시작 속도는 PWM 900(듀티 90 %). 1번 버튼은 RUN / STOP 전환

![명령 처리 흐름](img/command_flow.png)

## 검증

4개 명령 모두 바퀴를 띄운 상태와 바닥 주행에서 정상 동작을 확인했습니다. 블루투스
연결은 보드가 500 ms마다 앱으로 `'A'`를 보내게 해서(`StartDefaultTask`) 확인했고,
송신 쪽과 수신 쪽을 나눠 확인하는 데 썼습니다.

## 파일

```
Core/Src/ap/task/comm_task/           블루투스 명령 해석
Core/Src/ap/task/motor_control_task/  모터 상태 머신
Core/Src/ap/task/button_task/
Core/Src/ap/message.*                 Queue 메시지 형식 (상태 + 속도를 값 하나로)
Core/Src/driver/{dc_motor,button,lcd}/
Core/Src/freertos.c                   태스크, Queue, Mutex
Core/Src/*.c                          STM32CubeMX 생성 초기화 코드
```

`Core/Src`만 포함해서 이 저장소만으로는 빌드되지 않습니다. `Core/Inc` 헤더, `.ioc` 파일,
HAL 드라이버는 STM32CubeIDE 프로젝트에 있습니다.

## 한계

- 블루투스 연결이 끊겨도 차가 멈추지 않습니다. 일정 시간 수신이 없으면 모터를 멈추는
  타임아웃이 다음 단계입니다.
