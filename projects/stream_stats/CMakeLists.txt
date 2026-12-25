cmake_minimum_required(VERSION 3.23)
project(stream_stats LANGUAGES CXX)

# 单独构建时沿用仓库的编译要求
if(PROJECT_IS_TOP_LEVEL)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
    if(MSVC)
        add_compile_options(/utf-8)
    endif()
endif()

# 第一课从可以运行的单文件程序开始
add_executable(csvstats src/main.cpp)
