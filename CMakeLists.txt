cmake_minimum_required(VERSION 3.16)
project(ecu_fan_controller LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(fan_controller src/fan_controller.cpp)
target_include_directories(fan_controller PUBLIC src)

add_executable(fan_demo demo/main.cpp)
target_link_libraries(fan_demo PRIVATE fan_controller)

add_executable(fan_harness harness/main.cpp)
target_link_libraries(fan_harness PRIVATE fan_controller)
target_compile_definitions(fan_harness PRIVATE
    SCENARIO_DIR="${CMAKE_CURRENT_SOURCE_DIR}/scenarios")

include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(fan_tests tests/test_fan_controller.cpp)
target_link_libraries(fan_tests PRIVATE fan_controller GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(fan_tests)
add_test(NAME scenarios COMMAND fan_harness)
