cmake_minimum_required(VERSION 3.10)

# 设置交叉编译
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_C_COMPILER   /usr/local/arm-linux/bin/aarch64-linux-gnu-gcc)
set(CMAKE_CXX_COMPILER  /usr/local/arm-linux/bin/aarch64-linux-gnu-g++)

project(lvgl_project)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 导出 compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)



# 设置可执行文件输出目录
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

# lvgl 编译为动态库，输出到 bin/
option(BUILD_SHARED_LIBS "Build shared libraries" ON)
set(LIBRARY_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

# 禁用 examples/demos
# thorvg 静态合并进 liblvgl.so
set(LV_CONF_BUILD_DISABLE_EXAMPLES ON)
set(LV_CONF_BUILD_DISABLE_DEMOS ON)

# rpath 设为 $ORIGIN
set(CMAKE_INSTALL_RPATH "$ORIGIN")
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)

# 复制 lv_conf.h 到 lvgl 目录
configure_file(
    ${PROJECT_SOURCE_DIR}/my_src/lv_conf.h
    ${PROJECT_SOURCE_DIR}/lvgl/lv_conf.h
    COPYONLY
)

# 添加头文件包含目录
include_directories(
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/lvgl
    ${PROJECT_SOURCE_DIR}/my_src
    
)

# 添加子目录
add_subdirectory(lvgl)
add_subdirectory(my_src)

# lvgl 动态库输出到 bin/
set(LVGL_SHARED_TARGETS lvgl)
if(TARGET lvgl_examples)
    list(APPEND LVGL_SHARED_TARGETS lvgl_examples)
endif()
if(TARGET lvgl_demos)
    list(APPEND LVGL_SHARED_TARGETS lvgl_demos)
endif()
if(TARGET lvgl_thorvg)
    list(APPEND LVGL_SHARED_TARGETS lvgl_thorvg)
endif()
set_target_properties(${LVGL_SHARED_TARGETS} PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin
)
