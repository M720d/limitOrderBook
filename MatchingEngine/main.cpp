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
// #include <format>
#include <cstdint>
#include "Orderbook.h"
#include "Usings.h"


/*
// what is enum class doing here? now whenever a object is call wrt to these classes then that object
will only have the option to choose from whatever is there in the enum class
*/

// enum class OrderType
// {
//     GoodTillCancel,
//     FillAndKill
//     // MarketOrder

//     /*
//     KEY TAKEAWAYS
//     Fill or Kill (FOK) orders require the entire order to be executed immediately, or else be canceled.
//     FOK orders combine all-or-none (AON) and immediate-or-cancel (IOC) order characteristics.
//     These orders are typically used by active traders for large stock quantities.
//     FOK aims to minimize price disruption by avoiding partial fills and quick cancellations.
//     While not common, FOK orders provide a way to ensure large trades happen quickly or not at all.
//     https://www.investopedia.com/terms/f/fok.asp
//     */
// };

// enum class Side
// {
//     Buy,
//     Sell
// };

// using Price = std::int32_t;
// using Quantity = std::uint32_t; // holds a 32 bit positive integer
// using OrderId = std::uint64_t;  // holds a 64 bit positive integer

/*
using Price = std::int32_t is similar to int x = 5 -> here x can only store integer values with Price = std::int32_t
we can use Price as a new data type (custom datatype)
when we think of orderbook it mainly consits of levels that shows quantity and price
*/

// struct LevelInfo
// {
//     Price price;
//     Quantity quantity;
// };

// using LevelInfos = std::vector<LevelInfo>;
// /*
// LevelInfos stores struct LevelInfo at levelInfos[0]
// LevelInfos becomes a new datatype as seen above
// Encapsulate the LevelInfos to represent the two sides of orderbook
// */

// class OrderbookLevelInfos
// {
// public:
//     /*
//     The constructor is invoked automatically when an object is created here - [:bids_{},asks_{}] are called member initializers
//     The constructor takes two parameters here bids and asks provided by the object upon creation
//     The constructor then takes the two given parameters and stores them inside the bids_ and asks_ which are private(hidden)
//     */

//     OrderbookLevelInfos(const LevelInfos &bids, const LevelInfos &asks) // constructor
//         : bids_{bids}, asks_{asks}
//     {
//     }

//     /*
//         Getter functions provide read-only access to internal data
//         by returning const references; outside code cannot modify bids_ or asks_ directly.
//         The getter returns a reference (not a copy) to the internal data, so you read the real bids/asks currently stored inside your object—but you cannot change them.
//         encapsulation at work

//         If an object is declared const, it can only call member functions marked const.
//         It cannot call non-const member functions.
//     */

//     // public api
//     const LevelInfos &GetBids() const { return bids_; } // This means: "This method won't change anything." // see file codeSnippet->referenceAndConst.cpp for more informaiton
//     const LevelInfos &GetAsks() const { return asks_; }

// private:
//     /*
//     stores a copy of bids and asks passed by the constructor
//     */
//     LevelInfos bids_;
//     LevelInfos asks_;
// };

// class Order
// {
// public:
//     Order(OrderType orderType, OrderId orderId, Side side, Price price, Quantity quantity)
//         : orderType_{orderType}, orderId_{orderId}, side_{side}, price_{price}, initialQuantity_{quantity}, remainingQuantity_{quantity}

//     {
//     }

//     // public api
//     OrderId GetOrderId() const { return orderId_; }
//     Side GetSide() const { return side_; }
//     Price GetPrice() const { return price_; }
//     OrderType GetOrderType() const { return orderType_; }
//     Quantity GetInitialQuantity() const { return initialQuantity_; }
//     Quantity GetRemainingQuantity() const { return remainingQuantity_; }
//     Quantity GetFilledQuantity() const { return GetInitialQuantity() - GetRemainingQuantity(); }
//     bool IsFilled() const { return (GetRemainingQuantity() == 0); }

//     // ending note 25 oct 2025 why not use the reference here(&)?
//     // -> we are not using the reference because the return type is only a int/double not a big return like an array/vector
//     // so we dont use & operator

//     // Fill function : fills the order and updates the remaining quantity to buy
//     void Fill(Quantity quantity)
//     {
//         if (quantity > GetRemainingQuantity())
//         {
//             // throw std::logic_error(std::format("Order ({}) cannot be filled for more than its remaining Quantity.", GetOrderId()));
//             throw std::logic_error("Order cannot be filled for more than its remaining Quantity.");

//         }
//         remainingQuantity_ -= quantity;
//     }

//     // bool IsFilled(){
//     //     return (remainingQuantity_==0);
//     // }

// private:
//     OrderType orderType_;
//     OrderId orderId_;
//     Side side_;
//     Price price_;
//     Quantity initialQuantity_;
//     Quantity remainingQuantity_;
// };

// /*
// we have our order class now because we are going to be storing a single order in multiple ds in our orderbook
// we want a refernce symantics that makes things easier
// check nestedDs.txt for visualization
// */
// using OrderPointer = std::shared_ptr<Order>;   // OrderPointer points to a order class object. Everywhere you see an OrderPointer, it's a smart pointer that points to the actual Order class object which holds all info about the order.
// using OrderPointers = std::list<OrderPointer>; // it is a collection of the OrderPointer

// class OrderModify
// {
// public:
//     OrderModify(OrderId orderId, Side side, Price price, Quantity quantity)
//         : orderId_{orderId}, side_{side}, price_{price}, quantity_{quantity}
//     {
//     }

//     OrderId GetOrderId() const { return orderId_; }
//     Side GetSide() const { return side_; }
//     Price GetPrice() const { return price_; }
//     Quantity GetQuantity() const { return quantity_; }

//     OrderPointer ToOrderPointer(OrderType type) const
//     {
//         return std::make_shared<Order>(type, GetOrderId(), GetSide(), GetPrice(), GetQuantity());
//         // make new order and return a smart pointer pointing to it.
//         // make_shared creates a smart pointer
//         // OrderPointer is designed to handle smart pointers
//     }

// private:
//     OrderId orderId_;
//     Side side_;
//     Price price_;
//     Quantity quantity_;
// };

// contains the trade info; what info does a trade have? -> orderId_, price_,quanitity_
// struct TradeInfo
// {
//     OrderId orderId_;
//     Price price_;
//     Quantity quantity_;
// };

// class Trade
// {
// public:
//     Trade(const TradeInfo &bidsTrade, const TradeInfo &asksTrade)
//         : bidsTrade_{bidsTrade}, asksTrade_{asksTrade}
//     {
//     }

//     const TradeInfo &GetBidsTrade() const { return bidsTrade_; }
//     const TradeInfo &GetAsksTrade() const { return asksTrade_; }

// private:
//     TradeInfo bidsTrade_;
//     TradeInfo asksTrade_;
// };

// // more than one trade more than one execution ; we want to return vector of trades one order and we can sweep along and match

// using Trades = std::vector<Trade>;

// class OrderBook
// {
// private:
//     // OrderEntry holds everything needed to manage a live order in the orderbook.
//     // - ptr_ is a smart pointer to the actual Order object (with all its details).
//     // - location_ is an iterator pointing to the exact position of this order in the bids or asks list at its price level.
//     // This allows instant access, update, or removal of any order by its ID via the orders_ map.
//     struct OrderEntry
//     {
//         OrderPointer ptr_{nullptr};
//         OrderPointers::iterator location_;
//     };

//     std::map<Price, OrderPointers, std::greater<Price>> bids_;
//     std::map<Price, OrderPointers, std::less<Price>> asks_;
//     std::unordered_map<OrderId, OrderEntry> orders_;
//     /*
//         // so this map has all the information needed to track this order;
//         it has a order id and corresponding to it has all the information related to order id
//         like a pointer to the order class object and its exact location in the bids/asks ddl
//         (exact location is obtained by using the ::iterator)
//     */

//     // can Match is being used for FOK order. We check if the order can be filled if it can be filled we push into the orderbook or else cancel it
//     bool canMatch(Side side, Price price) const
//     {

//         /*
//         its a limit buy order so this is the max price we can buy a stock at if the best ask is above our price we are not interested and will kill the order
//         but if the price is less than or equal to bestAsk we execute it.
//         */

//         if (side == Side::Buy)
//         {
//             if (asks_.empty())
//             { // no sellers
//                 return false;
//             }

//             const auto &[bestAsk, _] = *asks_.begin();

//             // - asks_ is a std::map where each entry is a pair: (Price, OrderPointers).
//             // - asks_.begin() gives an iterator to the lowest ask price (the "best ask").
//             // - Dereferencing that iterator (*) gets the actual pair: {best ask price, orders at that price}.
//             // - const auto& [bestAsk, _] unpacks the pair:
//             //      - bestAsk holds the lowest ask price in the book (the best available price to buy from).
//             //      - _ holds the list of orders at that price (unused here, so named underscore).
//             // This allows us to directly access the best ask price for matching logic.

//             // if (price>=bestAsk){
//             //     return true;
//             // }
//             // else{
//             //     false;
//             // }

//             return price >= bestAsk; // match condition
//         }

//         else if (side == Side::Sell)
//         {
//             /*
//             this is a limit sell so the price we gave is the last price we at which willing to sell.
//             if bidAsk>= sell price that means someone is buying our stock at a higher price than our price the trade will exectue
//             else fail (cancel)
//             */
//             if (bids_.empty())
//             { // no buyers
//                 return false;
//             }

//             const auto &[bestBid, _] = *bids_.begin();
//             // unpacking the bids_ data

//             return price <= bestBid; // match condition
//         }
//     }

//     Trades MatchOrders()
//     {
//         Trades trades;
//         trades.reserve(orders_.size());

//         while (true)
//         {

//             // empty list
//             if (bids_.empty() || asks_.empty())
//             {
//                 break;
//             }

//             // unpack : price, orderpointers(collection of all orderpointer -> orderpointer is a pointer to order class object)
//             // so bids/asks in unpacking will have the orderpointers which is a collection of orderpointer that points to the orderclass object
//              auto& [bidPrice, bids] = *bids_.begin();
//              auto& [askPrice, asks] = *asks_.begin();

//             // cannot match
//             if (bidPrice > askPrice)
//             {
//                 break;
//             }

//             while (bids_.size() && asks_.size())
//             {
//                 auto &bid = bids.front();
//                 auto &ask = asks.front();

//                 // get the quantity can can be filled
//                 Quantity quantity = std::min(bid->GetRemainingQuantity(), ask->GetRemainingQuantity());

//                 // update the quantities for that order
//                 bid->Fill(quantity);
//                 ask->Fill(quantity);

//                 // if the order is filled remove it from the bids;
//                 // bids has the orderPointers from unpacking
//                 if (bid->IsFilled())
//                 {
//                     // orders_.find(Price(bid->GetOrderId()));
//                     // order is filled move to next order in orderpointers stored in bids from unpacking
//                     bids.pop_front();
//                     // erase the order from orders once filled
//                     orders_.erase(bid->GetOrderId());
//                 }

//                 // if the order is filled remove it from the asks;
//                 // asks has the orderPointers from unpacking
//                 if (ask->IsFilled())
//                 {
//                     // order is filled move to next order in orderpointers stored in asks from unpacking
//                     asks.pop_front();
//                     // erase the order from orders once filled
//                     orders_.erase(ask->GetOrderId());
//                 }

//                 // if there are no more orderpointers for that bidprice remove it form  bids_  that is a map of prices and their order`
//                 if (bids.empty())
//                 {
//                     bids_.erase(bidPrice);
//                 }

//                 // if there are no more orderpointers for that bidprice remove it form  asks_ that is a map of prices and their order`
//                 if (asks.empty())
//                 {
//                     asks_.erase(askPrice);
//                 }

//                 // ISSUE IF THE FOK IS NOT FILLED IN THIS LOOP ALL PARTIAL TRADES WILL BE MARKED AS BOOKED BUT IN FACT THEY WILL BE CANCELLED SINCE ITS A FOK; SEE HOW WE HANDLE THAT?->ANSWERED IN WHEN WE CREATE A ORDER
//                 //  keep track of all the trades
//                 //  we are matching so the person is buying from a seller, this mean the is buying at from the seller at askPrice
//                 trades.push_back(Trade{
//                     TradeInfo{bid->GetOrderId(), bid->GetPrice(), quantity},
//                     TradeInfo{ask->GetOrderId(), ask->GetPrice(), quantity}});
//             }
//         }

//         if (!bids_.empty())
//         {
//             const auto& [_, bids] = *bids_.begin();
//             auto &order = bids.front();
//             auto orderType = order->GetOrderType();
//             if (orderType == OrderType::FillAndKill)
//             {
//                 CancelOrder(order->GetOrderId());
//             }
//         }

//         if (!asks_.empty())
//         {
//             const auto& [_, asks] = *asks_.begin();
//             auto &order = asks.front();
//             auto orderType = order->GetOrderType();
//             if (orderType == OrderType::FillAndKill)
//             {
//                 CancelOrder(order->GetOrderId());
//             }
//         }
//         return trades;
//     }

// public:
//     Trades AddOrder(OrderPointer order)
//     {
//         // Cannot add order with same OrderID; duplicate order found
//         if (orders_.find(order->GetOrderId()) != orders_.end())
//         {
//             return {};
//         }

//         /*
//         -> Answer to the some comment above related to FOK order
//         BEFORE WE MAKE AN ORDER OF FOK WE CHECK IF IT CAN BE FULLFILLLED ; we check that by using canMatch Order
//         */
//         if (order->GetOrderType() == OrderType::FillAndKill && !canMatch(order->GetSide(), order->GetPrice()))
//         {
//             // if order cannot be matched that is it cannot be filled then it must be cancelled
//             return {};
//         }

//         OrderPointers::iterator iterator;

//         if (order->GetSide() == Side::Buy)
//         {
//             // this will create a bid level if 1 doesnt exists
//             auto &orders = bids_[order->GetPrice()];
//             orders.push_back(order);
//             // std::next(it, n) moves the iterator it forward by n steps.
//             iterator = std::next(orders.begin(), orders.size() - 1);
//         }

//         else
//         {
//             auto &orders = asks_[order->GetPrice()];
//             orders.push_back(order);
//             iterator = std ::next(orders.begin(), orders.size() - 1);
//         }
//         // keeps track of the order id with its exact location
//         orders_.insert({order->GetOrderId(), OrderEntry{order, iterator}});

//         return MatchOrders();
//     }

//     void CancelOrder(OrderId OrderId)
//     {
       

//         // order not found
//         if (orders_.find(OrderId) == orders_.end())
//         {
//             return;
//         }

//         // order filled partially in GoodTillCancel then what?
//         //  close the remaining amount of open order?
//         const auto [orderId, orderDetails] = orders_.at(OrderId);
//         orders_.erase(OrderId);

       

//         if (orderId->GetSide() == Side::Buy)
//         {
//             // get the respective order price for the given orderID
//             auto price = orderId->GetPrice();
//             // get all the active bids for that price
//             auto &ordersForThatPrice = bids_.at(price);
//             // pass the order details to remove it from the list
//             ordersForThatPrice.erase(orderDetails);

//             // if no more orders for that price then it cannot stay in bids_
//             //  cannot store prices that have no order

//             if (ordersForThatPrice.empty())
//             {
//                 bids_.erase(price);
//             }
//         }

//         else
//         {
//             // get price for that order
//             auto price = orderId->GetPrice();
//             // get all active orders for that given price
//             auto &ordersForThatPrice = asks_.at(price);
//             // now delete the order with given order details
//             ordersForThatPrice.erase(orderDetails);

//             // if no more orders for that price then it cannot stay in asks_
//             //  cannot store prices that have no order

//             if (ordersForThatPrice.empty())
//             {
//                 asks_.erase(price);
//             }
//         }
//     }

//     Trades MatchOrder(OrderModify order)
//     {
//         // order here is direct object not "POINTER TO OBJECT USE (.) TO ACCESS MEMEBER FUNC (->) WONT WORK"

//         /*
//         ======================================================================================================
//         Another Valid logic but not that safe
//         key Difference : Simpler, but more trust is placed on the passed-in pointer: may not double-check types.

//         Slightly more streamlined, but less type-protective.
//         My method

//         better technique :
//         Safer if the new order type and side should exactly match the existing order.

//         More flexibility: can change the OrderType if needed, always using the current stored type.
//         ======================================================================================================

//                 Trades MatchOrder(OrderPointer order)

//                 //get ordreId
//                 auto const&orderId = order->GetOrderId();

//                 // if order not present cannot modify it :)
//                 if(orders_.find(orderId)==orders_.end()){
//                     return {};
//                 }

//                 // modify logic : so when you modify your order its like you cancel your existing order and then create a new one
//                 // so i am looking at the problem like this and following it


//                 // cancel the order with orderId
//                 CancelOrder(orderId);

//                 return AddOrder(order);
//                 ======================================================================================================
//         */

//         // if order not present cannot modify it :)
//         // get ordreId
//         auto const &orderId = order.GetOrderId();
//         if (orders_.find(orderId) == orders_.end())
//         {
//             return {};
//         }

//         const auto &[existingOrder, _] = orders_.at(order.GetOrderId());
//         CancelOrder(order.GetOrderId());
//         // since AddOrder takes a pointer and out ModifyOrder object is a direct object and not a pointer to the object
//         // we have to first make a pointer to the object using the member func of ModifyOrder class and pass it to AddOrder
//         return AddOrder(order.ToOrderPointer(existingOrder->GetOrderType()));
//     }

//     std ::size_t Size() const { return orders_.size(); }

//     OrderbookLevelInfos GetOrderBookInfos() const
//     {
//         LevelInfos bidInfos, askInfos;
//         bidInfos.reserve(orders_.size());
//         askInfos.reserve(orders_.size());

//         auto CreateOrderLevelInfos = [](Price price, const OrderPointers &orders)
//         {
//             return LevelInfo{price, std::accumulate(orders.begin(), orders.end(), (Quantity)0,
//                                                     [](Quantity runningSum, const OrderPointer &order)
//                                                     {
//                                                         return runningSum + order->GetRemainingQuantity();
//                                                     })};
//         };

//         for (const auto &[price, orders] : bids_)
//         {
//             bidInfos.push_back(CreateOrderLevelInfos(price, orders));
//         }

//         for (const auto &[price, orders] : asks_)
//         {
//             askInfos.push_back(CreateOrderLevelInfos(price, orders));
//         }

//         return OrderbookLevelInfos{bidInfos, askInfos};
//     }
// };

int main()
{
    OrderBook orderbook;
    OrderBook orderbook1;
    const OrderId OrderId = 1;
    orderbook.AddOrder(std::make_shared<Order>(OrderType::GoodTillCancel, OrderId, Side::Buy, 100, 10));

    std::cout << orderbook.Size() << std::endl; // 1


    const uint64_t OrderId1 = 2;
    orderbook.AddOrder(std::make_shared<Order>(OrderType::GoodTillCancel, OrderId1, Side::Sell, 1000, 10));

    std::cout << orderbook.Size() << std::endl; // 2

    orderbook.CancelOrder(OrderId);
    std::cout << orderbook.Size() << std::endl; // 1








    

    return 0;
}

/*
FIFO
clob
written in such a manner new orders could be added with simplicity
code scalable for concurrency
*/