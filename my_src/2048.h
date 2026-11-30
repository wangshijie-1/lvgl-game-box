// 2048 的结构和几个全局量

#ifndef __2048_H__
#define __2048_H__

// 单个格子数据结构
typedef struct {
    int num;        // 当前格子显示的数字，0 表示空
    int jisuan;     // 本回合是否已合并
} GeZi;

// 棋盘边长，4x4
#define SIZE_2048 4

// 2048 游戏界面屏幕对象
extern lv_obj_t* src2048;

// 4x4 棋盘数据数组
extern GeZi gezi[SIZE_2048][SIZE_2048];

// 4x4 棋盘图像控件数组
extern lv_obj_t* img2048[SIZE_2048][SIZE_2048];

// 数字 0/2/4/8...2048 对应的 BMP 图片路径表，共 12 张
extern const char* bmp2048[12];

// 随机放个新数字
void suiji(GeZi gezi[SIZE_2048][SIZE_2048]);

// 清合并标记
void hebinghou(GeZi gezi[SIZE_2048][SIZE_2048]);

// 按方向合并
void hebing(GeZi gezi[SIZE_2048][SIZE_2048], int fangxiang);

// 刷新图片
void show_2048(GeZi gezi[SIZE_2048][SIZE_2048]);

// 建图片格子
void create_img(lv_obj_t* parent, int x0, int y0);

// 建界面
void creat_my_2048(void);

#endif