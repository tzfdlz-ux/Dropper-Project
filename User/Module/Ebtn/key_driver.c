#include "key_driver.h"

//#define Key_GPIO_Port GPIOC
//#define Key_Pin GPIO_PIN_12

/* 按键默认参数 */
static const ebtn_btn_param_t defaul_ebtn_param = EBTN_PARAMS_INIT(
    20,     // time_debounce: 按键稳定 20ms (增加消抖时间，避免误触发)
    20,     // time_debounce_release: 释放稳定 20ms (增加消抖时间，避免误触发)
    50,    // time_click_pressed_min: 最短点击时间 50ms (增加最短点击时间，避免误触发)
    500,    // time_click_pressed_max: 最长点击时间 500ms (超过这个时间不算单击)，设置为0xFFFF则不检测最大值，长按会触发保持事件
    200,    // time_click_multi_max: 多击间隔时间 300ms (在这个时间内的多次点击算作多击事件)
    1000,   // time_keepalive_period: 保持事件间隔 500ms (长按超过 500ms 后每 500ms 触发一次)
    5       // max_consecutive: 最多支持 5 连击
);

/* 2. 定义静态按键列表 */
// 格式: EBTN_BUTTON_INIT(按键ID, 参数指针)
static ebtn_btn_t static_buttons[] = {
  EBTN_BUTTON_INIT(USER_BUTTON_0, &defaul_ebtn_param),
};

// /* 3. 定义静态组合按键列表 (可选) */
// // 格式: EBTN_BUTTON_COMBO_INIT(按键ID, 参数指针)
// ebtn_btn_combo_t static_combos[] = {
//     // 例如 KEY1+KEY2 组合键
//     EBTN_BUTTON_COMBO_INIT(USER_BUTTON_COMBO_0, &defaul_ebtn_param), // 组合键, ID=USER_BUTTON_COMBO_0 (组合键通常用不同ID)

//     EBTN_BUTTON_COMBO_INIT(USER_BUTTON_COMBO_1, &defaul_ebtn_param),

//     EBTN_BUTTON_COMBO_INIT(USER_BUTTON_COMBO_2, &defaul_ebtn_param),
// };

/* 1. 实现获取按键状态的回调函数 */
// 函数原型: uint8_t (*ebtn_get_state_fn)(struct ebtn_btn *btn);
uint8_t my_get_key_state(struct ebtn_btn *btn) {
    // 根据传入的按钮实例中的 key_id 判断是哪个按键
    switch (btn->key_id) {
        case 0: // 这里读取 KEY1 的状态
						// 假设按下为低电平 (返回 0 代表按下)
            return (HAL_GPIO_ReadPin(KEY1_GPIO_Port,KEY1_Pin) == GPIO_PIN_RESET);
        // ... 可以添加其他按键的读取逻辑 ...
        default:
            // 对于不在处理范围内的按键，或者未知的 key_id，安全返回 0 (未按下)
            return 0;
    }
    // 注意：返回值 1 表示 "活动/按下"，0 表示 "非活动/释放"
}

int Ebtn_Init(void)
{
  // 初始化 ebtn 库
    int init_ok = ebtn_init(
        static_buttons,                 // 静态按键数组指针
        EBTN_ARRAY_SIZE(static_buttons), // 静态按键数量 (该宏自动计算)
        NULL,// static_combos,                  // 静态组合按键数组指针 (如果没有，传入 NULL, 0)
        0,// EBTN_ARRAY_SIZE(static_combos), // 静态组合按键数量 (如果没有，传入 0)
        my_get_key_state,               // 按键状态获取回调函数
        my_handle_key_event             // 按键事件处理回调函数
    );

    if (!init_ok) {
        // 初始化失败，请检查参数
        return -1; // 或者进行其他错误处理
    }

    // 启用组合键优先处理模式，防止组合键与单按键冲突
    ebtn_set_config(EBTN_CFG_COMBO_PRIORITY);

    // // --- 配置组合键 (如果使用组合键) ---
    // // 1. 找到要组合的单按键的内部索引 (Index)
    // //    注意：内部索引通常与按键定义的 key_id 不同
    // int key1_index = ebtn_get_btn_index_by_key_id(1); // 获取 KEY1 (ID=1) 的内部索引
    // int key2_index = ebtn_get_btn_index_by_key_id(2); // 获取 KEY2 (ID=2) 的内部索引

    // // 2. 将这些按键索引添加到对应的组合按键中
    // //    确保索引有效 (>= 0)
    // if (key1_index >= 0 && key2_index >= 0) {
    //     // 假设 static_combos[0] 是我们定义的 ID=101 的组合键
    //     ebtn_combo_btn_add_btn_by_idx(&static_combos[0], key1_index); // 将 KEY1 添加到组合键
    //     ebtn_combo_btn_add_btn_by_idx(&static_combos[0], key2_index); // 将 KEY2 添加到组合键
    // }
    // else {
    //     // 可能需要检查 key_id 是否正确，或者 ebtn_init 是否成功
    // }

    return 0;
}


