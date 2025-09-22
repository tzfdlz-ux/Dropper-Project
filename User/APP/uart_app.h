#ifndef __UART_APP_H__
#define __UART_APP_H__

#include "Mydefine.h"

/**
 * @brief 初始化所有应用层相关的UART服务
 * 内部会调用uart_driver_init来配置每个UART实例
 */
void App_Uart_Init(void);

/**
 * @brief 应用层的UART处理入口
 * 内部会调用uart_driver_process_all()
 */
void App_Uart_Process(MultiTimer *timer, void *userData);

#endif // __UART_APP_H__

