// Reads orders from a CSV file, feeds them to the book, prints every trade.
//
// Usage:  ./matching_engine data/sample_orders.csv
//
// CSV format (one order per line, header line first):
//   id,side,type,price_cents,qty
//   1,SELL,LIMIT,20000,100
//   2,BUY,LIMIT,20100,50

#include <iostream>

#include "OrderBook.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "usage: " << argv[0] << " <orders.csv>\n";
        return 1;
    }

    OrderBook book;
    (void)book;

    // TODO (Week 1):
    // 1. Open argv[1] with std::ifstream, skip the header line.
    // 2. For each line, split on ',' and build an Order (timestamp = line number).
    // 3. Call book.addOrder(order) and print each Trade, e.g.
    //      TRADE buy=2 sell=1 qty=50 price=200.00
    // 4. At the end, print best bid / best ask.

    std::cout << "TODO: implement the CSV reader\n";
    return 0;
}
