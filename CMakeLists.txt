cmake_minimum_required(VERSION 3.25)
project(engine VERSION 0.1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

FetchContent_Declare(SDL3
  GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
  GIT_TAG release-3.2.0
  GIT_SHALLOW TRUE)
set(SDL_SHARED OFF CACHE BOOL "Build SDL as a shared library" FORCE)
set(SDL_STATIC ON CACHE BOOL "Build SDL as a static library" FORCE)
FetchContent_MakeAvailable(SDL3)

FetchContent_Declare(imgui_src
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG docking
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(imgui_src)

add_library(imgui STATIC
    ${imgui_src_SOURCE_DIR}/imgui.cpp
    ${imgui_src_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_src_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_src_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_src_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
    ${imgui_src_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp)

target_include_directories(imgui PUBLIC
    ${imgui_src_SOURCE_DIR}
    ${imgui_src_SOURCE_DIR}/backends)

target_link_libraries(imgui PUBLIC SDL3::SDL3-static)

FetchContent_Declare(flecs
    GIT_REPOSITORY https://github.com/SanderMertens/flecs.git
    GIT_TAG master
    GIT_SHALLOW TRUE)
set(FLECS_SHARED OFF CACHE BOOL "Build Flecs as a shared library" FORCE)
set(FLECS_STATIC ON CACHE BOOL "Build Flecs as a static library" FORCE)
FetchContent_MakeAvailable(flecs)

add_executable(engine
    src/main.cpp
    src/core/app.cpp
    src/core/layer_stack.cpp
    src/window/sdl3/sdl3_window.cpp
    src/input/sdl3/sdl3_input_system.cpp
    src/gpu/gfx_command_list.cpp
    src/gpu/gfx_device.cpp
    src/layers/editor_layer.cpp
    src/layers/game_layer.cpp)

target_include_directories(engine PRIVATE include)
target_link_libraries(engine PRIVATE SDL3::SDL3-static imgui flecs::flecs_static)

add_custom_target(compile-commands ALL
    COMMAND ${CMAKE_COMMANDS} -E copy_if_different
    ${CMAKE_BINARY_DIR}/compile_commands.json
    ${CMAKE_SOURCE_DIR}/compile_commands.json)