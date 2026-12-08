#include "motor_control_task.h"
#include "../../../driver/dc_motor/dc_motor.h"
#include "../../message.h"
#include "cmsis_os.h"
#include "../../../driver/lcd/lcd.h"

typedef enum{STOP, RUN, LEFT, RIGHT} motor_state_t;

extern TIM_HandleTypeDef htim3;

static motor_t motor_l , motor_r;
static motor_state_t motor_state = STOP;
static btn_status_t btn_status = BTN_NO;
static comm_status_t comm_status = COMM_NO;   // [수정] pcomm_data, comm_data_dummy 대신 값으로 보관

void motor_control_task_init(void)
{
	motor_init(&motor_r, &htim3, TIM_CHANNEL_3, GPIOA, GPIO_PIN_5 ,GPIOA, GPIO_PIN_6);
	motor_init(&motor_l, &htim3, TIM_CHANNEL_1, GPIOB, GPIO_PIN_6 ,GPIOA, GPIO_PIN_7);
	motor_set_speed(900);
}

void motor_control_task(void)
{
	osEvent btn_evt;
	btn_evt =  osMessageGet(btnQueueHandle, 0);
	if(btn_evt.status == osEventMessage){
		btn_status = btn_evt.value.v;
	}
	else {
		btn_status = BTN_NO;
	}

	// [수정] 포인터 대신 값으로 받아서 status/speed 분리
	osEvent comm_evt;
	comm_evt =  osMessageGet(commQueueHandle, 0);
	if(comm_evt.status == osEventMessage){
		comm_status = COMM_MSG_STATUS(comm_evt.value.v);
		if(comm_status == COMM_SPEED){
			motor_set_speed(COMM_MSG_SPEED(comm_evt.value.v));
		}
	}
	else {
		comm_status = COMM_NO;
	}

	// [수정] 아래 상태머신은 pcomm_data->status -> comm_status로 이름만 바꿈 (로직 동일)
	switch(motor_state)
	{
	case STOP:
		if((btn_status == BTN_RUN_STOP) || (comm_status == COMM_RUN)){
			motor_state = RUN;
		}
		else if ((btn_status == BTN_LEFT) || (comm_status == COMM_LEFT)){
			motor_state = LEFT;
		}
		else if ((btn_status == BTN_RIGHT) || (comm_status == COMM_RIGHT)){
			motor_state = RIGHT;
		}
		if (osMutexWait(lcdMutexHandle, osWaitForever) == osOK){
			Lcd_writeStringXY(0, 0, "Motor State STOP");
			osMutexRelease(lcdMutexHandle);
		}
		motor_stop(&motor_l, &motor_r);
		break;

	case RUN:
		if((btn_status == BTN_RUN_STOP)  || (comm_status == COMM_STOP)){
			motor_state = STOP;
		}
		else if ((btn_status == BTN_LEFT) || (comm_status == COMM_LEFT)){
			motor_state = LEFT;
		}
		else if ((btn_status == BTN_RIGHT) || (comm_status == COMM_RIGHT)){
			motor_state = RIGHT;
		}
		if (osMutexWait(lcdMutexHandle, osWaitForever) == osOK){
			Lcd_writeStringXY(0, 0, "Motor State RUN");
			osMutexRelease(lcdMutexHandle);
		}
		motor_forward(&motor_l, &motor_r);
		break;

	case LEFT:
		if((btn_status == BTN_RUN_STOP) || (comm_status == COMM_STOP)){
			motor_state = STOP;
		}
		else if (comm_status == COMM_RUN){
			motor_state = RUN;
		}
		else if ((btn_status == BTN_LEFT) || (comm_status == COMM_LEFT)){
			motor_state = LEFT;
		}
		else if ((btn_status == BTN_RIGHT) || (comm_status == COMM_RIGHT)){
			motor_state = RIGHT;
		}
		if (osMutexWait(lcdMutexHandle, osWaitForever) == osOK){
			Lcd_writeStringXY(0, 0, "Motor State LEFT");
			osMutexRelease(lcdMutexHandle);
		}
		motor_left(&motor_l, &motor_r);
		break;

	case RIGHT:
		if((btn_status == BTN_RUN_STOP) || (comm_status == COMM_STOP)){
			motor_state = STOP;
		}
		else if (comm_status == COMM_RUN){
			motor_state = RUN;
		}
		else if ((btn_status == BTN_LEFT) || (comm_status == COMM_LEFT)){
			motor_state = LEFT;
		}
		else if ((btn_status == BTN_RIGHT) || (comm_status == COMM_RIGHT)){
			motor_state = RIGHT;
		}
		if (osMutexWait(lcdMutexHandle, osWaitForever) == osOK){
			Lcd_writeStringXY(0, 0, "Motor State RIGHT");
			osMutexRelease(lcdMutexHandle);
		}
		motor_right(&motor_l, &motor_r);
		break;

	default:
		motor_stop(&motor_l, &motor_r);
		break;
	}
}
