cmake_minimum_required(VERSION 3.15)
project(blueprint_layout CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(GTest REQUIRED)

set(COMMON_SOURCES
    "include/Graph.hpp"
    
    "src/AutoLayout.cpp"
    "include/GraphLoader.hpp"
    "src/GraphLoader.cpp"
)

add_executable(blueprint_layout
    src/main.cpp
    ${COMMON_SOURCES}
    "include/Renderer.hpp"
    "src/Renderer.cpp"
)

add_executable(blueprint_tests
    tests/test_main.cpp
    ${COMMON_SOURCES}
)

target_include_directories(blueprint_layout PRIVATE include)
target_include_directories(blueprint_tests PRIVATE include)

target_link_libraries(blueprint_layout
    SDL2::SDL2
    SDL2::SDL2main
    sdl_ttf::sdl_ttf
    nlohmann_json::nlohmann_json
)

target_link_libraries(blueprint_tests
    GTest::gtest
    GTest::gtest_main
    nlohmann_json::nlohmann_json
)