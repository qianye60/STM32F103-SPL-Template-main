/**
 * STM32F103 LED闪烁测试程序
 * 芯片: STM32F103C8T6 (64KB Flash, 20KB RAM)
 * 功能: PC13引脚的LED每秒闪烁一次
 */

#include "stm32f10x.h"

// 延时函数 (大约1ms，假设系统时钟72MHz)
void Delay_ms(uint32_t ms)
{
    uint32_t i, j;
    for(i = 0; i < ms; i++)
    {
        for(j = 0; j < 7200; j++)
        {
            __NOP();  // 空操作
        }
    }
}

// LED初始化函数
void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能GPIOC时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    // 配置PC13为推挽输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    // 初始状态：LED熄灭（PC13输出高电平）
    GPIO_SetBits(GPIOC, GPIO_Pin_13);
}

int main(void)
{
    // 初始化LED
    LED_Init();

    while(1)
    {
        // // LED亮（PC13输出低电平）
        // GPIO_ResetBits(GPIOC, GPIO_Pin_13);
        // Delay_ms(500);  // 延时500ms

        // LED灭（PC13输出高电平）
        GPIO_SetBits(GPIOC, GPIO_Pin_13);
        Delay_ms(500);  // 延时500ms
    }
}
