cmake_minimum_required(VERSION 4.4)
project(ClionProject)

set(CMAKE_CXX_STANDARD 20)

add_executable(ClionProject main.cpp)

# 刷题常用警告选项（帮助尽早发现未初始化、变量遮蔽等常见 Bug）
target_compile_options(ClionProject PRIVATE -Wall -Wextra -Wshadow)

# 本地调试宏与样例文件路径（提交 OJ 时不会触发 #ifdef LOCAL 代码）
target_compile_definitions(ClionProject PRIVATE
    LOCAL
    INPUT_FILE="${CMAKE_CURRENT_SOURCE_DIR}/input.txt"
)
