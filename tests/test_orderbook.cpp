// Minimal test runner, no external libraries. Add a test with TEST(name) { ... }
// and check things with CHECK(condition). Run: ./tests  (exit code 0 = all passed)
//
// Every test below is a TODO. Fill them in as you build each feature; they
// start out passing because they are empty.

#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include "OrderBook.h"

namespace {
struct TestCase { std::string name; std::function<void()> fn; };
std::vector<TestCase>& registry() { static std::vector<TestCase> r; return r; }
int g_failures = 0;
struct Register { Register(const char* n, std::function<void()> f) { registry().push_back({n, f}); } };
}  // namespace

#define TEST(name) \
    static void name(); \
    static Register reg_##name(#name, name); \
    static void name()

#define CHECK(cond) \
    do { if (!(cond)) { ++g_failures; \
        std::cerr << "  FAIL " << __FILE__ << ":" << __LINE__ << "  " #cond "\n"; } } while (0)

// ---------------------------------------------------------------------------
// Week 1
// ---------------------------------------------------------------------------

TEST(full_fill) {
    // TODO: SELL 100 @ $200, then BUY 100 @ $200.
    // Expect 1 trade of 100 @ 20000 and an empty book.
}

TEST(partial_fill_rests_remainder) {
    // TODO: the README's Apple example.
    // SELL 100 @ $200, then BUY 50 @ $201.
    // Expect 1 trade of 50 @ 20000 (the resting price), 50 left on the ask at 20000,
    // and no bid resting.
}

TEST(no_cross_both_rest) {
    // TODO: BUY 10 @ $199, SELL 10 @ $201. No trades.
    // bestBid() == 19900, bestAsk() == 20100.
}

TEST(price_priority) {
    // TODO: SELL @ $201 then SELL @ $200. A BUY @ $201 should hit $200 first.
}

TEST(same_price_time_priority) {
    // TODO: SELL id=1 50 @ $200, then SELL id=2 50 @ $200. BUY 50 @ $200
    // must trade with id=1 (it arrived first), and id=2 stays.
}

TEST(sweep_multiple_levels) {
    // TODO: asks at $200 (10), $201 (10), $202 (10). BUY 25 @ $202
    // -> trades 10@200, 10@201, 5@202; 5 left at $202.
}

// ---------------------------------------------------------------------------
// Week 2
// ---------------------------------------------------------------------------

TEST(cancel_resting_order) {
    // TODO: add an order, cancel it, check it's gone and the level is erased.
}

TEST(cancel_unknown_id_returns_false) {
    // TODO: cancelOrder(999) on an empty book returns false.
}

TEST(market_order_never_rests) {
    // TODO: MARKET BUY 150 against 100 resting. 100 trade, 50 is dropped (not rested).
}

int main() {
    for (auto& t : registry()) {
        int before = g_failures;
        t.fn();
        std::cout << (g_failures == before ? "[ OK ] " : "[FAIL] ") << t.name << "\n";
    }
    std::cout << (g_failures == 0 ? "All tests passed\n" : "Some tests failed\n");
    return g_failures == 0 ? 0 : 1;
}
