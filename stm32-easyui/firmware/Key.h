#ifndef __KEY_H
#define __KEY_H
#include <stdint.h>
#define KEY_NONE 0
#define KEY_UP 1
#define KEY_DOWN 2
#define KEY_OK 3
#define KEY_BACK 4

extern uint8_t KeyState[2];  // 声明为外部变量
typedef enum{
	KEY_RELEASE = 0,
	KEY_CLICK = 1,
	KEY_LONG = 2
	
}KeyEvent;
void Key_Init(void);
void Key_Tick(void);

#endif
