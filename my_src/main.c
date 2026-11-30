// 入口

#include "lvgl/lvgl.h"
// #include "demos/lv_demos.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include "layout.h"

// 初始化 LVGL、显示、触摸，启动 timer 循环
int main(void)
{
    // 随机数种子用系统时间
    lv_rand_set_seed((uint32_t)time(NULL));
    lv_init();

    // 创建 Linux 帧缓冲显示设备并指定 framebuffer 节点
    lv_display_t *disp = lv_linux_fbdev_create();
    lv_linux_fbdev_set_file(disp,"/dev/fb0");

    // 创建指针类输入设备（触摸屏），绑定 event 节点
    lv_indev_t* indev = lv_evdev_create(LV_INDEV_TYPE_POINTER,"/dev/input/event6");

    // 创建所有界面
    creat_my_ui();

    // 5ms 一次
    while (1)
    {
        lv_timer_handler();
        usleep(5000);
    }

    return 0;
}
