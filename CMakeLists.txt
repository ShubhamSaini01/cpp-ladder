cmake_minimum_required(VERSION 3.24)
project(cpp_ladder LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(LADDER_BUILD_TESTS "Build unit tests" ON)
option(LADDER_BUILD_BENCHMARKS "Build Google Benchmark targets" ON)
option(LADDER_WARNINGS_AS_ERRORS "Treat warnings as errors" ON)
set(LADDER_SANITIZER "" CACHE STRING "Sanitizer build: '', 'address,undefined', or 'thread'")

include(cmake/Warnings.cmake)
include(cmake/Sanitizers.cmake)
include(cmake/Dependencies.cmake)

# Core library: every rung adds its headers/sources here.
add_library(ladder src/ladder.cpp)
target_include_directories(ladder PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(ladder PUBLIC ladder_options)

if(LADDER_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()

if(LADDER_BUILD_BENCHMARKS)
  add_subdirectory(bench)
endif()
