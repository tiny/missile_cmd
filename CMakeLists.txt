cmake_minimum_required(VERSION 3.26)
project(missle_cmd LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

find_package(X11 REQUIRED)
find_package(RAYLIB REQUIRED)

add_executable(missle_cmd 
    src/main.cpp
    src/centralcore.cpp
    src/ui_main.cpp
    src/ui_object.cpp
)

target_include_directories(missle_cmd PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_include_directories(missle_cmd PUBLIC ${RAYLIB_INCLUDE_DIR})
target_link_libraries(missle_cmd PUBLIC ${RAYLIB_LIBRARY} X11::X11)

