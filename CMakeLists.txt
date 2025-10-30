cmake_minimum_required(VERSION 3.10)
project(cache_seminar)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Папки с исходниками
include_directories(include)
include_directories(src)

# Основные исполняемые файлы
add_executable(generate_test_data src/generate_test_data.cpp)
# Performance tests executable
add_executable(performance_tests tests/performance_tests.cpp src/lru.cpp src/lfu.cpp)