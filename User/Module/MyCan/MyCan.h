#ifndef __MYCAN_H
#define __MYCAN_H

#include "Mydefine.h"

// 声明全局CAN句柄
extern CAN_HandleTypeDef hcan2;

// 函数声明
HAL_StatusTypeDef MyCAN_Transmit(uint32_t ID, bool isExtID, uint8_t Length, uint8_t *Data);
uint8_t MyCAN_ReceiveFlag(void);
HAL_StatusTypeDef MyCAN_Receive(uint32_t *ID, bool *isExtID, uint8_t *Length, uint8_t *Data);

void Can_example1(MultiTimer *timer, void *userData);


#endif


