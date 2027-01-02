cmake_minimum_required(VERSION 3.21)
project(Aether LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(CURL REQUIRED)
qt_standard_project_setup()

qt_add_executable(aether
    desktop/main.cpp
    desktop/window.h
    desktop/window.cpp
    engine/networking/fetch.h
    engine/networking/fetch.cpp
    engine/html/splitter.h
    engine/html/splitter.cpp
    engine/dom/node.h
    engine/dom/node.cpp
)
target_include_directories(aether PRIVATE engine)
target_link_libraries(aether PRIVATE Qt6::Widgets CURL::libcurl)