function(ladder_add_benchmark name)
  add_executable(${name} ${ARGN})
  target_link_libraries(${name} PRIVATE ladder benchmark::benchmark_main)
endfunction()

ladder_add_benchmark(bench_setup bench_setup.cpp)
