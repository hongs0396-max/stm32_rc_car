#include "comm_task.h"
#include "usart.h"
#include "../../message.h"
#include "../../../driver/lcd/lcd.h"
#include <stdio.h>

// [수정] comm_data 전역 구조체, rx_cmd, rx_cplt_flag 삭제
static uint8_t rx_data = 0;   // HAL 수신용 (1바이트)

static void comm_lcd(char *str)
{
	if (osMutexWait(lcdMutexHandle, osWaitForever) == osOK) {
		Lcd_writeStringXY(1, 8, str);
		osMutexRelease(lcdMutexHandle);
	}
}

void comm_task_init(void)
{
	HAL_UART_Receive_IT(&huart1, &rx_data, 1);
}

void comm_task(void)
{
	// [수정] 플래그 확인 대신 수신 큐에서 꺼냄 (데이터가 올 때까지 대기)
	osEvent evt = osMessageGet(rxQueueHandle, osWaitForever);
	if (evt.status != osEventMessage) return;

	char cmd = (char)evt.value.v;

	// [수정] 구조체 주소 대신 값(COMM_MSG)을 큐에 넣음
	if (cmd == 'F') {
		osMessagePut(commQueueHandle, COMM_MSG(COMM_RUN, 0), 10);
		comm_lcd("Comm Task RUN");
	}
	else if (cmd == 'S') {
		osMessagePut(commQueueHandle, COMM_MSG(COMM_STOP, 0), 10);
		comm_lcd("Comm Task STOP");
	}
	else if (cmd == 'L') {
		osMessagePut(commQueueHandle, COMM_MSG(COMM_LEFT, 0), 10);
		comm_lcd("Comm Task LEFT");
	}
	else if (cmd == 'R') {
		osMessagePut(commQueueHandle, COMM_MSG(COMM_RIGHT, 0), 10);
		comm_lcd("Comm Task RIGHT");
	}
	else if (cmd >= '0' && cmd <= '9') {
		int16_t speed = (cmd - '0') * 111;   // '0'~'9' -> 0~999
		osMessagePut(commQueueHandle, COMM_MSG(COMM_SPEED, speed), 10);
		char buf[30];
		sprintf(buf, "Comm Task SPEED %d", speed);
		comm_lcd(buf);
	}
	// 그 외 문자(\r, \n 등)는 무시
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == USART1) {
		// [수정] 변수에 덮어쓰지 않고 큐에 넣음 (ISR에서 호출 가능, 우선순위 5 조건 만족)
		osMessagePut(rxQueueHandle, rx_data, 0);
		HAL_UART_Receive_IT(&huart1, &rx_data, 1);
	}
}

volatile uint32_t uart_err_cnt = 0;   // [디버그] Live Expressions에서 확인

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == USART1) {
		uart_err_cnt++;   // [디버그] 에러 발생 횟수
		__HAL_UART_CLEAR_OREFLAG(huart);
		HAL_UART_Receive_IT(&huart1, &rx_data, 1);
	}
}
