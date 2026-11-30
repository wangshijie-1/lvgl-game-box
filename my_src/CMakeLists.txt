# 源文件显式清单


set(MAIN_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/0ui.c
    ${CMAKE_CURRENT_SOURCE_DIR}/2048.c
    ${CMAKE_CURRENT_SOURCE_DIR}/flipcard.c
    ${CMAKE_CURRENT_SOURCE_DIR}/game15.c
    ${CMAKE_CURRENT_SOURCE_DIR}/layout.c
    ${CMAKE_CURRENT_SOURCE_DIR}/main.c
    ${CMAKE_CURRENT_SOURCE_DIR}/mole.c
    ${CMAKE_CURRENT_SOURCE_DIR}/mouse_cursor_icon.c
)

# 2. 将上述源文件添加到可执行文件中
add_executable(main ${MAIN_SRCS})


# 确保在链接前 lv_conf.h 已被复制到正确位置
add_dependencies(main lvgl)

# 链接库
# lvgl 主库
# m: 数学库
# pthread: POSIX 线程库
target_link_libraries(main
    lvgl
    m
    pthread
)

# 添加自定义目标以便一键运行：编译完成后执行 main
add_custom_target(run 
    COMMAND ${EXECUTABLE_OUTPUT_PATH}/main 
    DEPENDS main
)