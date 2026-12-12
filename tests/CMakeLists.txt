include(GoogleTest)

# One executable per rung keeps sanitizer output easy to read.
function(ladder_add_test name)
  add_executable(${name} ${ARGN})
  target_link_libraries(${name} PRIVATE ladder GTest::gtest_main)
  gtest_discover_tests(${name} DISCOVERY_TIMEOUT 60)
endfunction()

ladder_add_test(test_setup test_setup.cpp)
