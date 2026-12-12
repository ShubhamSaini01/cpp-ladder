#pragma once
// Instrumented type for rung 1: counts constructions, copies, moves and
// destructions so tests can assert exactly what a line of code does.
#include <cstddef>

namespace ladder {

struct LifetimeStats {
  std::size_t default_ctor = 0;
  std::size_t value_ctor = 0;
  std::size_t copy_ctor = 0;
  std::size_t move_ctor = 0;
  std::size_t copy_assign = 0;
  std::size_t move_assign = 0;
  std::size_t dtor = 0;

  [[nodiscard]] std::size_t copies() const noexcept { return copy_ctor + copy_assign; }
  [[nodiscard]] std::size_t moves() const noexcept { return move_ctor + move_assign; }
  [[nodiscard]] std::size_t alive() const noexcept {
    return default_ctor + value_ctor + copy_ctor + move_ctor - dtor;
  }
};

class LifetimeCounter {
 public:
  static LifetimeStats& stats() noexcept {
    static LifetimeStats s;
    return s;
  }
  static void reset() noexcept { stats() = {}; }

  LifetimeCounter() noexcept { ++stats().default_ctor; }
  explicit LifetimeCounter(int v) noexcept : value_(v) { ++stats().value_ctor; }
  LifetimeCounter(const LifetimeCounter& o) noexcept : value_(o.value_) { ++stats().copy_ctor; }
  LifetimeCounter(LifetimeCounter&& o) noexcept : value_(o.value_) {
    o.value_ = -1;
    ++stats().move_ctor;
  }
  LifetimeCounter& operator=(const LifetimeCounter& o) noexcept {
    value_ = o.value_;
    ++stats().copy_assign;
    return *this;
  }
  LifetimeCounter& operator=(LifetimeCounter&& o) noexcept {
    value_ = o.value_;
    o.value_ = -1;
    ++stats().move_assign;
    return *this;
  }
  ~LifetimeCounter() { ++stats().dtor; }

  [[nodiscard]] int value() const noexcept { return value_; }

 private:
  int value_ = 0;
};

}  // namespace ladder
