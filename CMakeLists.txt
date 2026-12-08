cmake_minimum_required(VERSION 4.4)
project(task_runner C)

set(CMAKE_C_STANDARD 99)

add_compile_options(-Wall -Wextra -Wpedantic)

file(GLOB core_source CONFIGURE_DEPENDS core/src/*.c)
add_library(core STATIC ${core_source})

target_include_directories(core PUBLIC core/src)

add_subdirectory(include/unity)

add_executable(char_array_tests core/test/test_char_array.c include/unity/src/unity.c)
target_link_libraries(char_array_tests PRIVATE core unity)

add_executable(scheduler scheduler/main.c scheduler/scheduler.c)
target_link_libraries(scheduler PRIVATE core)

add_executable(runner runner/src/main.c runner/src/runner.c)
target_link_libraries(runner PRIVATE core)
