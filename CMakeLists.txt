cmake_minimum_required(VERSION 3.15)
project(pong-raylib C)

set(CMAKE_C_STANDARD 11)

add_subdirectory(external/raylib)

add_executable(pong-raylib
    src/main.c
)

target_link_libraries(pong-raylib raylib)
