cmake_minimum_required(VERSION 3.16)

project(linux_web_monitor)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

include_directories(
    include
    third_party/Crow/include
)

add_executable(monitor_backend
    src/main.cpp
    src/system_reader.cpp
    src/websocket_server.cpp
    src/json_serializer.cpp
)

target_link_libraries(
    monitor_backend
    Threads::Threads
)
