cmake_minimum_required(VERSION 3.10)
project(RbfNetwork)

set(CMAKE_CXX_STANDARD 20)

add_executable(RbfNetwork main.cpp
        include/rbf_unit.h)
target_include_directories(RbfNetwork PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Tests
enable_testing()

add_executable(tests tests/test.cpp)
target_include_directories(tests PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/lib)

add_test(NAME rbf_unit_test COMMAND tests)
