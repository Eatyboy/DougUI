cmake_minimum_required(VERSION 3.16)

enable_language(C)

include(FetchContent)

if(NOT TARGET raylib)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG        5.5
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(raylib)
endif()

add_executable(dougui_example_raylib_counter main.cpp)
target_link_libraries(dougui_example_raylib_counter PRIVATE dougui::dougui dougui::raylib raylib)
target_compile_definitions(dougui_example_raylib_counter PRIVATE DOUGUI_EXAMPLE_RESOURCES="${CMAKE_CURRENT_SOURCE_DIR}/resources")

