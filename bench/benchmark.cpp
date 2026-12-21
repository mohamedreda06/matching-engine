// Throughput benchmark: how many orders per second can the book process?
//
// Run a Release build for real numbers:
//   cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build
//   ./build/benchmark

#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

#include "OrderBook.h"

int main() {
    constexpr std::size_t kNumOrders = 1'000'000;

    // TODO (Week 3):
    // 1. Pre-generate kNumOrders random orders BEFORE starting the clock
    //    (random side, price near a mid like 20000 +/- 50 cents, qty 1-100).
    //    Use a fixed seed (std::mt19937_64 rng(42)) so runs are comparable.
    // 2. Start the clock, feed every order to the book, stop the clock.
    // 3. Print total time, orders/sec, and trades produced.
    // 4. Later: mix in ~20% cancels, and measure latency percentiles (p50/p99).

    std::vector<Order> orders;
    orders.reserve(kNumOrders);

    OrderBook book;
    auto start = std::chrono::steady_clock::now();
    // feed orders here
    auto end = std::chrono::steady_clock::now();

    double secs = std::chrono::duration<double>(end - start).count();
    (void)book;
    (void)secs;

    std::cout << "TODO: implement the benchmark\n";
    return 0;
}
