# cpp-ladder

Modern C++ for performance engineering and inference engines: one task at a
time, each with code, a test or benchmark, and a short written note.
The full ladder (7 rungs, 46 tasks) lives in the plan doc; this repo holds the work.

[![CI](../../actions/workflows/ci.yml/badge.svg)](../../actions/workflows/ci.yml)

## Build

Needs CMake 3.24+, Ninja, and GCC 13+ or Clang 18+ (C++20).

```bash
cmake --preset gcc            # or: clang, asan-ubsan, tsan, bench
cmake --build --preset gcc
ctest --preset gcc
./build/gcc/bench/bench_setup
```

GoogleTest and Google Benchmark are downloaded by CMake. To use installed
packages instead (`sudo apt install libgtest-dev libbenchmark-dev`), add
`-DLADDER_USE_SYSTEM_DEPS=ON` to the configure step.

| Preset | Compiler | Build type | What it is for |
| --- | --- | --- | --- |
| `gcc` | g++ | RelWithDebInfo | Tests + benchmarks |
| `clang` | clang++ | RelWithDebInfo | Tests + benchmarks |
| `asan-ubsan` | clang++ | Debug | Memory errors and undefined behaviour |
| `tsan` | clang++ | Debug | Data races |
| `bench` | clang++ | Release | Real benchmark numbers (no tests) |

Our code builds with `-Wall -Wextra -Wpedantic -Wshadow -Wconversion
-Wsign-conversion -Werror` (see `cmake/Warnings.cmake`); third-party code does not.

CI runs all four of `gcc`, `clang`, `asan-ubsan` and `tsan` on every push and PR.

## Layout

```
include/ladder/   headers, one per topic (lifetime_counter.hpp, ...)
src/              non-header code, built into the `ladder` library
tests/            GoogleTest, one executable per rung (test_rung1.cpp, ...)
bench/            Google Benchmark, one file per experiment
notes/            one short note per task: what I did, the number, why
```

Add a test with `ladder_add_test(test_rung1 test_rung1.cpp)` in
`tests/CMakeLists.txt`, and a benchmark with `ladder_add_benchmark(...)` in
`bench/CMakeLists.txt`.

## Notes convention

Each task gets `notes/<task-id>.md` (for example `notes/1.1.md`) with 3 to 5
lines: what was built, the measured number, and the one-paragraph "why".
These notes are the interview answers.

## Progress

| Rung | Topic | Tasks | Done |
| --- | --- | --- | --- |
| 0 | Setup: CMake, tests, benchmarks, CI, sanitizers | 0.1 | yes |
| 1 | Ownership, value categories, move semantics | 1.1 to 1.6 | |
| 2 | Templates and compile-time code | 2.1 to 2.7 | |
| 3 | Memory, allocators, data layout, SIMD | 3.1 to 3.8 | |
| 4 | Concurrency and the memory model | 4.1 to 4.8 | |
| 5 | Performance tooling | 5.1 to 5.6 | |
| 6 | C++ inside real inference engines | 6.1 to 6.6 | |
| 7 | Open source PR | 7.1 to 7.5 | |
