// 翻牌的屏幕对象和建界面函数

#ifndef __FLIPCARD_H__
#define __FLIPCARD_H__

#include "lvgl/lvgl.h"

// 翻牌的屏幕
extern lv_obj_t* src_flipcard;

// 建界面，开头调一次
void creat_my_flipcard(void);

#endif
