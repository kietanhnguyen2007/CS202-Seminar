cmake_minimum_required(VERSION 3.16)
project(DecoratorPatternReport LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(decorator_demo source/main.cpp)
target_include_directories(decorator_demo PRIVATE source)

add_executable(decorator_tests source/tests.cpp)
target_include_directories(decorator_tests PRIVATE source)

enable_testing()
add_test(NAME decorator_tests COMMAND decorator_tests)
