#include <iostream>
#include <vector>
#include <cstdint>
using Price = std::int32_t;
using Quantity = std::uint32_t;

struct LevelInfo {
    Price price;
    Quantity quantity;
};

using LevelInfos = std::vector<LevelInfo>;

class OrderbookLevelInfos {
public:
    OrderbookLevelInfos(const LevelInfos& bids, const LevelInfos& asks)
        : bids_{bids}, asks_{asks} {} // {} represents emppty code

    const LevelInfos& GetBids() const { return bids_; }
    const LevelInfos& GetAsks() const { return asks_; }
private:
    LevelInfos bids_;
    LevelInfos asks_;
};

int main() {
    LevelInfo bid1{100, 5}; //  LevelInfo is a struct
    LevelInfo bid2{99, 3};
    LevelInfo ask1{101, 2};
    LevelInfo ask2{102, 4};
    LevelInfos bids{bid1, bid2}; // LevelInfos = std::vector<LevelInfo>; vector of LevelInfo and bid1 bid2 are of type LevelInfo (LevelInfo is a struct)
    // so inshort this a vector of structures 
    LevelInfos asks{ask1, ask2};

    OrderbookLevelInfos book(bids, asks);// the object take two paraments for its creation and a constructor is called 

    std::cout << "BIDS:\n";
    for (const auto& lvl : book.GetBids()) {
        std::cout << "  price = " << lvl.price << ", quantity = " << lvl.quantity << '\n';
    }
    std::cout << "ASKS:\n";
    for (const auto& lvl : book.GetAsks()) {
        std::cout << "  price = " << lvl.price << ", quantity = " << lvl.quantity << '\n';
    }
    return 0;
}
