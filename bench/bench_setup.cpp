// Template for later benchmarks: copy vs move of a heap-owning type.
#include <benchmark/benchmark.h>

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace {

std::vector<std::string> make_payload(std::size_t n) {
  return std::vector<std::string>(n, std::string(64, 'x'));
}

void BM_CopyVector(benchmark::State& state) {
  const auto src = make_payload(static_cast<std::size_t>(state.range(0)));
  for (auto _ : state) {
    auto dst = src;
    benchmark::DoNotOptimize(dst.data());
  }
}
BENCHMARK(BM_CopyVector)->Arg(1 << 10)->Arg(1 << 14);

// Moves the vector out and back each iteration: two pointer swaps, no
// allocation, so the timing is the move itself.
void BM_MoveVector(benchmark::State& state) {
  auto src = make_payload(static_cast<std::size_t>(state.range(0)));
  for (auto _ : state) {
    auto dst = std::move(src);
    benchmark::DoNotOptimize(dst.data());
    src = std::move(dst);
  }
}
BENCHMARK(BM_MoveVector)->Arg(1 << 10)->Arg(1 << 14);

}  // namespace
