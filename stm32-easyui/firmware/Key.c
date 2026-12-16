#include "stm32f10x.h"
#include "Key.h"

#define KEY1_READ   GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_9)   // 1=松开 0=按下
#define KEY2_READ   GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_10)
#define KEY_NUM 2

uint8_t KeyState[KEY_NUM] = {0};     // 0=空闲 1=单击 2=长按

/* ---------- 私有变量 ---------- */
static struct {
    uint8_t cnt;     // 计时器（20ms 单位）
    uint8_t last;    // 上一次电平（1=松开 0=按下）
} key[KEY_NUM];

/* ---------- 初始化 ---------- */
void Key_Init(void)
{
	for (uint8_t i = 0; i < KEY_NUM; i++) KeyState[i] = 0;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitTypeDef  gpio = {
        .GPIO_Pin  = GPIO_Pin_9 | GPIO_Pin_10,
        .GPIO_Mode = GPIO_Mode_IPU
    };
    GPIO_Init(GPIOA, &gpio);
}

/* ---------- 20ms 周期调用 ---------- */
void Key_Tick(void)
{
    static uint8_t longPressed[2] = {0}; // 用于记录是否已触发长按

    for (uint8_t i = 0; i < 2; i++)
    {
        uint8_t pin = (i == 0) ? KEY1_READ : KEY2_READ;

        /* 1. 计数器累加：按下时 +1，松开时清 0 */
        if (!pin) // 按下
        {
            key[i].cnt++;
        }
        else // 松开
        {
            if (key[i].cnt)
            {
                key[i].cnt = 0;
                if (!longPressed[i]) // 如果未触发长按，则触发短按事件
                {
                    KeyState[i] = 1;
                }
            }
        }

        /* 2. 状态机：只在“边沿”或“超时”时更新 KeyState */
        if (key[i].last && !pin) // 刚按下
        {
            longPressed[i] = 0; // 重置长按标志
        }
        else if (!key[i].last && pin) // 刚松开
        {
            // 保持 KeyState[i] 不变
        }
        else if (key[i].cnt == 10) // 200ms 超时：长按触发
        {
            KeyState[i] = 2;
            longPressed[i] = 1; // 标记已触发长按
        }

        key[i].last = pin;
    }
}
