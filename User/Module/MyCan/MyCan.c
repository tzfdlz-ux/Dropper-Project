#include "MyCan.h"
extern MultiTimer mt_can;
/**
 * @brief  发送一帧CAN数据
 * @param  ID: CAN消息ID
 * @param  isExtID: 是否为扩展ID (true: 扩展帧, false: 标准帧)
 * @param  Length: 数据长度 (0-8)
 * @param  Data: 数据指针
 * @retval HAL_StatusTypeDef: 返回HAL库的发送状态
 */
HAL_StatusTypeDef MyCAN_Transmit(uint32_t ID, bool isExtID, uint8_t Length, uint8_t *Data)
{
    CAN_TxHeaderTypeDef TxHeader;
    uint32_t            TxMailbox;
    
    // 输入参数检查
    if (Length > 8) {
        return HAL_ERROR;
    }

    // 1. 设置发送消息头结构
    if (isExtID)
    {
        TxHeader.ExtId = ID;
        TxHeader.IDE = CAN_ID_EXT; // 扩展帧
    }
    else
    {
        TxHeader.StdId = ID;
        TxHeader.IDE = CAN_ID_STD; // 标准帧
    }
    
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = Length;
    TxHeader.TransmitGlobalTime = DISABLE;

    // 2. 等待有可用的发送邮箱 (增加超时以防死锁)
    uint32_t tickstart = HAL_GetTick();
    while (HAL_CAN_GetTxMailboxesFreeLevel(&hcan2) == 0)
    {
        // 设置50ms超时
        if ((HAL_GetTick() - tickstart) > 50) 
        {
            return HAL_TIMEOUT;
        }
    }

    // 3. 添加消息到发送邮箱
    return HAL_CAN_AddTxMessage(&hcan2, &TxHeader, Data, &TxMailbox);
}

/**
 * @brief  接收一帧CAN数据
 * @param  ID: 接收到的消息ID指针
 * @param  isExtID: 接收到的是否为扩展ID指针
 * @param  Length: 接收到的数据长度指针
 * @param  Data: 接收到的数据缓冲区指针 (需保证至少8字节)
 * @retval HAL_StatusTypeDef: 返回HAL库的接收状态, HAL_OK表示成功
 */
HAL_StatusTypeDef MyCAN_Receive(uint32_t *ID, bool *isExtID, uint8_t *Length, uint8_t *Data)
{
    CAN_RxHeaderTypeDef RxHeader;
    HAL_StatusTypeDef status;

    // 1. 确保这里使用的是 CAN_RX_FIFO0
    status = HAL_CAN_GetRxMessage(&hcan2, CAN_RX_FIFO0, &RxHeader, Data);

    // 2. 检查函数是否成功执行
    if (status != HAL_OK)
    {
        // 如果失败了，打印错误信息然后直接返回
        my_printf("!!!--- HAL_CAN_GetRxMessage FAILED! Error Code: %d ---!!!\r\n", status);
        return HAL_ERROR; 
    }

    // --- 如果上面没有返回，说明执行成功了，才继续解析数据 ---

    // 3. 获取消息ID (这部分逻辑是正确的)
    if (RxHeader.IDE == CAN_ID_STD)
    {
        *ID = RxHeader.StdId;
    }
    else
    {
        *ID = RxHeader.ExtId;
    }

    // 4. 获取数据 (这部分逻辑也是正确的)
    if (RxHeader.RTR == CAN_RTR_DATA)
    {
        *Length = RxHeader.DLC;
    }
    else
    {
        *Length = 0;
    }
		return HAL_OK;
}
// CAN测试变量
uint32_t TxID = 0x123;
uint8_t TxLength =4;
uint8_t TxData[4]={0x11,0x22,0x33,0x44};
/**
 * @brief  CAN接收示例函数 
 * @param  None
 * @retval None
 */
void Can_example1(MultiTimer *timer, void *userData)
{

    uint32_t RxID;
    bool     isExtID=false;
    uint8_t  RxLength;
    uint8_t  RxData[8];

    // 使用while循环，处理FIFO中所有的消息
    while (HAL_CAN_GetRxFifoFillLevel(&hcan2, CAN_RX_FIFO0) > 0)
    {
        if (MyCAN_Receive(&RxID, &isExtID, &RxLength, RxData) == HAL_OK)
        {
            my_printf("CAN Rx: ID=0x%X, Type=%s, DLC=%d, Data=[",
                      RxID, isExtID ? "EXT" : "STD", RxLength);
            for(uint8_t i = 0; i < RxLength-1; i++)
            {
               my_printf("%02X ", RxData[i]);
            }
						my_printf("%02X", RxData[RxLength-1]);
            my_printf("]\r\n");
				}
     }
		 multiTimerStart(&mt_can,50,Can_example1,NULL);
}



