cmake_minimum_required(VERSION 3.21)
project(integrate-imgui-android-sdl3-cpp)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(SDL3 SHARED IMPORTED)
set_target_properties(SDL3 PROPERTIES
    IMPORTED_LOCATION "C:/libs/sdl3-3.4.14-android/arm64-v8a/lib/libSDL3.so"
)

add_library(app SHARED 
    src/main.cpp
    C:/libs/imgui-1.92.9/imgui.cpp
    C:/libs/imgui-1.92.9/imgui_draw.cpp
    C:/libs/imgui-1.92.9/imgui_tables.cpp
    C:/libs/imgui-1.92.9/imgui_widgets.cpp
    C:/libs/imgui-1.92.9/backends/imgui_impl_sdl3.cpp
    C:/libs/imgui-1.92.9/backends/imgui_impl_sdlrenderer3.cpp
)

target_include_directories(app PRIVATE 
    "C:/libs/sdl3-3.4.14-android/arm64-v8a/include"
    "C:/libs/imgui-1.92.9"
    "C:/libs/imgui-1.92.9/backends"
)

target_link_libraries(app PRIVATE SDL3)
