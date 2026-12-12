# Warnings and sanitizer flags live on this INTERFACE target, so they apply to
# our code only, never to GoogleTest or Google Benchmark.
add_library(ladder_options INTERFACE)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(ladder_options INTERFACE
    -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion
    -Wnon-virtual-dtor -Wold-style-cast -Woverloaded-virtual
    $<$<BOOL:${LADDER_WARNINGS_AS_ERRORS}>:-Werror>)
elseif(MSVC)
  target_compile_options(ladder_options INTERFACE /W4 $<$<BOOL:${LADDER_WARNINGS_AS_ERRORS}>:/WX>)
endif()
