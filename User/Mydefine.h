#ifndef __MYDEFINE_H
#define __MYDEFINE_H

#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "stdarg.h"
#include <stdint.h>
#include <stdbool.h>

#include "main.h"
#include "gpio.h"
#include "usart.h"
#include "can.h"

#include "MultiTimer.h"
#include "ringbuffer.h"
#include "DCM_driver.h"
#include "MyCan.h"
#include "Ebtn.h"
#include "key_driver.h"
#include "uart_driver.h"

#include "key_app.h"
#include "uart_app.h"

#include "task.h"

#define KEY_TASK_TIME 5    // 优化：提高按键检测频率从10ms到5ms
#define UART_TASK_TIME 200

#endif // __mydefine_h__


