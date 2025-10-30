#include <iostream>
#include <map>
#include <set>
#include <list>
#include <cmath>
#include <ctime>
#include <deque>
#include <queue>
#include <stack>
#include <limits>
#include <string>
#include <vector>
#include <numeric>
#include <iostream>
#include <algorithm>
#include <unordered_map>
#include <memory>
#include <variant>
#include <optional>
#include <tuple>
#include <format>

/*
// what is enum class doing here? now whenever a object is call wrt to these classes then that object
will only have the option to choose from whatever is there in the enum class
*/

enum class OrderType
{
    GoodTillCancel,
    FillAndKill
};

enum class Side
{
    Buy,
    Sell
};

using Price = std::int32_t;
using Quantity = std::uint32_t; // holds a 32 bit positive integer
using OrderId = std::uint64_t;  // holds a 64 bit positive integer

/*
using Price = std::int32_t is similar to int x = 5 -> here x can only store integer values with Price = std::int32_t
we can use Price as a new data type (custom datatype)
when we think of orderbook it mainly consits of levels that shows quantity and price
*/

struct LevelInfo
{
    Price price;
    Quantity quantity;
};

using LevelInfos = std::vector<LevelInfo>;
/*
LevelInfos stores struct LevelInfo at levelInfos[0]
LevelInfos becomes a new datatype as seen above
Encapsulate the LevelInfos to represent the two sides of orderbook
*/

class OrderbookLevelInfos
{
public:
    /*
    The constructor is invoked automatically when an object is created here - [:bids_{},asks_{}] are called member initializers
    The constructor takes two parameters here bids and asks provided by the object upon creation
    The constructor then takes the two given parameters and stores them inside the bids_ and asks_ which are private(hidden)
    */

    OrderbookLevelInfos(const LevelInfos &bids, const LevelInfos &asks) // constructor
        : bids_{bids}, asks_{asks}
    {
    }

    /*
        Getter functions provide read-only access to internal data
        by returning const references; outside code cannot modify bids_ or asks_ directly.
        The getter returns a reference (not a copy) to the internal data, so you read the real bids/asks currently stored inside your object—but you cannot change them.
        encapsulation at work

        If an object is declared const, it can only call member functions marked const.
        It cannot call non-const member functions.
    */

    // public api
    const LevelInfos &GetBids() const { return bids_; } // This means: "This method won't change anything." // see file codeSnippet->referenceAndConst.cpp for more informaiton
    const LevelInfos &GetAsks() const { return asks_; }

private:
    /*
    stores a copy of bids and asks passed by the constructor
    */
    LevelInfos bids_;
    LevelInfos asks_;
};

class Order
{
public:
    Order(OrderType orderType, OrderId orderId, Side side, Price price, Quantity quantity)
        : orderType_{orderType}, orderId_{orderId}, side_{side}, price_{price}, initialQuantity_{quantity}, remainingQuantity_{quantity}

    {
    }

    // public api
    OrderId GetOrderId() const { return orderId_; }
    Side GetSide() const { return side_; }
    Price GetPrice() const { return price_; }
    Quantity GetInitialQuantity() const { return initialQuantity_; }
    Quantity GetRemainingQuantity() const { return remainingQuantity_; }
    Quantity GetFilledQuantity() const { return GetInitialQuantity() - GetRemainingQuantity(); }

    // ending note 25 oct 2025 why not use the reference here(&)?
    // -> we are not using the reference because the return type is only a int/double not a big return like an array/vector
    // so we dont use & operator

    // Fill function : fills the order and updates the remaining quantity to buy
    void Fill(Quantity quantity)
    {
        if (quantity > GetRemainingQuantity())
        {
            throw std::logic_error(std::format("Order ({}) cannot be filled for more than its remaining Quantity.", GetOrderId()));
        }
        remainingQuantity_ -= quantity;
    }

private:
    OrderType orderType_;
    OrderId orderId_;
    Side side_;
    Price price_;
    Quantity initialQuantity_;
    Quantity remainingQuantity_;
};

/*
we have our order class now because we are going to be storing a single order in multiple ds in our orderbook
we want a refernce symantics that makes things easier
check nestedDs.txt for visualization
*/
using OrderPointer = std::shared_ptr<Order>; // order can go in any list bids or asks
using OrderPointers = std::list<OrderPointer>;

class OrderModify
{
public:
    OrderModify(OrderId orderId, Side side, Price price, Quantity quantity)
        : orderId_{orderId}, side_{side}, price_{price}, quantity_{quantity}
    {
    }

    OrderId GetOrderId() const { return orderId_; }
    Side GetSide() const { return side_; }
    Price GetPrice() const { return price_; }
    Quantity GetQuantity() const { return quantity_; }

    OrderPointer ToOrderPointer(OrderType type) const
    {
        return std::make_shared<Order>(type, GetOrderId(), GetSide(), GetPrice(), GetQuantity());
        // make new order and return a smart pointer pointing to it.
        // make_shared creates a smart pointer
        // OrderPointer is designed to handle smart pointers
    }

private:
    OrderId orderId_;
    Side side_;
    Price price_;
    Quantity quantity_;
};

// contains the trade info; what info does a trade have? -> orderId_, price_,quanitity_
struct TradeInfo
{
    OrderId orderId_;
    Price price_;
    Quantity quantity_;
};

class Trade
{
public:
    Trade(const TradeInfo &bidsTrade, const TradeInfo &asksTrade)
        : bidsTrade_{bidsTrade}, asksTrade_{asksTrade}
    {
    }

    const TradeInfo &GetBidsTrade() const { return bidsTrade_; }
    const TradeInfo &GetAsksTrade() const { return asksTrade_; }

private:
    TradeInfo bidsTrade_;
    TradeInfo asksTrade_;
};

// more than one trade more than one execution ; we want to return vector of trades one order and we can sweep along and match

using Trades = std::vector<Trade>;

class OrderBook
{
private:
    struct OrderEntry
    {
        OrderPointer ptr_{nullptr};
        OrderPointers::iterator location_;
    };

    std::map<Price,OrderPointers, std::greater<Price>> bids_;
    std::map<Price,OrderPointers, std::less<Price>> asks_;
    std::unordered_map<OrderId,OrderEntry> orders_;

    

};

int main()
{

    return 0;
}