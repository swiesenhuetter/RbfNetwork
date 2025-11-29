# CMakeLists.txt for building Catch2 as a static library

cmake_minimum_required(VERSION 3.10)
project(Catch2_Library)

# Create a static library named "catch2" from the implementation source file.
# We will create "catch2_main.cpp" in the next step.
add_library(catch2 STATIC catch2_main.cpp
        catch_amalgamated.cpp)

# Make the current directory (which contains catch_amalgamated.hpp)
# available to any target that links against this library.
target_include_directories(catch2 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
