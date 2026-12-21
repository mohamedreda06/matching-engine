#pragma once

#include <cstdint>

// A fill: some quantity changed hands between one buyer and one seller.
struct Trade {
    uint64_t buyId  = 0;   // id of the buy order
    uint64_t sellId = 0;   // id of the sell order
    int64_t  price  = 0;   // execution price in cents (the RESTING order's price)
    uint32_t qty    = 0;   // shares traded
};
