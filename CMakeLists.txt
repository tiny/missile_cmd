cmake_minimum_required(VERSION 3.26)
project(missile_cmd LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

if(NOT DEFINED TARGET_PLATFORM)
    set(TARGET_PLATFORM "Linux")
endif()

string(TOLOWER "${TARGET_PLATFORM}" TARGET_PLATFORM_LOWER)

if(CMAKE_SYSTEM_NAME STREQUAL "Emscripten" OR TARGET_PLATFORM_LOWER STREQUAL "wasm" OR TARGET_PLATFORM_LOWER STREQUAL "webassembly" OR TARGET_PLATFORM_LOWER STREQUAL "emscripten")
    message(STATUS "Configuring for WebAssembly")
    set(raylib_DIR "/mnt/drive_e/wrk/raylib/install-wasm/lib/cmake/raylib")
    list(APPEND CMAKE_PREFIX_PATH "/mnt/drive_e/wrk/raylib/install-wasm")
    find_package(raylib CONFIG REQUIRED)
else()
    find_package(X11 REQUIRED)
    find_package(RAYLIB REQUIRED)
endif()

add_executable(missile_cmd 
    src/main.cpp
    src/centralcore.cpp
    src/ui_main.cpp
    src/ui_object.cpp
)

target_include_directories(missile_cmd PUBLIC ${CMAKE_SOURCE_DIR}/src)

if(CMAKE_SYSTEM_NAME STREQUAL "Emscripten" OR TARGET_PLATFORM_LOWER STREQUAL "wasm" OR TARGET_PLATFORM_LOWER STREQUAL "webassembly" OR TARGET_PLATFORM_LOWER STREQUAL "emscripten")
    target_link_options(missile_cmd PRIVATE
        -sASYNCIFY=1
        -sASSERTIONS=1
        -sUSE_GLFW=3
        -sENVIRONMENT=web
    )
    target_link_libraries(missile_cmd PRIVATE raylib)
else()
    target_include_directories(missile_cmd PUBLIC ${RAYLIB_INCLUDE_DIR})
    target_link_libraries(missile_cmd PRIVATE ${RAYLIB_LIBRARY} X11::X11)
endif()

