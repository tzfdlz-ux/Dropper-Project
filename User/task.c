#include "task.h"

uint64_t bsp_get_systick(void)
{
    return (uint64_t)uwTick;
}

MultiTimer mt_usart,mt_key,mt_can,mt_uart;
void task_init(void)
{
	multiTimerInstall(bsp_get_systick);

	Key_Init();
	App_Uart_Init();
	Init_Filter();
  HAL_CAN_Start(&hcan2);  // 注释掉重复的CAN启动，在CAN初始化时已经启动

	multiTimerStart(&mt_key,KEY_TASK_TIME,Key_Task,NULL);
	multiTimerStart(&mt_uart,UART_TASK_TIME,App_Uart_Process,NULL);
  multiTimerStart(&mt_can,50,Can_example1,NULL);
	
	Uart_Printf(&huart1,"=== System Init ===\r\n");
}
void task_run(void)
{
	multiTimerYield();
}


