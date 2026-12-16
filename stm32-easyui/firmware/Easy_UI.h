/* 仅用于计算坐标 */
#ifndef __EASY_UI_H
#define __EASY_UI_H

#include <stdint.h>
#include "OLED.h"
#include "ui_move.h"
#include "ProgressBar.h"
#include "Key.h"

#define SKIP        2
#define UI_KP       1000
#define UI_KI       0
#define UI_KD       60
#define WIDTH       128
#define HEIGHT      64

#define ICON_NUM    5       // 第一层个数
#define ICONWIDE    32
#define STRSIZE     8

#define STR_LINE_H  16      // 行高(像素，可改)
#define STRWIDE     8
#define STRHIGH     16

typedef enum {
    PAGE_FIRST_LAYER,
    PAGE_SECOND_LAYER
} PageState_t;

typedef struct MENU_PAGE {
    uint8_t menu_id;         // 菜单id
    uint8_t lastIndex;       // 上一次选中的菜单项索引
    uint8_t itemNum;         // 当前菜单中菜单项的总数
    struct MENU_PAGE *parent; // 指向父菜单页面（用于返回上一层）
} MENU_PAGE;

typedef struct {
    uint8_t id;
    const uint8_t *icon;
    char name[8];
    uint8_t name_len;
    Move8_t mv;
    struct MENU_PAGE *page; // 用于对应子类菜单
} EASYUI_ICON; // 第一层

typedef struct {
    uint8_t id;
    char name[20];
    uint8_t name_len;
    Move8_t mv;
    struct MENU_PAGE *page; // 用于对应子类菜单
} EASYUI_STRICON; // 第二层

typedef struct {
    int16_t now;   // 当前尺寸
    int16_t tar;   // 目标尺寸
} CenterAnim_t;

extern int8_t            Index[2];
extern EASYUI_ICON       MyIcon[ICON_NUM];
extern Move8_t           IconNamePos[ICON_NUM];
extern PROGRESS_BAR      Bar1;
extern CenterAnim_t      gCenter;

extern EASYUI_STRICON    *CurrentStrList;
extern Move8_t           StrPos;   // 第一个动，其余坐标与其绑定

extern uint8_t TotalStrNum;
extern uint8_t Flag_LAY1toLAY2;
extern uint8_t Flag_LAY2toLAY1;
extern uint8_t Flag_Dialog;

void EasyUI_DrawCenter(int16_t size);
void EasyUI_DrawDialog(int16_t Y);
void EasyUI_Dialog_Init (void);
void EasyUI_Dialog_Set (int16_t Y);
//void EasyUI_Dialog_Tick (void);

void EasyUI_CenterAnim_Update(void);
void EasyUI_DrawProgressBar(uint8_t current_icon, uint8_t total_icons);
void EasyUI_FirstLayer_Init(void);
void EasyUI_FirstLayer_Set(int8_t index);
void EasyUI_FirstLayer_Tick(void);

void EasyUI_SecondLayer_Init(EASYUI_STRICON *strList, uint8_t strNum);
void EasyUI_SecondLayer_Set(int8_t index);
void EasyUI_SecondLayer_Tick(void);

void EasyUI_LAY1toLAY2 (void);
//void EasyUI_LAY2toLAY1 (void);

#endif
