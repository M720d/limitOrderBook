#include <iostream>
#include <chrono>
#include <vector>
#include <memory>
#include <numeric>

#include "Orderbook.h"
#include "Usings.h"

// Pre-generates N orders and times how fast AddOrder() processes them.
// Two scenarios:
//   1. No-match (resting orders): all buys at price 99, no sellers -> book grows
//   2. Full-match (crossing orders): alternating buy@101 / sell@100 -> book stays empty

static double run_scenario(const std::string& label,
                            const std::vector<OrderPointer>& orders)
{
    OrderBook book;

    auto start = std::chrono::high_resolution_clock::now();

    for (const auto& o : orders)
        book.AddOrder(o);

    auto end = std::chrono::high_resolution_clock::now();

    double elapsed_sec = std::chrono::duration<double>(end - start).count();
    double ops_per_sec = orders.size() / elapsed_sec;

    std::cout << "[" << label << "]\n"
              << "  Orders processed : " << orders.size() << "\n"
              << "  Elapsed          : " << elapsed_sec * 1000.0 << " ms\n"
              << "  Throughput       : " << static_cast<long long>(ops_per_sec) << " orders/sec\n\n";

    return ops_per_sec;
}

int main()
{
    constexpr int N = 200'000;  // run 200K so the average is stable

    // --- Scenario 1: resting orders (no matches) ---
    {
        std::vector<OrderPointer> orders;
        orders.reserve(N);
        for (int i = 0; i < N; ++i)
        {
            // Spread across 10 price levels so the book has some depth
            Price price = 100 - (i % 10);
            orders.push_back(std::make_shared<Order>(
                OrderType::GoodTillCancel,
                static_cast<OrderId>(i + 1),
                Side::Buy,
                price,
                10));
        }
        run_scenario("Resting (no-match) — buy side only", orders);
    }

    // --- Scenario 2: crossing orders (full match every other order) ---
    {
        std::vector<OrderPointer> orders;
        orders.reserve(N);
        for (int i = 0; i < N; ++i)
        {
            // Odd orders: buy at 101 (aggressive, will match the resting sell at 100)
            // Even orders: sell at 100 (resting)
            if (i % 2 == 0)
            {
                orders.push_back(std::make_shared<Order>(
                    OrderType::GoodTillCancel,
                    static_cast<OrderId>(i + 1),
                    Side::Sell,
                    100,
                    10));
            }
            else
            {
                orders.push_back(std::make_shared<Order>(
                    OrderType::GoodTillCancel,
                    static_cast<OrderId>(i + 1),
                    Side::Buy,
                    101,
                    10));
            }
        }
        run_scenario("Crossing (full-match) — alternating buy@101/sell@100", orders);
    }

    return 0;
}
