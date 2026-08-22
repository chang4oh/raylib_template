cmake_minimum_required(VERSION 4.2)

project(playground LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# ---------------------------------------------------------
# raylib
# ---------------------------------------------------------

set(RAYLIB_VERSION 6.0)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG ${RAYLIB_VERSION}
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(raylib)


# ---------------------------------------------------------
# Dear ImGui
# ---------------------------------------------------------

FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG docking
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(imgui)

add_library(imgui STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
)

target_include_directories(imgui PUBLIC
        ${imgui_SOURCE_DIR}
)


# ---------------------------------------------------------
# rlImGui
# ---------------------------------------------------------

FetchContent_Declare(
        rlimgui
        GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git
        GIT_TAG main
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(rlimgui)


# ---------------------------------------------------------
# Executable
# ---------------------------------------------------------

add_executable(playground
        main.cpp
)
add_library(rlimgui STATIC
        ${rlimgui_SOURCE_DIR}/rlImgui.cpp
)

target_include_directories(rlimgui PUBLIC
        ${rlimgui_SOURCE_DIR}
)

target_link_libraries(rlimgui PUBLIC
        raylib
        imgui
)
target_link_libraries(playground PRIVATE
        raylib
        imgui
        rlimgui
)