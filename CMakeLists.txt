cmake_minimum_required(VERSION 3.16)
project(dougui VERSION 0.1.0 LANGUAGES CXX)

if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    set(DOUGUI_IS_TOP ON)
endif()

option(DOUGUI_BUILD_ADAPTERS "Build adapters" ON)
option(DOUGUI_BUILD_EXAMPLES "Build examples" ${DOUGUI_IS_TOP})

add_library(dougui INTERFACE)
add_library(dougui::dougui ALIAS dougui)
target_include_directories(dougui INTERFACE include)
target_compile_features(dougui INTERFACE cxx_std_20)

if(DOUGUI_BUILD_ADAPTERS)
    add_library(dougui_raylib INTERFACE)
    add_library(dougui::raylib ALIAS dougui_raylib)
    target_sources(dougui_raylib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/adapters/raylib/dougui_raylib.h)
    target_include_directories(dougui_raylib INTERFACE adapters/raylib)
    target_link_libraries(dougui_raylib INTERFACE dougui raylib)

    add_library(dougui_glm INTERFACE)
    target_include_directories(dougui_glm INTERFACE adapters/glm)
    target_link_libraries(dougui_glm INTERFACE dougui)

    if(TARGET glfw)
        add_library(dougui_glfw STATIC adapters/glfw/dougui_glfw.cpp)
        target_include_directories(dougui_glfw PUBLIC adapters/glfw)
        target_link_libraries(dougui_glfw PUBLIC dougui glfw)
    endif()

    if(TARGET glad AND TARGET freetype)
        add_library(dougui_gl STATIC adapters/opengl/dougui_gl.cpp)
        target_include_directories(dougui_gl PUBLIC adapters/opengl)
        target_link_libraries(dougui_gl PUBLIC dougui glad PRIVATE freetype glm)
    endif()
endif()

if(DOUGUI_BUILD_EXAMPLES)
    add_subdirectory(examples/raylib/counter)
    add_subdirectory(examples/raylib/basic_raylib)
endif()
