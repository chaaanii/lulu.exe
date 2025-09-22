cmake_minimum_required(VERSION 3.29)
project(lulu)

set(CMAKE_CXX_STANDARD 20)

add_executable(lulu app.rc
        src/main.cpp
        src/systray.h
        src/systray.cpp
        src/pch.h
        src/window.h
        src/window.cpp
        src/hook.h
        src/hook.cpp
        src/input.cpp
        src/input.h
        src/settingsWindow.cpp
        src/settingsWindow.h
        src/settingsManager.cpp 
        src/settingsManager.h
        src/keyConfig.cpp
        src/keyConfig.h
        app.h
)

target_sources(lulu PRIVATE app.rc)
target_precompile_headers(lulu PRIVATE src/pch.h)

if (CMAKE_BUILD_TYPE AND CMAKE_BUILD_TYPE STREQUAL "Release")
    target_link_libraries(lulu PRIVATE -static -mwindows)
endif ()

if (MSVC)
    target_link_options(lulu PRIVATE /SUBSYSTEM:WINDOWS)
endif()

add_compile_options(-municode)