# Limit Order Book — Electronic Trading Engine

A high-performance, single-threaded limit order book engine written in C++20, designed for low-latency electronic and automated trading systems. Implements the core matching logic used in modern exchanges: price-time priority (FIFO), O(1) best bid/offer access, and real-time trade event generation. Supports live order ingestion over TCP.

---

## Architecture

```
                ┌────────────────────────────────────┐
  TCP Client    │           TCP Server               │
  (netcat /  ──▶│  Parse command → OrderBook::Add    │
   algo bot)    │             │                      │
                └─────────────┼──────────────────────┘
                              │
                ┌─────────────▼──────────────────────┐
                │           OrderBook                 │
                │                                     │
                │  bids_  map<Price, OrderPointers>   │
                │         (sorted high → low)         │
                │                                     │
                │  asks_  map<Price, OrderPointers>   │
                │         (sorted low → high)         │
                │                                     │
                │  orders_ unordered_map<Id, Entry>   │
                │          (O(1) lookup by order ID)  │
                └─────────────┬──────────────────────┘
                              │
                ┌─────────────▼──────────────────────┐
                │         MatchOrders()               │
                │  Price-time priority matching       │
                │  Returns vector<Trade> on fill      │
                └────────────────────────────────────┘
```

---

## Features

| Feature | Detail |
|---|---|
| Matching algorithm | Price-time priority (FIFO within price level) |
| Best bid/offer access | O(1) via `std::map::begin()` |
| Order cancellation | O(1) via indexed lookup (`unordered_map` + stored iterator) |
| Order insertion | O(log n) via `std::map` |
| Order types | Good Till Cancel (GTC), Fill and Kill (FAK) |
| Order operations | Add, Cancel, Modify |
| Live ingestion | TCP server on port 9001 (plain-text protocol) |
| Trade events | Returned on every match — bid/ask ID, price, quantity |

---

## Performance

Benchmarked on Apple M-series, compiled with `-O2`:

| Scenario | Throughput |
|---|---|
| Matching hot path (crossing orders) | **~3.1M orders/sec** |
| Resting book (no-match, book accumulation) | ~4K orders/sec |

The crossing scenario reflects real-world exchange traffic — aggressive orders immediately match resting liquidity and exit the book. The resting scenario is bottlenecked by `std::list` heap allocation and `shared_ptr` reference counting (see roadmap below).

Run the benchmark yourself:
```bash
make benchmark
./benchmark
```

---

## Build

Requires: `g++` with C++20 support (Clang 14+ on macOS, GCC 12+ on Linux).

```bash
cd MatchingEngine
make          # builds: orderbook, benchmark, server
make clean    # removes binaries
```

---

## Usage

### Demo (main.cpp)
```bash
./orderbook
```
Runs a hardcoded sequence of add/cancel operations and prints book size.

### Benchmark
```bash
./benchmark
```
Runs 200K orders across two scenarios and prints throughput.

### TCP Server (live order feed)
```bash
./server          # listens on port 9001 (default)
./server 9002     # custom port
```

Connect with netcat:
```bash
nc localhost 9001
```

**Protocol — plain text, newline-delimited:**

| Command | Format | Example |
|---|---|---|
| Add order | `ADD <GTC\|FAK> <BUY\|SELL> <price> <qty> <id>` | `ADD GTC BUY 100 10 1` |
| Cancel | `CANCEL <order_id>` | `CANCEL 1` |
| Modify | `MODIFY <order_id> <BUY\|SELL> <price> <qty>` | `MODIFY 1 BUY 101 5` |
| Quit | `QUIT` | `QUIT` |

**Example session:**
```
ADD GTC SELL 100 10 1
OK order resting in book

ADD GTC BUY 101 10 2
TRADE bid=2@101x10 ask=1@100x10

ADD GTC BUY 99 5 3
OK order resting in book

CANCEL 3
OK order cancelled
```

---

## Roadmap / Performance Improvements

### 1. Replace `std::list` with a memory pool
**Impact: high — fixes the resting scenario bottleneck**

`std::list` allocates one heap node per order, scattered across memory. A slab allocator or `std::pmr::list` with a monotonic buffer resource eliminates per-order allocation and improves cache locality dramatically.

### 2. Replace `shared_ptr` with intrusive reference counting or raw pointers
**Impact: high**

Every `AddOrder` call triggers atomic ref-count increments across multiple containers. Since the `OrderBook` owns all order lifetimes, a simple arena allocator + raw pointer would remove this overhead entirely.

### 3. Lock-free multi-threaded gateway
**Impact: medium**

The current architecture is single-threaded by design (no locks needed, no false sharing). To scale to multiple TCP clients, an SPSC (single-producer single-consumer) ring buffer between the network thread and the matching thread preserves single-threaded matching while handling concurrent ingestion.

### 4. Level 3 public API
**Impact: medium**

Internally, every individual order is tracked (`orders_` map). Exposing a proper L3 feed — streaming order-level add/cancel/modify events — would make the engine suitable as a market data source for backtesting or strategy simulation.

### 5. Binary wire protocol
**Impact: medium**

The current TCP protocol is plain text (easy to debug). For production, a fixed-width binary frame (e.g., matching FIX/FAST or a custom 32-byte struct) eliminates parsing overhead and cuts latency to the wire speed limit.

### 6. Market orders
**Impact: low complexity, high utility**

Market orders execute immediately at the best available price regardless of limit. Implementation: skip the price check in `canMatch`, walk the book until filled or exhausted.

---

## Project Structure

```
MatchingEngine/
├── Orderbook.h / Orderbook.cpp   # Core matching engine
├── Order.h                        # Order model
├── OrderModify.h                  # Modify request model
├── OrderType.h                    # GTC, FAK enums
├── Side.h                         # Buy / Sell enum
├── Trade.h / TradeInfo.h          # Trade event model
├── LevelInfo.h / OrderbookLevelInfos.h  # L2 depth snapshot
├── Usings.h / Constants.h         # Type aliases
├── TCPServer.h / TCPServer.cpp    # TCP order gateway
├── server_main.cpp                # TCP server entry point
├── main.cpp                       # Demo / manual testing
├── benchmark.cpp                  # Throughput benchmark
└── Makefile
```
