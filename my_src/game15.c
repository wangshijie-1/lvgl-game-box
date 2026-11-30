//// 数字华容道 4x4
//开局开局从排好的状态倒着随机走 300 步

#include "lvgl/lvgl.h"    // LVGL 核心头文件
#include <stdio.h>        // 标准输入输出
#include <stdint.h>       // intptr_t 等整数类型
#include "game15.h"       // 本模块头文件
#include "0ui.h"          // UI 通用组件

// 游戏界面屏幕对象
lv_obj_t* src_game15 = NULL;

// 4x4 数字块按钮与其文字标签（标签为按钮的第 0 个子对象）
static lv_obj_t* tiles[16];
static lv_obj_t* tile_labs[16];

// 棋盘数据：board[i] 表示 i 号位置上的数字，0 表示空格
static int board[16];

// 已走步数
static int moves = 0;

// 状态标签（显示步数 / 胜利提示）
static lv_obj_t* status_lab = NULL;

// 棋盘网格布局参数：左上角起点与格间距（格子 100x100，间距 10）
#define G15_X0     297
#define G15_Y0     140
#define G15_STEP   110

// 按钮样式槽索引（creat_my_game15 中初始化后记录）
static int tile_style = 0;

// 复原判定 1~15
static int is_win(void) {
    for (int i = 0; i < 15; i++) {
        if (board[i] != i + 1) return 0;
    }
    return board[15] == 0;
}

// 从复原态倒着走 walk 步，空格与随机相邻块交换，局面可解
static void shuffle_walk(int walk) {
    for (int i = 0; i < 16; i++) board[i] = (i == 15) ? 0 : i + 1;

    int z = 15;   // 空格位置
    while (walk-- > 0) {
        int col = z % 4, row = z / 4;
        int cand[4], n = 0;
        // 空格上下左右四个邻居作为候选，排除越界
        if (col > 0) cand[n++] = z - 1;
        if (col < 3) cand[n++] = z + 1;
        if (row > 0) cand[n++] = z - 4;
        if (row < 3) cand[n++] = z + 4;

        int pick = cand[lv_rand(0, n - 1)];
        board[z] = board[pick];
        board[pick] = 0;
        z = pick;
    }
}

// 排除回退方向
static void game15_new_board(void) {
    do {
        shuffle_walk(300);
    } while (is_win());
    moves = 0;
}

// 刷新数字
static void render_board(void) {
    char buf[8];
    for (int i = 0; i < 16; i++) {
        if (board[i] == 0) {
            lv_label_set_text(tile_labs[i], "");
        }
        else {
            snprintf(buf, sizeof(buf), "%d", board[i]);
            lv_label_set_text(tile_labs[i], buf);
        }
    }
}

// 刷新步数
static void update_status(void) {
    char buf[64];
    snprintf(buf, sizeof(buf), "步数：%d", moves);
    lv_label_set_text(status_lab, buf);
}

// 重开
static void game15_restart(void) {
    game15_new_board();
    render_board();
    update_status();
}

// 只处理 CLICKED
static void game15_restart_cb(lv_event_t* e) {
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    game15_restart();
}

// 确认后重开
static void game15_dialog_ok(lv_event_t* e) {
    game15_restart();
}

// 数字块点击，相邻空格可移动
static void tile_cb(lv_event_t* e) {
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;

    int idx = (int)(intptr_t)lv_event_get_user_data(e);

    // 找到空格位置
    int z = -1;
    for (int i = 0; i < 16; i++) {
        if (board[i] == 0) { z = i; break; }
    }
    if (z < 0) return;

    // 点击块与空格行差列差，只放行差或列差为 1 的相邻块
    int dr = idx / 4 - z / 4;
    int dc = idx % 4 - z % 4;
    if ((dr == 0 && (dc == 1 || dc == -1)) || (dc == 0 && (dr == 1 || dr == -1))) {
        board[z] = board[idx];
        board[idx] = 0;
        moves++;
        render_board();
        update_status();

        if (is_win()) {
            char msg[96];
            snprintf(msg, sizeof(msg), "复原成功，共 %d 步！再来一局？", moves);
            lv_label_set_text(status_lab, "复原成功！");
            create_confirm_dialog(msg, 24, game15_dialog_ok, NULL);
        }
    }
}

// 建界面
void creat_my_game15(void) {
    src_game15 = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(src_game15, lv_color_hex(0x2B3856), LV_STATE_DEFAULT);

    // 标题与状态栏
    create_label(src_game15, 0xF7F9FA, LV_ALIGN_TOP_MID, 0, 12, "数字华容道：点击滑块复原 1~15", 28);
    status_lab = create_label(src_game15, 0x88E0A0, LV_ALIGN_TOP_MID, 0, 62, "步数：0", 24);

    // 数字块样式：燕麦色底、深灰数字
    tile_style = style_btn_init(4, 0xE8DCC0, 0x3B3B3B, 28);

    // 4x4 数字块网格
    for (int i = 0; i < 16; i++) {
        tiles[i] = create_button(tile_style, src_game15, LV_ALIGN_TOP_LEFT,
            G15_X0 + (i % 4) * G15_STEP, G15_Y0 + (i / 4) * G15_STEP,
            100, 100, "", tile_cb, (void*)(intptr_t)i);
        // 第 0 个子对象为标签
        tile_labs[i] = lv_obj_get_child(tiles[i], 0);
    }

    // 返回游戏盒子按钮（深色底白字，与 2048 界面一致）
    int fhj = style_btn_init(0, 0x2B2B2B, 0xF7F9FA, 28);
    lv_obj_t* btn_back = create_button(fhj, src_game15, LV_ALIGN_TOP_RIGHT, 0, 0, 100, 50,
        "返回", go_to_sreen_cb, (void*)1);
    lv_obj_set_style_bg_opa(btn_back, LV_OPA_70, LV_STATE_DEFAULT);

    // 重开按钮（左上角，避开底部棋盘区）
    int chongkai = style_btn_init(1, 0x4A6FA5, 0xF7F9FA, 24);
    lv_obj_t* btn_restart = create_button(chongkai, src_game15, LV_ALIGN_TOP_LEFT, 0, 0, 120, 60,
        "重开", game15_restart_cb, NULL);
    lv_obj_set_style_bg_opa(btn_restart, LV_OPA_80, LV_STATE_DEFAULT);

    // 建界面时生成开局
    game15_new_board();
    render_board();
    update_status();
}
