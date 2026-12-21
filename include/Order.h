#pragma once

#include <cstdint>

// Which side of the book an order is on.
enum class Side { Buy, Sell };

// Limit = trade at this price or better. Market = trade at any price (Week 2).
enum class OrderType { Limit, Market };

// One order sent to the exchange.
// Prices are stored as int64 CENTS ($200.00 -> 20000). Never use double for money:
// 0.1 + 0.2 != 0.3 in floating point, and two "equal" prices could fail to match.
struct Order {
    uint64_t  id        = 0;   // unique order id
    Side      side      = Side::Buy;
    OrderType type      = OrderType::Limit;
    int64_t   price     = 0;   // limit price in cents (ignored for market orders)
    uint32_t  qty       = 0;   // shares still left to fill
    uint64_t  timestamp = 0;   // arrival order, used for time priority

    // TODO (Week 1): add any helpers you find useful, e.g. isBuy() or isFilled().
};
