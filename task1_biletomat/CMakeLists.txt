cmake_minimum_required(VERSION 3.15)
project(biletomat CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(httplib REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(GTest REQUIRED)

add_executable(biletomat_server
    src/server/main.cpp
    src/server/Server.cpp
)

add_executable(biletomat_client
    src/client/main.cpp
    src/client/Client.cpp
    src/client/CoinChange.cpp
)

add_executable(biletomat_tests
    tests/test_main.cpp
    src/client/Client.cpp
    src/client/CoinChange.cpp
    src/server/Server.cpp
)

target_include_directories(biletomat_server PRIVATE src/shared src/server)
target_include_directories(biletomat_client PRIVATE src/shared src/client)
target_include_directories(biletomat_tests PRIVATE src/shared src/server src/client)

target_link_libraries(biletomat_server
    httplib::httplib
    nlohmann_json::nlohmann_json
)

target_link_libraries(biletomat_client
    httplib::httplib
    nlohmann_json::nlohmann_json
)

target_link_libraries(biletomat_tests
    GTest::gtest
    GTest::gtest_main
    httplib::httplib
    nlohmann_json::nlohmann_json
)