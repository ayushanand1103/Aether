cmake_minimum_required(VERSION 3.21)
project(Aether LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(aether
    desktop/main.cpp
    desktop/window.h
    desktop/window.cpp
)

target_link_libraries(aether PRIVATE Qt6::Widgets)