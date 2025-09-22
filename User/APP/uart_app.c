#include "uart_app.h"

extern  MultiTimer mt_uart;

UartInstance_t g_uart1_inst;

void huart1_general_handler(uint8_t *data,uint16_t len)
{
	 if (len == 0)
        return;

	  data[len] = '\0';

    Uart_Printf(&huart1, "UART1 Received: %s\r\n", data);
}
void App_Uart_Init(void)
{
	uart_driver_init(&g_uart1_inst,&huart1,&hdma_usart1_rx,1,huart1_general_handler);
}
void App_Uart_Process(MultiTimer *timer, void *userData)
{
	uart_driver_process_all();
	
	multiTimerStart(&mt_uart,UART_TASK_TIME,App_Uart_Process,NULL);
}
