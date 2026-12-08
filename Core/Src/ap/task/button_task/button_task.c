/*
 * button_task.c
 *
 *  Created on: 2026. 11. 12.
 *      Author: kccistc
 */

#include "button_task.h"
#include "cmsis_os.h"
#include "../../../driver/button/button.h"
#include "../../message.h"
#include "../../../driver/lcd/lcd.h"

button_t btn_run_stop , btn_right , btn_left;


void button_task_init(void)
{
	button_init(&btn_run_stop, GPIOC, GPIO_PIN_0);
	button_init(&btn_right, GPIOC, GPIO_PIN_1);
	button_init(&btn_left, GPIOC, GPIO_PIN_2);
}

void button_task(void)
{
	if(button_getState(&btn_run_stop) == ACT_RELEASE){
		osMessagePut(btnQueueHandle, BTN_RUN_STOP, 10);
		if (osMutexWait(lcdMutexHandle, osWaitForever) == osOK){
			Lcd_writeStringXY(1, 0, "Btn Task RUN_STOP");
			osMutexRelease(lcdMutexHandle);
		}
	}
	else if(button_getState(&btn_left) == ACT_RELEASE){
		osMessagePut(btnQueueHandle, BTN_LEFT, 10);
		if (osMutexWait(lcdMutexHandle, osWaitForever) == osOK){
			Lcd_writeStringXY(1, 0, "Btn Task LEFT");
			osMutexRelease(lcdMutexHandle);
		}
	}
	else if(button_getState(&btn_right) == ACT_RELEASE){
		osMessagePut(btnQueueHandle, BTN_RIGHT, 10);
		if (osMutexWait(lcdMutexHandle, osWaitForever) == osOK){
			Lcd_writeStringXY(1, 0, "Btn Task RIGHT");
			osMutexRelease(lcdMutexHandle);
		}
	}

}
































