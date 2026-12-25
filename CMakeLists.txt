cmake_minimum_required(VERSION 3.23)

project(system_lab LANGUAGES CXX)

# 历史练习和当前项目共用 C++17 配置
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

# 保留历史练习原来的构建目标
add_subdirectory(labs/2026/09/2026-09-23_statistics)
add_subdirectory(labs/2026/09/2026-09-24_raii_search)
add_subdirectory(labs/2026/09/2026-09-25_statistics)
add_subdirectory(labs/2026/09/2026-09-28_move_semantics)
add_subdirectory(labs/2026/09/2026-09-29_stl_algorithms)
add_subdirectory(labs/2026/09/2026-09-30_csv_stats)

# 当前项目也支持从自己的目录单独构建
add_subdirectory(projects/stream_stats)
