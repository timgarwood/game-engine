cmake_minimum_required(VERSION 3.10.0)

project(sdl_thread_demo)

SET(CMAKE_BUILD_TYPE Debug)

SET(CMAKE_CXX_COMPILER g++)

set(DEMO_SOURCES
    callback/callback_queue.cpp
    callback/callback.cpp
    net/engine_ip_address.cpp
    net/engine_sdl_tcp_server.cpp
    task/sdl_semaphore_factory.cpp
    task/sdl_semaphore.cpp
    task/sdl_mutex_factory.cpp
    task/sdl_engine_task_factory.cpp
    task/sdl_task.cpp
    task/sdl_mutex.cpp
)

set(ENGINE_LIBS
    stdc++ opengl32 sdl2 SDL2_net)

add_executable(sdl_thread_demo sdl-thread-demo.cpp ${DEMO_SOURCES})
add_executable(sdl_net_demo sdl-net-demo.cpp ${DEMO_SOURCES})

target_include_directories(sdl_thread_demo PUBLIC 
    ./
    callback 
    task 
    net
)

target_include_directories(sdl_net_demo PUBLIC 
    ./
    callback 
    task 
    net
)

target_link_libraries(sdl_thread_demo ${ENGINE_LIBS})
target_link_libraries(sdl_net_demo ${ENGINE_LIBS})