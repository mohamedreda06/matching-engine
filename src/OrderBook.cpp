#include "OrderBook.h"

std::vector<Trade> OrderBook::addOrder(Order order) {
    std::vector<Trade> trades;
    // TODO (Week 1):
    // 1. Buy  -> look at the lowest ask.  Sell -> look at the highest bid.
    // 2. While prices cross and order.qty > 0:
    //      - trade against the FRONT order of that price level
    //      - trade price = the resting order's price
    //      - reduce both quantities, record a Trade
    //      - pop filled orders, erase empty price levels
    // 3. If qty is left (and it's a limit order), push it to the BACK of its
    //    own side's queue at its price (and into the index, Week 2).
    // 4. Return the trades.
    (void)order;
    return trades;
}

bool OrderBook::cancelOrder(uint64_t orderId) {
    // TODO (Week 2): find the order, remove it, erase the level if it's now empty.
    (void)orderId;
    return false;
}

int64_t OrderBook::bestBid() const {
    // TODO (Week 1)
    return kNoPrice;
}

int64_t OrderBook::bestAsk() const {
    // TODO (Week 1)
    return kNoPrice;
}

uint64_t OrderBook::volumeAt(Side side, int64_t price) const {
    // TODO (Week 1): sum qty of every order at that price on that side.
    (void)side;
    (void)price;
    return 0;
}

std::size_t OrderBook::size() const {
    // TODO (Week 1)
    return 0;
}
