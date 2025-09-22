#ifndef __UART_DRIVER_H__
#define __UART_DRIVER_H__

#include "Mydefine.h"

#define BUFFER_SIZE 254
#define MAX_UARTS 4 // 可根据项目支持的最大UART数量进行配置

typedef struct
{
    UART_HandleTypeDef *huart;              // UART句柄
    DMA_HandleTypeDef *hdma_rx;             // DMA接收句柄
    uint8_t rx_dma_buffer[BUFFER_SIZE];     // DMA接收缓冲区
    uint8_t ring_buffer_data[BUFFER_SIZE];  // ring buffer实际存储数据用的缓冲区
    struct rt_ringbuffer ring_buffer;       // ring buffer句柄
    uint8_t processing_buffer[BUFFER_SIZE]; // 从ring buffer取出数据进行处理的临时缓冲区
    uint8_t uart_id;                        // UART的标识符 (可选，用于调试)

    void (*process_data_handler)(uint8_t *data, uint16_t len); // 数据处理回调函数
} UartInstance_t;

/**
 * @brief 初始化一个UART实例并启动DMA接收
 * @param inst 指向用户定义的 UartInstance_t 结构体变量的指针
 * @param huart 目标UART的HAL句柄
 * @param hdma_rx 对应的DMA接收句柄
 * @param uart_id UART的ID号 (可选，用于调试)
 * @param handler 用于处理接收数据的回调函数
 * @return 0: 成功, -1: 失败 (例如，超过最大实例数)
 */
int uart_driver_init(UartInstance_t *inst, UART_HandleTypeDef *huart, DMA_HandleTypeDef *hdma_rx, uint8_t uart_id, void (*handler)(uint8_t *data, uint16_t len));
/**
 * @brief 处理所有已注册UART实例的待处理数据
 * 此函数应在主循环或周期性任务中被调用
 */
void uart_driver_process_all(void);

// 打印函数声明 
int Uart_Printf(UART_HandleTypeDef *huart, const char *format, ...);
#define my_printf(...) Uart_Printf(&huart1, __VA_ARGS__)

#endif /* __UART_DRIVER_H__ */


