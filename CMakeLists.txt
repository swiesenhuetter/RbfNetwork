cmake_minimum_required(VERSION 3.10)
project(RbfNetwork)

set(CMAKE_CXX_STANDARD 20)

# --- Build Catch2 Library ---
# This command tells CMake to enter the 'lib/catch' directory and
# execute the CMakeLists.txt file there. This will create the 'catch2' library target.
add_subdirectory(lib/catch)


# --- Main Executable ---
add_executable(RbfNetwork main.cpp src/rbf_unit.cpp)
target_include_directories(RbfNetwork PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/lib
)


# --- Tests ---
enable_testing()

# Create the 'tests' executable by combining the test runner main file
# with all other test files.
add_executable(tests tests/test_main.cpp tests/test.cpp src/rbf_unit.cpp)

# 1. Add the include directories for your own project's headers and libraries.
target_include_directories(tests PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/lib
)

# 2. Link the 'tests' executable against the 'catch2' library.
#    This automatically handles include paths for Catch2 as well.
target_link_libraries(tests PRIVATE catch2)

# Register the test with CTest
add_test(NAME rbf_unit_test COMMAND tests)
