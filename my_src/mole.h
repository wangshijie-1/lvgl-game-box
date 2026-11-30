// 打地鼠的接口

#ifndef __MOLE_H__
#define __MOLE_H__

#include "lvgl/lvgl.h"

// 打地鼠的屏幕
extern lv_obj_t* src_mole;

// 建界面，开头调一次
void creat_my_mole(void);

// 进入界面时开局
void mole_enter(void);

#endif
