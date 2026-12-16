#include "Easy_UI.h"
#include <stddef.h>

/* CenterCub缩放范围 */
#define CENTER_INIT 36
#define CENTER_MAX  40

int8_t Index[2] = {0};
uint8_t Flag_LAY1toLAY2 = 0;
uint8_t Flag_LAY2toLAY1 = 0;
uint8_t Flag_Dialog = 0;

Move8_t DialogAnim; // 实例化对话框运动器

MENU_PAGE FirstLayerPage = {
    .menu_id = 0,
    .lastIndex = 0,
    .itemNum = 0,
    .parent = NULL
};

MENU_PAGE SecondLayerPage_0 = {
    .menu_id = 1,
    .lastIndex = 0,
    .itemNum = 0,
    .parent = &FirstLayerPage
};

void EasyUI_HandleInput(void)
{
    uint8_t key = 0;
    static uint8_t last_key = 0;
    Key_Tick();
    if (KeyState[0] == KEY_CLICK) key = KEY_UP;
    else if (KeyState[1] == KEY_CLICK) key = KEY_DOWN;
    else if (KeyState[0] == KEY_LONG) key = KEY_OK;
    else if (KeyState[1] == KEY_LONG) key = KEY_BACK;
    else if (KeyState[0] == KEY_RELEASE && KeyState[1] == KEY_RELEASE) key = KEY_NONE;
    if (key == 0 || key == last_key) return;
    last_key = key;
}

EASYUI_ICON MyIcon[ICON_NUM] = {
    {0, acc98liu,  "home",    4, {0}, NULL},
    {1, Icon_Test, "bongo",   5, {0}, NULL},
    {2, Icon_Test, "setting", 7, {0}, NULL},
    {3, Icon_Test, "test3",   5, {0}, NULL},
    {4, Icon_Test, "test4",   5, {0}, &SecondLayerPage_0}
};

Move8_t IconNamePos[ICON_NUM];
PROGRESS_BAR Bar1;

void EasyUI_Init(void)
{
    OLED_Init();
    for (uint8_t i = 0; i < ICON_NUM; i++) {
        move8_init(&MyIcon[i].mv, 128, 21, UI_KP, UI_KI, UI_KD);
        int16_t tx = (WIDTH - MyIcon[i].name_len * STRSIZE) / 2;
        move8_init(&IconNamePos[i], tx, -16, UI_KP, UI_KI, UI_KD);
    }
}

void EasyUI_DrawCenter(int16_t size)
{
    int16_t cx = WIDTH  / 2;
    int16_t cy = HEIGHT / 2 + 4;
    int16_t half = size / 2;
    int16_t x0 = cx - half - 1;
    int16_t y0 = cy - half;
    int16_t x1 = cx + half;
    int16_t y1 = cy + half + 1;
    uint8_t arm = 4;

    OLED_DrawLine(x0, y0, x0 + arm, y0);
    OLED_DrawLine(x0, y0, x0, y0 + arm);

    OLED_DrawLine(x1 - arm, y0, x1, y0);
    OLED_DrawLine(x1, y0, x1, y0 + arm);

    OLED_DrawLine(x0, y1 - arm, x0, y1);
    OLED_DrawLine(x0, y1, x0 + arm, y1);

    OLED_DrawLine(x1 - arm, y1, x1, y1);
    OLED_DrawLine(x1, y1 - arm, x1, y1);
}

CenterAnim_t gCenter = { .now = CENTER_INIT, .tar = CENTER_INIT };

void EasyUI_CenterAnim_Update(void)
{
    uint8_t still_moving = 0;
    for (uint8_t i = 0; i < ICON_NUM; i++) {
        if (!move8_arrived(&MyIcon[i].mv) || !move8_arrived(&IconNamePos[i])) {
            still_moving = 1;
            break;
        }
    }

    int16_t new_tar = still_moving ? CENTER_MAX : CENTER_INIT;
    if (new_tar == gCenter.now) return;

    gCenter.tar = new_tar;

    int16_t err = gCenter.tar - gCenter.now;
    if (((err > 0) ? err : -err) <= 1) {
        gCenter.now = gCenter.tar;
    } else {
        int16_t step = (err * 128) >> 12;
        if (step == 0) step = (err > 0) ? 1 : -1;
        gCenter.now += step;
    }
}

void EasyUI_FirstLayer_Init(void)
{
    EasyUI_Init();
    ProgressBar_Init(&Bar1, 1000, PROGMODE_HORI);
}

void EasyUI_FirstLayer_Set(int8_t index)
{
    for (uint8_t i = 0; i < ICON_NUM; i++) {
        int16_t x = (WIDTH - ICONWIDE) / 2 + (i - index) * (20 + ICONWIDE);
        move8_set(&MyIcon[i].mv, x, 21);
    }

    for (uint8_t i = 0; i < ICON_NUM; i++) {
        int16_t tx = (WIDTH - MyIcon[i].name_len * STRSIZE) / 2;
        int16_t ty = (i == index) ? 0 : -16;
        move8_set(&IconNamePos[i], tx, ty);
    }

    ProgressBar_SetTarget(&Bar1, index, ICON_NUM);
}

/* ---------- 第一层绘制 ---------- */
void EasyUI_FirstLayer_Tick(void)
{
    static uint8_t cnt = 0;

    EasyUI_FirstLayer_Set(Index[0]);

    for (uint8_t i = 0; i < ICON_NUM; i++)
    {
        move8_run(&MyIcon[i].mv);
        move8_run(&IconNamePos[i]);
    }
    EasyUI_CenterAnim_Update();

    if (Flag_LAY2toLAY1)
    {
        if (move8_arrived(&MyIcon[0].mv))
            Flag_LAY2toLAY1 = 0;
    }

    if (++cnt >= SKIP)
    {
        cnt = 0;
        OLED_Clear();

        for (uint8_t i = 0; i < ICON_NUM; i++)
        {
            int16_t ix, iy;
            move8_get(&MyIcon[i].mv, &ix, &iy);
            OLED_ShowImage(ix, iy, 32, 32, MyIcon[i].icon);

            int16_t tx, ty;
            move8_get(&IconNamePos[i], &tx, &ty);
            OLED_ShowString(tx, ty, MyIcon[i].name, 8);
            OLED_ShowString(tx - 22, ty, "*-", OLED_8X16);
            OLED_ShowString(tx + 4 + MyIcon[i].name_len * STRSIZE, ty, "-*", OLED_8X16);
            OLED_DrawRectangle(0, ty - 2, WIDTH, 2, OLED_FILLED);
        }

        EasyUI_DrawCenter(gCenter.now);

        ProgressBar_Run(&Bar1);
        OLED_DrawRectangle(0, HEIGHT - 3, Bar1.current_set, 3, OLED_FILLED);
		
		/* 弹窗绘制函数 */
		if (Flag_Dialog) // 若激活话框
		{
			static uint8_t DialogCnt = 0;
			DialogCnt++;
			move8_run(&DialogAnim);
			int16_t x, y;
			move8_get(&DialogAnim, &x, &y);
			EasyUI_DrawDialog(y);
			// 任意短按关闭
			if (DialogCnt >= 20) // 弹窗显示时间：0.4秒
			{
				EasyUI_Dialog_Set(-28);
			}
			if (y <= -20) {
				Flag_Dialog = 0; // 动画完全移出后自动结束弹窗
				DialogCnt = 0;
			}
		}

        OLED_Update();
    }
}

/* -------------- 第二层数据 -------------- */
EASYUI_STRICON MyStrLayer2[8] = {
    {0, "-test1", 6, NULL},
    {1, "-test22", 7, NULL},
    {2, "-test333", 8, NULL},
    {3, "-testtest", 9, NULL},
    {4, "-test5", 6, NULL},
    {5, "-test6", 6, NULL},
    {6, "-test7", 6, NULL},
    {7, "-test", 5, NULL},
};

static uint8_t all_unlocked = 0;

PROGRESS_BAR Bar2;
PROGRESS_BAR Bar2_;

Move8_t StrPos;
Move8_t CursorY;
Move8_t CursorW;

EASYUI_STRICON *CurrentStrList = NULL;
uint8_t TotalStrNum = 0;

void EasyUI_SecondLayer_Init(EASYUI_STRICON *strList, uint8_t strNum)
{
    CurrentStrList = strList;
    TotalStrNum = strNum;
    all_unlocked = 0;
    move8_init(&StrPos, 0, -(4 * STR_LINE_H + 10), UI_KP, UI_KI, UI_KD);
    move8_init(&CursorY, 0, 0, UI_KP, UI_KI, UI_KD);
    move8_init(&CursorW, 0, 0, UI_KP, UI_KI, UI_KD);
    ProgressBar_Init(&Bar2, 1000, PROGMODE_VERT);
    ProgressBar_Init(&Bar2_, 1000, PROGMODE_VERT);
}

void EasyUI_SecondLayer_Set(int8_t index)
{
    if (!all_unlocked && index != 0) all_unlocked = 1;

    const int8_t visible = 4;
    const int8_t scroll_start = TotalStrNum - visible;

    int16_t list_y;
    if (index < scroll_start) {
        list_y = 0;
    } else {
        list_y = -(STR_LINE_H * (index - (visible - 1)));
    }
    move8_set(&StrPos, 0, list_y);

    int16_t cursor_target_y = index * STR_LINE_H;
    move8_set(&CursorY, 0, cursor_target_y);

    int16_t cursor_target_w = CurrentStrList[index].name_len * STRWIDE + 4;
    move8_set(&CursorW, 0, cursor_target_w);

    ProgressBar_SetTarget(&Bar2, index, TotalStrNum);
    Bar2_.target_set = HEIGHT - 1;
}

/* ---------- 第二层绘制 ---------- */
void EasyUI_SecondLayer_Tick(void)
{
    static uint8_t cnt = 0;

    /* ---------- 长按 KEY1 检测（放在 SKIP 判断之外） ---------- */
    if (KeyState[1] == 2) {
        if (CurrentStrList[Index[1]].page == NULL) {
            Flag_Dialog = 1;
            EasyUI_Dialog_Set((HEIGHT - 28) / 2);
        }
        KeyState[1] = 0; // 清标志
    }

    /* ---------- 原有逻辑 ---------- */
    EasyUI_SecondLayer_Set(Index[1]);
    move8_run(&StrPos);
    move8_run(&CursorY);
    move8_run(&CursorW);
    ProgressBar_Run(&Bar2);
    ProgressBar_Run(&Bar2_);

    if (++cnt >= SKIP)
    {
        cnt = 0;
        OLED_Clear();

        int16_t base_x, base_y;
        move8_get(&StrPos, &base_x, &base_y);

        for (uint8_t i = 0; i < (all_unlocked ? TotalStrNum : 4); i++)
        {
            int16_t y = base_y + i * STR_LINE_H;
            OLED_ShowString(1, y, CurrentStrList[i].name, OLED_8X16);
        }

        int16_t cursor_anim_y, cursor_anim_w;
        move8_get(&CursorY, NULL, &cursor_anim_y);
        move8_get(&CursorW, NULL, &cursor_anim_w);
        int16_t cursor_real_y = base_y + cursor_anim_y;

        OLED_MyReverseArea(0, cursor_real_y, cursor_anim_w, STRHIGH, 2);

        OLED_DrawRectangle(WIDTH - 5, 0, 5, Bar2.current_set, OLED_FILLED);
        OLED_DrawLine(WIDTH - 3, 0, WIDTH - 3, Bar2_.current_set - 1);
        OLED_DrawLine(WIDTH - 5, Bar2_.current_set, WIDTH, Bar2_.current_set);

        /* ---------- 弹窗绘制 ---------- */
        if (Flag_Dialog)
        {
			static uint8_t DialogCnt = 0;
            DialogCnt++;
            move8_run(&DialogAnim);
            int16_t x, y;
            move8_get(&DialogAnim, &x, &y);
            EasyUI_DrawDialog(y);

            if (DialogCnt >= 20)
            {
                EasyUI_Dialog_Set(-28);
            }
            if (y <= -20)
            {
                Flag_Dialog = 0;
                DialogCnt = 0;
            }
        }

        /* ---------- 第一层→第二层过渡动画 ---------- */
        if (Flag_LAY1toLAY2)
        {
            for (uint8_t i = 0; i < ICON_NUM; i++)
                move8_run(&MyIcon[i].mv);
            move8_run(&IconNamePos[Index[0]]);
            for (uint8_t i = 0; i < ICON_NUM; i++)
            {
                int16_t ix, iy;
                move8_get(&MyIcon[i].mv, &ix, &iy);
                OLED_ShowImage(ix, iy, 32, 32, MyIcon[i].icon);
            }
            int16_t tx, ty;
            move8_get(&IconNamePos[Index[0]], &tx, &ty);
            OLED_ShowString(tx, ty, MyIcon[Index[0]].name, 8);
            OLED_ShowString(tx - 22, ty, "*-", OLED_8X16);
            OLED_ShowString(tx + 4 + MyIcon[Index[0]].name_len * STRSIZE, ty, "-*", OLED_8X16);
            OLED_DrawRectangle(0, ty - 2, WIDTH, 2, OLED_FILLED);
            if (move8_arrived(&IconNamePos[Index[0]])) Flag_LAY1toLAY2 = 0;
        }

        OLED_Update();
    }
}

void EasyUI_LAY1toLAY2 (void) // 主循环中检测到页面跳转时调用
{
	for (uint8_t i = 0; i < ICON_NUM; i++) {
		int16_t ix, iy;
		move8_get(&MyIcon[i].mv, &ix, &iy);
		move8_set(&MyIcon[i].mv, ix, iy + HEIGHT);
	}
	int16_t tx, ty;
	move8_get(&IconNamePos[Index[0]], &tx, &ty);
	move8_set(&IconNamePos[Index[0]], tx, ty + HEIGHT);
}

/* 弹窗绘制函数 */
void EasyUI_DrawDialog(int16_t Y) {
    const int16_t dialogW  = 12 * 8;   // 96 像素
    const int16_t dialogH  = 28;
    const int16_t radius   = 2;

    int16_t X = (WIDTH - dialogW) / 2; // 水平居中

    // 绘制圆角反色边框
    OLED_MyReverseArea(X, Y, dialogW, dialogH, radius);

    // 清除内部区域（反色恢复）
    OLED_MyClearArea(X + 1, Y + 1, dialogW - 2, dialogH - 2, radius);

    // 文字居中
    int16_t textX = X + (dialogW - 11 * 8) / 2; // 11 字符 × 8 像素
    int16_t textY = Y + (dialogH - 16) / 2;

    OLED_ShowString(textX, textY, "Empty Page!", OLED_8X16);
}

void EasyUI_Dialog_Init (void){
	// 初始化弹窗动画器
    move8_init(&DialogAnim, (WIDTH-17*8)/2, 0, UI_KP * 2, UI_KI, UI_KD);
	EasyUI_Dialog_Set ((HEIGHT - 28) / 2);
}

void EasyUI_Dialog_Set (int16_t Y) {
	// 设置弹窗目标位置为屏幕正中间
    move8_set(&DialogAnim, (WIDTH-17*8)/2, Y);
}

void EasyUI_Dialog_Tick (void) {
	move8_run(&DialogAnim);
	int16_t x, y;
	move8_get(&DialogAnim, &x, &y);
	EasyUI_DrawDialog(y);
	if (KeyState[0] == 1 || KeyState[1] == 1) {
		EasyUI_Dialog_Set (-28);
		Flag_Dialog = 0;
	}
}
