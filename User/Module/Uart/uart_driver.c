#include "uart_driver.h"

// 内部使用的静态指针数组，用于注册UART实例
static UartInstance_t* g_registered_uarts[MAX_UARTS] = {NULL};
static uint8_t g_uart_count = 0;

/**
 * @brief 根据UART句柄查找已注册的UartInstance_t实例 (内部函数)
 */
static UartInstance_t* get_uart_instance(UART_HandleTypeDef *huart) {
    for (int i = 0; i < g_uart_count; i++) {
        if (g_registered_uarts[i] != NULL && g_registered_uarts[i]->huart->Instance == huart->Instance) {
            return g_registered_uarts[i];
        }
    }
    return NULL;
}
/**
 * @brief 初始化一个UART实例并注册到驱动中
 */
int uart_driver_init(UartInstance_t *inst, UART_HandleTypeDef *huart, DMA_HandleTypeDef *hdma_rx, uint8_t uart_id, void (*handler)(uint8_t *data, uint16_t len))
{
    if (g_uart_count >= MAX_UARTS) {
        return -1;
    }

    inst->huart = huart;
    inst->hdma_rx = hdma_rx;
    inst->uart_id = uart_id;
    inst->process_data_handler = handler;

    rt_ringbuffer_init(&inst->ring_buffer, inst->ring_buffer_data, BUFFER_SIZE);

    HAL_UARTEx_ReceiveToIdle_DMA(inst->huart, inst->rx_dma_buffer, BUFFER_SIZE);
    __HAL_DMA_DISABLE_IT(inst->hdma_rx, DMA_IT_HT);

    g_registered_uarts[g_uart_count++] = inst;
    
    return 0;
}
/**
 * @brief HAL库UART接收空闲事件回调函数 (不变)
 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    UartInstance_t *inst = get_uart_instance(huart);
    if (inst != NULL)
    {
        HAL_UART_DMAStop(inst->huart);
        rt_ringbuffer_put(&inst->ring_buffer, inst->rx_dma_buffer, Size);
        memset(inst->rx_dma_buffer, 0, BUFFER_SIZE);
        HAL_UARTEx_ReceiveToIdle_DMA(inst->huart, inst->rx_dma_buffer, BUFFER_SIZE);
        __HAL_DMA_DISABLE_IT(inst->hdma_rx, DMA_IT_HT);
    }
}
/**
 * @brief 处理所有已注册UART实例的待处理数据
 */
void uart_driver_process_all(void)
{
    for (int i = 0; i < g_uart_count; i++)
    {
        UartInstance_t *inst = g_registered_uarts[i];
        if (inst == NULL) continue;

        uint16_t data_len = rt_ringbuffer_data_len(&inst->ring_buffer);

        if (data_len > 0)
        {
            // 从ring buffer中取出数据到实例自带的处理缓冲区
            uint16_t bytes_to_process = (data_len < BUFFER_SIZE) ? data_len : BUFFER_SIZE;
            rt_ringbuffer_get(&inst->ring_buffer, inst->processing_buffer, bytes_to_process);

            // 如果注册了回调函数，则调用它
            if (inst->process_data_handler)
            {
                inst->process_data_handler(inst->processing_buffer, bytes_to_process);
            }

            // 清理处理缓冲区
            memset(inst->processing_buffer, 0, bytes_to_process);
        }
    }
}
// 核心函数：这个函数负责真正的格式化和发送，它接收一个 va_list
// 我们把它重命名为 Uart_Vprintf (v代表va_list)
int Uart_Vprintf(UART_HandleTypeDef *huart, const char *format, va_list args)
{
    char temp_buffer[256]; // 缓冲区可以适当调整大小
    int len = 0;

    // 使用 vsnprintf 安全地格式化字符串
    len = vsnprintf(temp_buffer, sizeof(temp_buffer), format, args);

    if (len > 0)
    {
        // 使用HAL库进行UART传输，超时100ms
        HAL_UART_Transmit(huart, (uint8_t *)temp_buffer, (uint16_t)len, 100);
    }
    return len;
}

// 用户接口函数：这个函数和标准printf一样接收 ... 参数
// 它的作用是处理 va_list 的开始和结束，并调用核心函数
int Uart_Printf(UART_HandleTypeDef *huart, const char *format, ...)
{
    va_list args;
    int len;

    va_start(args, format);
    len = Uart_Vprintf(huart, format, args); // 调用核心函数
    va_end(args);

    return len;
}

#define my_printf(...) Uart_Printf(&huart1, __VA_ARGS__)

