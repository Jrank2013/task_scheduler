cmake_minimum_required(VERSION 4.4)
project(task_runner C)

set(CMAKE_C_STANDARD 99)

add_compile_options(-Wall -Wextra -Wpedantic)

file(GLOB core_source CONFIGURE_DEPENDS core/src/*.c)
add_library(core STATIC ${core_source})
target_include_directories(core PUBLIC core/src)

add_subdirectory(include/unity)

file(GLOB core_test_source CONFIGURE_DEPENDS core/test/*.c)
add_executable(char_array_tests ${core_test_source})
target_link_libraries(char_array_tests PRIVATE core unity)

##
# Scheduler
##
add_executable(scheduler scheduler/main.c scheduler/scheduler.c)
target_link_libraries(scheduler PRIVATE core)

###
#  Runner
###
file(GLOB runner_source CONFIGURE_DEPENDS runner/src/*.c)
add_library(runner_lib STATIC ${runner_source})
target_include_directories(runner_lib PUBLIC runner/src)

add_executable(runner runner/main.c ${runner_source})
target_link_libraries(runner PRIVATE core runner_lib)

file(GLOB runner_test_source CONFIGURE_DEPENDS runner/test/*.c)
add_executable(runner_tests ${runner_test_source})
target_link_libraries(runner_tests PRIVATE runner_lib unity)
