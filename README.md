# 游戏盒子

基于 LVGL 9 的嵌入式游戏集合，运行于 aarch64 Linux 开发板，屏幕 1024x600。显示使用 /dev/fb0 帧缓冲，触摸输入使用 /dev/input/event6。包含 2048、数字华容道、记忆翻牌、打地鼠四个游戏，以及登录界面、水平滚动的游戏选择界面和通用 UI 组件。

## 功能

- 登录界面：虚拟键盘、账号与密码输入框，未做校验
- 游戏选择界面：水平滚动，触摸抬手切换游戏
- 2048：四方向移动合并，新数字 90% 为 2、10% 为 4
- 数字华容道：4x4 滑块，步数统计，复原判定；开局由复原态倒走 300 步生成
- 记忆翻牌：15 种水果中随机取 8 种配成 8 对，不匹配时 600ms 后翻回，等待期间锁定点击
- 打地鼠：3x3 地洞，30 秒一局，3 种地鼠各有常态与被敲图片，统计得分与失误

## 编译

工具链在 CMakeLists.txt 中配置。

    mkdir build && cd build
    cmake ..
    make

产物输出到 bin/：可执行文件 main、动态库 liblvgl.so。

## 运行

将 bin/main、bin/liblvgl.so 与 tu/ 放在同一目录，在该目录下执行 ./main。图片按相对路径 tu/ 加载，工作目录需为资源所在目录。可执行文件 rpath 设为 $ORIGIN，无需配置 LD_LIBRARY_PATH。运行需要帧缓冲与触摸设备权限。

## 实现说明

顶层 CMakeLists.txt 配置 aarch64 交叉工具链。LVGL 编译为动态库，禁用 examples/demos，thorvg 静态合并进 liblvgl.so；lv_conf.h 由 my_src 复制到 lvgl 目录后参与编译。my_src/CMakeLists.txt 使用显式源文件清单，新增 .c 文件时需补一行。

tu/ 下图片为 24 位无压缩 BMP，尺寸在生成阶段与控件对齐，文件名与路径均为 ASCII；压缩前的 PNG 原图存于 assets_source/。中文字体 tu/hei.TTF 在 0ui.c 中按字号缓存。打地鼠的两个定时器常驻，由 running 标志控制。

## AI 辅助说明

游戏逻辑与界面代码由本人编写，部分注释借助 AI 生成与整理。具体：

- 2048、数字华容道、记忆翻牌、打地鼠的算法与界面代码为手写，注释部分由 AI 辅助整理
- 0ui.c / 0ui.h 的控件函数前半部分手写，后续函数及 Doxygen 注释因重复量大，由 AI 补全
- mouse_cursor_icon.c 为转换工具生成
- lv_conf.h 为 LVGL 官方配置模板
- CMakeLists.txt 为按项目配置编写的构建脚本，注释由 AI 辅助整理

## 已知限制

- 触摸设备节点固定为 /dev/input/event6，更换板子需修改 main.c
- 布局坐标按 1024x600 编写，未做分辨率自适应
- 图片与字体依赖运行目录下的 tu/

## 目录

    my_src/          应用源码
    tu/              图片与字体资源
    assets_source/   压缩前的 PNG 原图
    lvgl/            LVGL 9 源码
