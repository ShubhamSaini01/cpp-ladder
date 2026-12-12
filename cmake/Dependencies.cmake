# GoogleTest and Google Benchmark come from FetchContent by default (what CI
# uses). Set LADDER_USE_SYSTEM_DEPS=ON to use installed packages instead,
# e.g. `sudo apt install libgtest-dev libbenchmark-dev` for offline builds.
option(LADDER_USE_SYSTEM_DEPS "Use installed GoogleTest/Benchmark instead of downloading" OFF)
include(FetchContent)

if(LADDER_BUILD_TESTS)
  if(LADDER_USE_SYSTEM_DEPS)
    find_package(GTest REQUIRED)
  else()
    FetchContent_Declare(googletest
      URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
      DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
  endif()
endif()

if(LADDER_BUILD_BENCHMARKS)
  if(LADDER_USE_SYSTEM_DEPS)
    find_package(benchmark REQUIRED)
  else()
    FetchContent_Declare(benchmark
      URL https://github.com/google/benchmark/archive/refs/tags/v1.9.1.tar.gz
      DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
    set(BENCHMARK_ENABLE_GTEST_TESTS OFF CACHE BOOL "" FORCE)
    set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(benchmark)
  endif()
endif()
