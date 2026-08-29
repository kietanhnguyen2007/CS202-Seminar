cmake_minimum_required(VERSION 3.14)
project(ProxyPatternDemo CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Demo executable
add_executable(proxy_demo source/main.cpp)

# Tests executable
add_executable(proxy_tests source/tests.cpp)

# Enable testing
enable_testing()
add_test(NAME proxy_tests COMMAND proxy_tests)
