#pragma once

#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <unordered_map>
#include <vector>

#include "Order.h"
#include "Trade.h"

// A limit order book with price-time priority.
//
// Bids (buyers) are sorted high -> low, asks (sellers) low -> high, so the best
// price on each side is always begin(). At each price, orders wait in a FIFO queue:
// whoever arrived first gets filled first.
class OrderBook {
public:
    // Returned by bestBid()/bestAsk() when that side of the book is empty.
    static constexpr int64_t kNoPrice = -1;

    // Match an incoming order against the opposite side, then rest any leftover
    // quantity (limit orders only). Returns every trade that happened.
    std::vector<Trade> addOrder(Order order);

    // Remove a resting order by id. Returns false if the id is not in the book.
    bool cancelOrder(uint64_t orderId);

    // Highest bid / lowest ask in cents, or kNoPrice if that side is empty.
    int64_t bestBid() const;
    int64_t bestAsk() const;

    // Total resting quantity at one price on one side (handy for tests).
    uint64_t volumeAt(Side side, int64_t price) const;

    // Number of resting orders in the whole book.
    std::size_t size() const;

private:
    // price -> queue of orders at that price (first come, first served)
    std::map<int64_t, std::deque<Order>, std::greater<>> bids_;  // high -> low
    std::map<int64_t, std::deque<Order>>                 asks_;  // low -> high

    // TODO (Week 2): index for O(1)-ish cancels.
    // Decide what "where the order lives" means: side + price is enough to find
    // the level, but then you still scan the deque. Could a std::list + iterator
    // do better? This is a good design question to write about in the README.
    // std::unordered_map<uint64_t, /* your location type */> index_;

    // TODO (Week 1): private helpers, e.g. a match loop templated on the side.
};
