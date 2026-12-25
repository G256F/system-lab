cmake_minimum_required(VERSION 3.23)

project(system_lab LANGUAGES CXX)

# 各日期目录继承统一的标准 C++17 配置
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 可执行文件集中输出；多配置生成器会追加 Debug 或 Release 子目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

# 保证含中文的源码在微软编译器下按 UTF-8 读取和输出
if(MSVC)
    add_compile_options(/utf-8)
endif()

# 未标日期的入门示例保留原目标 MyApp
add_subdirectory(labs/undated_sum)

# 显式列出已存在的日期实验，新任务完成建目录后再加入
add_subdirectory(labs/2026/09/2026-09-23_statistics)
add_subdirectory(labs/2026/09/2026-09-24_raii_search)
add_subdirectory(labs/2026/09/2026-09-25_statistics)
add_subdirectory(labs/2026/09/2026-09-28_move_semantics)
add_subdirectory(labs/2026/09/2026-09-29_stl_algorithms)
add_subdirectory(labs/2026/09/2026-09-30_csv_stats)
