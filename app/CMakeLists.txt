cmake_minimum_required(VERSION 3.16)
project(stm32_rtos_node C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(sim_node
    app/state_machine.c
    tests/sim_main.c
)

target_include_directories(sim_node PRIVATE app)
target_compile_options(sim_node PRIVATE -Wall -Wextra -Werror)
