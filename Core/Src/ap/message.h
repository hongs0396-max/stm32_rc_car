#ifndef SRC_AP_MESSAGE_H_
#define SRC_AP_MESSAGE_H_

#include "cmsis_os.h"
#include <stdint.h>

typedef enum {BTN_NO, BTN_RUN_STOP, BTN_LEFT, BTN_RIGHT} btn_status_t;
extern osMessageQId btnQueueHandle;

typedef enum
{COMM_NO, COMM_RUN, COMM_STOP, COMM_SPEED, COMM_LEFT, COMM_RIGHT} comm_status_t;

// [수정] comm_data_t 구조체 삭제 -> status와 speed를 uint32_t 하나에 담아서 전달
// 하위 8bit: status, 상위 bit: speed
#define COMM_MSG(status, speed)  ((((uint32_t)(speed)) << 8) | ((uint32_t)(status) & 0xFF))
#define COMM_MSG_STATUS(v)       ((comm_status_t)((v) & 0xFF))
#define COMM_MSG_SPEED(v)        ((int16_t)((v) >> 8))

extern osMessageQId commQueueHandle;
extern osMessageQId rxQueueHandle;   // [수정] UART 수신 큐

extern osMutexId lcdMutexHandle;

#endif /* SRC_AP_MESSAGE_H_ */
