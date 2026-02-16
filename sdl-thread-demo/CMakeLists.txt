cmake_minimum_required(VERSION 3.10.0)

project(sdl_thread_demo)

SET(CMAKE_BUILD_TYPE Debug)

SET(CMAKE_CXX_COMPILER g++)

set(DEMO_SOURCES
    sdl-thread-demo.cpp
)

set(ENGINE_LIBS
    stdc++ opengl32 sdl2)

add_executable(sdl_thread_demo ${DEMO_SOURCES})

target_link_libraries(sdl_thread_demo ${ENGINE_LIBS})