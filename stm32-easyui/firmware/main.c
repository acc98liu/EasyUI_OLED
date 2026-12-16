#include "stm32f10x.h"
#include "Timer.h"
#include "Key.h"
#include "Easy_UI.h"
#include "OLED.h"
#include "ui_move.h"
#include <stddef.h>

EASYUI_STRICON MyStr[] = {
    {0, "-test1", 6, NULL},
    {1, "-test22", 7, NULL},
    {2, "-test333", 8, NULL},
    {3, "-acc98liu", 9, NULL},
    {4, "-test5", 6, NULL},
    {5, "-test6", 6, NULL},
    {6, "-test7", 6, NULL},
    {7, "-test", 5, NULL},
};

PageState_t current_page = PAGE_FIRST_LAYER;

int main(void)
{
    Timer_Init();            // 20 ms
    Key_Init();
    EasyUI_FirstLayer_Init();

    // 计算数组的元素个数
    uint8_t strNum = sizeof(MyStr) / sizeof(EASYUI_STRICON);

    // 调用 EasyUI_SecondLayer_Init 函数
    EasyUI_SecondLayer_Init(MyStr, strNum);

    while (1)
    {
        // 弹窗关闭逻辑优先
        if (Flag_Dialog) {
            if (KeyState[0] == 1 || KeyState[1] == 1) {
                EasyUI_Dialog_Set(-28); // 设置动画目标位置为屏幕外
                KeyState[0] = 0;        // 清除按键状态
                KeyState[1] = 0;        // 清除按键状态
            }
        }

        // 按键0长按，返回上一层
        if (KeyState[0] == 2) {
            if (current_page == PAGE_SECOND_LAYER) {
                current_page = PAGE_FIRST_LAYER;
            }
            KeyState[0] = 0;   // 立即清标志
        }

        // 按键1长按，确定进入下一层
        if (KeyState[1] == 2) {
            if (current_page == PAGE_FIRST_LAYER) {
                if (MyIcon[Index[0]].page != NULL) {
                    Flag_LAY1toLAY2 = 1; // 动画标志位
                    current_page = PAGE_SECOND_LAYER;
                    EasyUI_SecondLayer_Init(MyStr, strNum); // 再次初始化第二层的MyStr
                    EasyUI_LAY1toLAY2();
                    Index[1] = 0; // 第二层切换到第一层时，第二层索引重置为0
                }
                else {
                    // 如果没有子菜单，显示对话框
                    Flag_Dialog = 1; // 假设有一个标志位用于控制对话框显示
                    EasyUI_Dialog_Init();
                    EasyUI_Dialog_Set((HEIGHT - 28) / 2); // 设置弹窗目标位置为屏幕中间
                }
            }
            KeyState[1] = 0;   // 立即清标志
        }

        // 第二层弹窗触发
//        if (current_page == PAGE_SECOND_LAYER && KeyState[1] == 2) {
//            if (CurrentStrList[Index[1]].page == NULL) {
//                Flag_Dialog = 1;
//                EasyUI_Dialog_Set((HEIGHT - 28) / 2);
//            }
//            KeyState[1] = 0;
//        }

        // 下键（短按）
        if (KeyState[1] == 1) {
            if (current_page == PAGE_FIRST_LAYER) {
                Index[0]++;
                if (Index[0] >= ICON_NUM) Index[0] = 0;
            } else if (current_page == PAGE_SECOND_LAYER) {
                Index[1]++;
                if (Index[1] >= TotalStrNum) Index[1] = 0;
            }
            KeyState[1] = 0;   // 立即清标志
        }

        // 上键（短按）
        if (KeyState[0] == 1) {
            if (current_page == PAGE_FIRST_LAYER) {
                Index[0]--;
                if (Index[0] < 0) Index[0] = ICON_NUM - 1;
            } else if (current_page == PAGE_SECOND_LAYER) {
                Index[1]--;
                if (Index[1] < 0) Index[1] = TotalStrNum - 1;
            }
            KeyState[0] = 0;   // 立即清标志
        }
    }
}

void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
    {
        Key_Tick(); // 20 ms 扫描

        if (current_page == PAGE_FIRST_LAYER)
            EasyUI_FirstLayer_Tick();
        else if (current_page == PAGE_SECOND_LAYER)
            EasyUI_SecondLayer_Tick();
    }
    TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
}
