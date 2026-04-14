cmake_minimum_required(VERSION 3.15)
project(log_analyzer CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GTest REQUIRED)

add_executable(log_analyzer
    "src/main.cpp"
 "src/LogParser.cpp" "src/LogFilter.cpp")

add_executable(log_analyzer_tests
    tests/test_main.cpp
 "src/LogParser.cpp" "src/LogFilter.cpp")

target_include_directories(log_analyzer PRIVATE include)
target_include_directories(log_analyzer_tests PRIVATE include)

target_link_libraries(log_analyzer_tests
    GTest::gtest
    GTest::gtest_main
)