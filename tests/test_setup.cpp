// Smoke tests that prove the toolchain, the sanitizers and the counter work.
#include <gtest/gtest.h>

#include <atomic>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

#include "ladder/lifetime_counter.hpp"
#include "ladder/version.hpp"

using ladder::LifetimeCounter;

TEST(Setup, LibraryLinks) { EXPECT_FALSE(std::string_view{ladder::version()}.empty()); }

TEST(Setup, CounterSeesCopyAndMove) {
  LifetimeCounter::reset();
  {
    LifetimeCounter a{42};
    LifetimeCounter b = a;             // copy
    LifetimeCounter c = std::move(a);  // move
    EXPECT_EQ(b.value(), 42);
    EXPECT_EQ(c.value(), 42);
  }
  const auto& s = LifetimeCounter::stats();
  EXPECT_EQ(s.copies(), 1U);
  EXPECT_EQ(s.moves(), 1U);
  EXPECT_EQ(s.alive(), 0U);
}

TEST(Setup, VectorMovesOnGrowthBecauseMoveIsNoexcept) {
  LifetimeCounter::reset();
  std::vector<LifetimeCounter> v;
  for (int i = 0; i < 100; ++i) v.emplace_back(i);
  EXPECT_EQ(LifetimeCounter::stats().copies(), 0U);
}

// Gives the TSan job real threads to watch. Task 4.1 adds a broken version.
TEST(Setup, AtomicCounterAcrossThreads) {
  std::atomic<int> counter{0};
  std::vector<std::jthread> threads;
  for (int t = 0; t < 4; ++t) {
    threads.emplace_back([&counter] {
      for (int i = 0; i < 10'000; ++i) counter.fetch_add(1, std::memory_order_relaxed);
    });
  }
  threads.clear();  // jthread joins on destruction
  EXPECT_EQ(counter.load(), 40'000);
}
