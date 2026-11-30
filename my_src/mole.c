// 打地鼠，3x3 九个洞，30 秒一局
// 定时器常驻，running 控制

#include "lvgl/lvgl.h"    // LVGL 核心头文件
#include <stdio.h>        // 标准输入输出
#include <stdint.h>       // intptr_t 等整数类型
#include "mole.h"         // 本模块头文件
#include "0ui.h"          // UI 通用组件

// 游戏界面屏幕对象
lv_obj_t* src_mole = NULL;

// 3 种地鼠的常态图与被敲图（108x108 BMP，一一对应）
static const char* MOLE_IDLE[3] = {
    "A:tu/mole/mole_idle_1.bmp",
    "A:tu/mole/mole_idle_2.bmp",
    "A:tu/mole/mole_idle_3.bmp",
};
static const char* MOLE_HIT[3] = {
    "A:tu/mole/mole_hit_1.bmp",
    "A:tu/mole/mole_hit_2.bmp",
    "A:tu/mole/mole_hit_3.bmp",
};

#define MOLE_KINDS  3
#define HIT_SHOW_MS 350

// 9 个地洞按钮、文字标签与地鼠图片
static lv_obj_t* holes[9];
static lv_obj_t* hole_labs[9];
static lv_obj_t* hole_imgs[9];

// 回合状态：是否进行中
static int running = 0;

// 得分 / 失误 / 剩余秒数
static int score = 0;
static int miss = 0;
static int time_left = 30;

// 当地鼠所在的地洞编号（-1 表示没有地鼠在场）
static int active = -1;

// 当前地鼠种类（0~2，决定用哪一组常态/被敲图）
static int active_kind = 0;

// 命中反馈时长 350ms
static int hit_idx = -1;
static int hit_lock = 0;
static lv_timer_t* hit_timer = NULL;

// 地鼠定时器与回合时钟
static lv_timer_t* mole_timer = NULL;
static lv_timer_t* clock_timer = NULL;

// 状态标签
static lv_obj_t* status_lab = NULL;

// 网格布局参数：3x3，洞 120x120，间距 20（步长 140）
#define MOLE_X0     312
#define MOLE_Y0     130
#define MOLE_STEP   140

// 回合时长（秒）
#define MOLE_ROUND  30

// 地洞常态 / 地鼠在场的颜色
#define HOLE_COLOR      0xD2B48C
#define MOLE_COLOR      0x8B5A2B

// 返回游戏选择页，gamebox 见 layout.c
extern lv_obj_t* gamebox;

// 刷新状态栏
static void update_status(void) {
    char buf[64];
    snprintf(buf, sizeof(buf), "得分 %d    失误 %d    剩余 %d 秒", score, miss, time_left);
    lv_label_set_text(status_lab, buf);
}

// 设置地洞图片
static void hole_show_img(int i, const char* src) {
    lv_label_set_text(hole_labs[i], "");
    lv_image_set_src(hole_imgs[i], src);
    lv_obj_remove_flag(hole_imgs[i], LV_OBJ_FLAG_HIDDEN);
}

// 地鼠出现
static void hole_on(int i, int kind) {
    hole_show_img(i, MOLE_IDLE[kind]);
    lv_obj_set_style_bg_color(holes[i], lv_color_hex(MOLE_COLOR), LV_STATE_DEFAULT);
}

// 恢复空洞
static void hole_off(int i) {
    lv_obj_add_flag(hole_imgs[i], LV_OBJ_FLAG_HIDDEN);
    lv_label_set_text(hole_labs[i], "");
    lv_obj_set_style_bg_color(holes[i], lv_color_hex(HOLE_COLOR), LV_STATE_DEFAULT);
}

// 命中图展示结束
static void hit_back_cb(lv_timer_t* t) {
    if (hit_timer == t) hit_timer = NULL;
    lv_timer_delete(t);
    if (hit_idx >= 0) hole_off(hit_idx);
    hit_idx = -1;
    hit_lock = 0;
}

// 清除命中状态
static void hit_clear(void) {
    if (hit_timer) {
        lv_timer_delete(hit_timer);
        hit_timer = NULL;
    }
    if (hit_idx >= 0) hole_off(hit_idx);
    hit_idx = -1;
    hit_lock = 0;
}

// 750ms 换洞，非对局/展示中跳过
static void mole_timer_cb(lv_timer_t* t) {
    if (!running || hit_lock) return;
    if (active >= 0) hole_off(active);
    active = lv_rand(0, 8);
    active_kind = lv_rand(0, MOLE_KINDS - 1);
    hole_on(active, active_kind);
}

// 每秒减 1，归零结束
static void clock_timer_cb(lv_timer_t* t) {
    if (!running) return;
    time_left--;
    // 计时归零：停局、清命中、显示最终分数
    if (time_left <= 0) {
        running = 0;
        hit_clear();
        if (active >= 0) {
            hole_off(active);
            active = -1;
        }
        char buf[64];
        snprintf(buf, sizeof(buf), "时间到！最终得分 %d，失误 %d", score, miss);
        lv_label_set_text(status_lab, buf);
        return;
    }
    update_status();
}

// 点击地洞，命中加分，落空记失误
static void hole_cb(lv_event_t* e) {
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    // 被敲反馈展示期间不接受点击
    if (!running || hit_lock) return;

    int idx = (int)(intptr_t)lv_event_get_user_data(e);

    // 敲中当前地鼠：加分、切被敲图、锁 350ms
    if (idx == active) {
        score++;
        // 切换为当前地鼠对应的被敲图，展示 HIT_SHOW_MS 后恢复
        hole_show_img(idx, MOLE_HIT[active_kind]);
        hit_idx = idx;
        hit_lock = 1;
        active = -1;
        if (hit_timer) lv_timer_delete(hit_timer);
        hit_timer = lv_timer_create(hit_back_cb, HIT_SHOW_MS, NULL);
    }
    else {
        miss++;
    }
    update_status();
}

// 重开，分数/时间重置
static void mole_start(void) {
    hit_clear();
    if (active >= 0) {
        hole_off(active);
        active = -1;
    }
    score = 0;
    miss = 0;
    time_left = MOLE_ROUND;
    running = 1;
    update_status();
}

// 进入界面时开局
void mole_enter(void) {
    mole_start();
}

// 只认 CLICKED
static void mole_restart_cb(lv_event_t* e) {
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    mole_start();
}

// 返回前停止对局
static void mole_leave_cb(lv_event_t* e) {
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    running = 0;
    hit_clear();
    if (active >= 0) {
        hole_off(active);
        active = -1;
    }
    lv_screen_load(gamebox);
}

// 建界面
void creat_my_mole(void) {
    src_mole = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(src_mole, lv_color_hex(0x4A5240), LV_STATE_DEFAULT);

    // 标题
    create_label(src_mole, 0xF7F9FA, LV_ALIGN_TOP_MID, 0, 12, "打地鼠：点中地鼠得分，30 秒挑战", 28);

    // 地洞样式：浅棕底、深棕字
    int hole_style = style_btn_init(6, HOLE_COLOR, 0x3B2F2F, 32);

    // 3x3 地洞网格
    for (int i = 0; i < 9; i++) {
        holes[i] = create_button(hole_style, src_mole, LV_ALIGN_TOP_LEFT,
            MOLE_X0 + (i % 3) * MOLE_STEP, MOLE_Y0 + (i / 3) * MOLE_STEP,
            120, 120, "", hole_cb, (void*)(intptr_t)i);
        hole_labs[i] = lv_obj_get_child(holes[i], 0);

        // 地鼠图片：108x108 居中，洞 120x120 四周留 6px 露出按钮背景
        hole_imgs[i] = lv_image_create(holes[i]);
        lv_obj_set_align(hole_imgs[i], LV_ALIGN_CENTER);
        lv_obj_add_flag(hole_imgs[i], LV_OBJ_FLAG_HIDDEN);
    }

    // 状态栏（放底部，避开网格）
    status_lab = create_label(src_mole, 0xFFD97A, LV_ALIGN_BOTTOM_MID, 0, -15, "得分 0    失误 0    剩余 30 秒", 24);

    // 返回游戏盒子按钮，停局后切屏
    int fhj = style_btn_init(0, 0x2B2B2B, 0xF7F9FA, 28);
    lv_obj_t* btn_back = create_button(fhj, src_mole, LV_ALIGN_TOP_RIGHT, 0, 0, 100, 50,
        "返回", mole_leave_cb, NULL);
    lv_obj_set_style_bg_opa(btn_back, LV_OPA_70, LV_STATE_DEFAULT);

    // 重开按钮
    int chongkai = style_btn_init(1, 0x4A6FA5, 0xF7F9FA, 24);
    lv_obj_t* btn_restart = create_button(chongkai, src_mole, LV_ALIGN_TOP_LEFT, 0, 0, 120, 60,
        "重开", mole_restart_cb, NULL);
    lv_obj_set_style_bg_opa(btn_restart, LV_OPA_80, LV_STATE_DEFAULT);

    if (mole_timer == NULL) {
        mole_timer = lv_timer_create(mole_timer_cb, 750, NULL);
    }
    if (clock_timer == NULL) {
        clock_timer = lv_timer_create(clock_timer_cb, 1000, NULL);
    }

    update_status();
}
