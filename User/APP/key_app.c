#include "key_app.h"
extern MultiTimer mt_key;
void Key_Init()
{
    // 延时初始化按键，避免启动时GPIO状态不稳定导致误触发
    HAL_Delay(100);  // 等待100ms，让GPIO状态稳定
    Ebtn_Init();
}
void Key_Task(MultiTimer *timer, void *userData)
{
    ebtn_process(HAL_GetTick());

	  multiTimerStart(&mt_key,KEY_TASK_TIME,Key_Task,NULL);
}
extern uint32_t TxID;
extern uint8_t TxLength;
extern uint8_t TxData[4];
void my_handle_key_event(struct ebtn_btn *btn, ebtn_evt_t evt) {
//    uint16_t key_id = btn->key_id;         // 获取按键事件的按键 ID
    uint16_t click_cnt = ebtn_click_get_count(btn);   // 获取点击计数 (在 ONCLICK 事件时有效)
  // 调试信息：打印按键事件
  //			   Uart_Printf(&huart1, "Key Event: ID=%d, EVT=%d\r\n", btn->key_id, evt);

    switch (evt) {
        case EBTN_EVT_ONPRESS:  // 按下事件 (按键成功后触发一次)
            break;
        case EBTN_EVT_ONRELEASE:  // 释放事件 (按键成功后触发一次)
            break;
        case EBTN_EVT_ONCLICK: // 单击/双击事件 (释放后，或达到多击限制时间后触发)
					if(btn->key_id == USER_BUTTON_0)
					{
						switch(click_cnt)
						{
							case 1:
								my_printf("OK\r\n");
							for(int i =0; i<4; i++)
							  TxData[i]++;
							MyCAN_Transmit(TxID,false,TxLength,TxData);
							break;
						}
						break;
					}
        case EBTN_EVT_KEEPALIVE:
            break;
        default:
            break;
    }
}
