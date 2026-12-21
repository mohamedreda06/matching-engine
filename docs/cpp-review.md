# C++ quick review for the matching engine

Only what this project uses. Plan for 2 to 3 days. For each topic: read for about 10 minutes, then write the tiny exercise program yourself in `practice/` (ignored by Git, see the bottom of this file).

Tick the boxes as you go. **Topic 4 (`std::map`) is the most important one.** Once it feels easy, `addOrder` will make sense.

| Day | Topics |
|---|---|
| 1 | 1. Structs and classes, 2. References and `const`, 3. vector and deque |
| 2 | 4. `std::map`, 5. `std::unordered_map`, 6. Loops |
| 3 | 7. Iterators, 8. Reading a file, then start `addOrder` |

---

## 1. Structs and classes  - [ ]

A `struct` groups data. A `class` is the same thing but members are `private` by default. Declarations go in `.h`, the code goes in `.cpp`.

```cpp
// Point.h
#pragma once
struct Point {
    int x = 0;
    int y = 0;
};

class Counter {
public:
    void add(int n);          // declared here...
    int total() const;
private:
    int total_ = 0;           // hidden from outside
};

// Counter.cpp
#include "Counter.h"
void Counter::add(int n) { total_ += n; }   // ...defined here
int Counter::total() const { return total_; }
```

**Where you'll see it:** `Order` and `Trade` are structs. `OrderBook` is a class. `OrderBook.h` declares, `OrderBook.cpp` defines.

**Exercise:** Make a `struct Book { std::string title; int pages; }`. Make 3 of them and print the one with the most pages.

---

## 2. References and `const`  - [ ]

```cpp
void grow(int x)        { x += 1; }   // copy: the caller's value does NOT change
void growRef(int& x)    { x += 1; }   // reference: the caller's value DOES change
void show(const int& x) { /* can read x, can't change it, no copy */ }

int a = 5;
grow(a);     // a is still 5
growRef(a);  // a is now 6
```

- `T&` = "use the original, don't copy it."
- `const T&` = "use the original, and promise not to change it." Use this for big things you only read.
- A method marked `const` (like `int total() const`) promises not to change the object.

**Where you'll see it:** when you trade against the front order, you need `Order& resting = queue.front();` so that reducing `resting.qty` changes the order *in the book*, not a copy. This is the #1 bug to watch for.

**Exercise:** Write `void halve(std::vector<int>& v)` that halves every number. Then write it again *without* the `&` and see what changes.

---

## 3. `std::vector` and `std::deque`  - [ ]

```cpp
#include <vector>
#include <deque>

std::vector<int> v;          // grows at the back
v.push_back(10);
v.push_back(20);
v.size();                    // 2
v[0];                        // 10

std::deque<int> line;        // a queue: add at back, remove at front
line.push_back(1);
line.push_back(2);
line.front();                // 1  (first in line)
line.pop_front();            // removes 1
line.empty();                // false, 2 is still there
```

**Where you'll see it:** `addOrder` returns a `std::vector<Trade>`. Each price level is a `std::deque<Order>`: first come, first served.

**Exercise:** Simulate a shop line: push 3 names into a deque, then serve (print and pop) from the front until it's empty.

---

## 4. `std::map`  - [ ]  ⭐ most important

A map stores **key → value**, always **sorted by key**.

```cpp
#include <map>

std::map<int, std::string> m;   // sorted low -> high
m[300] = "c";
m[100] = "a";
m[200] = "b";

m.begin()->first;               // 100  (smallest key)
m.begin()->second;              // "a"

for (auto& [key, value] : m) {  // visits 100, 200, 300 in order
    std::cout << key << " " << value << "\n";
}

auto it = m.find(200);
if (it != m.end()) { /* found it */ }
m.erase(200);                   // remove a key
m.count(999);                   // 0 = not there

std::map<int, std::string, std::greater<>> desc;  // sorted high -> low
```

Key facts:
- `m[key]` **creates** the key if it doesn't exist. Use `find` when you only want to look.
- `begin()` is always the smallest key (or the largest with `std::greater<>`).
- Insert, find and erase are O(log n).

**Where you'll see it:** `asks_` is `std::map<int64_t, std::deque<Order>>`, so `asks_.begin()` is the best ask. `bids_` uses `std::greater<>`, so `bids_.begin()` is the best bid.

**Exercise (do this one carefully):** Make `std::map<int, std::deque<std::string>> book;`. Add `"Ana"` and `"Ben"` at price 200, `"Cara"` at 201. Then:
1. Print the lowest price and who is first in line there.
2. Pop that person. If the line at that price is now empty, erase the price.
3. Repeat until the map is empty.

This is basically the heart of `addOrder` without the trade math.

---

## 5. `std::unordered_map`  - [ ]

Like `map`, but **not sorted** and usually faster (O(1) on average). Use it when you only need "look up by key."

```cpp
#include <unordered_map>

std::unordered_map<int, std::string> phone;
phone[42] = "Ana";
auto it = phone.find(42);
if (it != phone.end()) std::cout << it->second;   // Ana
phone.erase(42);
```

**Where you'll see it:** `index_` maps an order id to where the order lives, so `cancelOrder(id)` doesn't have to search the whole book.

**Exercise:** Store 3 students by id. Remove one by id, then try to find it and print "not found."

---

## 6. Loops  - [ ]

```cpp
for (int i = 0; i < 5; ++i) { }          // counted loop
for (auto& x : v) { }                    // every element (by reference)
while (qty > 0 && !line.empty()) {       // keep going while BOTH are true
    // ...
}
```

**Where you'll see it:** the matching loop is a `while`: *keep trading while I still have quantity and prices still cross.*

**Exercise:** You want to buy 25. Sellers have `{10, 10, 10}` in a deque. Write a `while` loop that takes from the front until you have 25, and prints each fill (10, 10, 5). The last seller should be left with 5.

---

## 7. Iterators  - [ ]

An iterator is a pointer-like "position" in a container.

```cpp
auto it = m.begin();     // position of the first element
it->first;               // its key
it->second;              // its value
++it;                    // move to the next one
it == m.end();           // true when you've gone past the last one
```

**The trap:** erasing an element makes its iterator invalid. Don't use `it` after `m.erase(it)`. Either re-read `m.begin()` after erasing, or use the return value: `it = m.erase(it);`.

**Where you'll see it:** after a price level becomes empty you erase it, then look at `begin()` again for the next best price.

**Exercise:** Fill a `std::map<int,int>` with keys 1 to 10. Erase every even key in one loop using `it = m.erase(it)`.

---

## 8. Reading a file  - [ ]

```cpp
#include <fstream>
#include <sstream>
#include <string>

std::ifstream file("data/sample_orders.csv");
std::string line;
std::getline(file, line);                 // skip the header line
while (std::getline(file, line)) {
    std::stringstream ss(line);
    std::string id, side, type, price, qty;
    std::getline(ss, id, ',');
    std::getline(ss, side, ',');
    // ... and so on
    int p = std::stoi(price);             // text -> number
}
```

**Where you'll see it:** `src/main.cpp` reads `data/sample_orders.csv` and turns each line into an `Order`.

**Exercise:** Make a `grades.csv` with `name,score` lines. Read it and print the average score.

---

## Practice folder

Put your exercise files in a `practice/` folder at the repo root. It's in `.gitignore`, so practice code won't clutter your portfolio. Compile one quickly from the **Developer Command Prompt for VS**:

```
cl /std:c++17 /EHsc practice\map_exercise.cpp
map_exercise.exe
```

## Good references

- [learncpp.com](https://www.learncpp.com/): clear, free tutorial. Use it to look up any topic above.
- [cppreference.com](https://en.cppreference.com/w/cpp/container/map): the official-style reference. Look at the examples at the bottom of each page.
