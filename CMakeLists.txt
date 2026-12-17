cmake_minimum_required(VERSION 3.15)
project(EngPrac CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(FLTK_BUILD_TEST OFF CACHE BOOL "" FORCE)
set(FLTK_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    fltk
    GIT_REPOSITORY https://github.com/fltk/fltk
    GIT_TAG        release-1.3.9
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(fltk)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "project/*.cpp")
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/import DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

add_executable(project ${SOURCES}
    project/game_cycle/window.cpp
    project/game_cycle/constants.h
    project/main.cpp
    project/player/player.cpp
    project/projectile/projectile.cpp
    project/projectile/spawner.cpp
    project/projectile/projectile.h
    project/user_interface/game_state.h
    project/user_interface/hud.cpp
    project/user_interface/menu.cpp
    project/game/game.cpp
    project/renderer/renderer.cpp)

target_link_libraries(project PRIVATE
    fltk
    fltk_images
    fltk_png
    fltk_z
)

target_include_directories(project PRIVATE 
    ${fltk_SOURCE_DIR} 
    ${fltk_BINARY_DIR}
    project
)

add_executable(run_tests
    tests/run_tests.cpp
    project/game/game.cpp
    project/player/player.cpp
    project/projectile/projectile.cpp
    project/projectile/spawner.cpp
)

target_include_directories(run_tests PRIVATE project)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_cases.txt DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/tests)
