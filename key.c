#include "key.h"

/*
  KEY1 ---> PA0
  按下前高电平，按下后低电平
*/

// 按键初始化
void KEY_Config(void)
{
    // 1. 开时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    
    // 2. 初始化GPIO
    GPIO_InitTypeDef key_gpio = {0};
    key_gpio.GPIO_Mode = GPIO_Mode_IN_FLOATING; // 浮空输入 (外部电路应该有上拉电阻)
    key_gpio.GPIO_Pin = GPIO_Pin_0;
    GPIO_Init(GPIOA, &key_gpio);
}

// 按键检测 (非阻塞延时，触发条件为：按键松开时)
// 按键检测 (支持长短按，按键松开时触发)
u8 KEY_GetValue(void)
{
    static u32 count = 0; // 记录按下的持续时间
    
    if (KEY1 == 0) // 如果按键一直处于按下状态
    {
        count++;   // 每隔 1ms，count 加 1
    }
    else // 按键松开了 (高电平)
    {
        if (count >= 1000) // 如果之前按下的时间超过 1000ms (1秒)
        {
            count = 0; 
            return 2; // 返回 2，代表长按
        }
        else if (count >= 10) // 如果之前按下的时间超过 10ms (消抖)
        {
            count = 0;
            return 1; // 返回 1，代表短按
        }
        else // 小于 10ms 的干扰
        {
            count = 0; 
        }
    }
    
    return 0; // 没有有效动作时返回 0
}
