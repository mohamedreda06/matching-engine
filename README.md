# Matching Engine

A limit order book and matching engine written from scratch in C++17.

This is the core piece of software inside every stock exchange: it takes buy and sell orders, decides who trades with whom and at what price, and keeps track of everyone still waiting. I'm building it by hand to learn how exchanges work and how to write fast C++.

> **Status:** Week 1 of 4, scaffolding only. All the matching logic is still TODO.

## What is an order book?

An **order book** is the list of everyone who wants to buy or sell a stock right now, sorted by price.

- **Bids** are buyers. The highest bid is the **best bid**.
- **Asks** are sellers. The lowest ask is the **best ask**.
- The gap between them is the **spread**.

A **limit order** says "buy 100 shares, but pay no more than $201." If nobody is selling that cheaply, the order waits ("rests") in the book. A **market order** says "buy 100 shares at whatever the price is right now" and never rests.

## What does the matching engine do?

When a new order arrives, the engine checks whether it **crosses** the other side of the book (a buyer willing to pay at least what a seller is asking). If it does, they trade. Any quantity left over rests in the book.

### Price-time priority

When several orders could fill, the engine picks in this order:

1. **Best price first.** A seller asking $200 trades before one asking $201.
2. **Then first come, first served.** Two sellers both at $200: whoever arrived first trades first.

The trade happens at the price of the order that was **already resting** in the book.

### Example: Apple stock

```
Book is empty.

1. Seller: SELL 100 AAPL @ $200   -> nobody to trade with, rests in the book.

      BIDS            |   ASKS
                      |   100 @ $200.00

2. Buyer:  BUY  50 AAPL @ $201    -> crosses! The buyer will pay up to $201,
                                     and someone is selling at $200.

   TRADE: 50 shares @ $200.00  (the resting seller's price)

      BIDS            |   ASKS
                      |    50 @ $200.00   <- the other 50 still waiting
```

The buyer got a better price than they offered ($200 instead of $201), and the seller's remaining 50 shares keep their place in line.

## Design

```
            incoming order
                  |
                  v
          +---------------+      trades
          |   OrderBook   | ----------------> output
          +---------------+
          |               |
   bids (high -> low)   asks (low -> high)
   std::map<price, deque<Order>>
          |
   $201: [o7] [o9]          <- FIFO queue at each price
   $200: [o2]
   $199: [o4] [o5] [o8]

   index: unordered_map<id, location>   <- jump straight to an order to cancel it
```

| Piece | Choice | Why |
|---|---|---|
| Price | `int64_t` cents | Floating point can't represent money exactly |
| Price levels | `std::map` | Sorted, so best price is `begin()`; O(log n) insert/find |
| Orders at a level | `std::deque` | FIFO: pop from the front, push to the back |
| Cancel lookup | `std::unordered_map` | O(1) average to find an order by id |

Files:

```
include/Order.h      Order struct (id, side, type, price, qty, timestamp)
include/Trade.h      Trade struct (buyer, seller, price, qty)
include/OrderBook.h  OrderBook class: addOrder, cancelOrder, bestBid, bestAsk
src/OrderBook.cpp    The matching logic
src/main.cpp         Reads orders from a CSV, prints trades
tests/               Matching rules, partial fills, priority, cancels
bench/               1M random orders, reports orders/sec
data/                Sample order files
```

## Build and run

Needs CMake 3.16+ and a C++17 compiler.

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

./build/matching_engine data/sample_orders.csv   # run on sample orders
./build/tests                                    # run tests
./build/benchmark                                # measure throughput
```

## Roadmap

- [ ] **Before week 1:** [C++ quick review](docs/cpp-review.md)
- [ ] **Week 1:** `Order` and `OrderBook`, limit orders, basic matching, CSV reader
- [ ] **Week 2:** partial fills, cancels, market orders, full test suite
- [ ] **Week 3:** benchmark 1M orders, then optimize (memory pools, fewer copies, better data structures)
- [ ] **Week 4:** clean up, finish this README with results and lessons learned

## Benchmark results

_Not measured yet. Coming in Week 3._

| Version | Change | Orders/sec |
|---|---|---|
| v1 | Baseline (`map` + `deque`) | |

## What I learned

_Coming soon._
