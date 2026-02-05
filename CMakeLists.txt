cmake_minimum_required(VERSION 3.15)
project(pong-raylib C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Find raylib
find_package(raylib 4.5 REQUIRED) # adjust version if needed

add_executable(pong-raylib
    src/main.c
)

target_link_libraries(pong-raylib
    raylib
)

# Some platforms need extra libs
if (APPLE)
    target_link_libraries(pong-raylib "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
elseif (UNIX AND NOT APPLE)
    target_link_libraries(pong-raylib m pthread dl)
endif()
