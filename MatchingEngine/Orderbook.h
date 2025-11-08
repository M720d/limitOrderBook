#pragma once

#include <map>
#include <unordered_map>
#include <thread>
#include <condition_variable>
#include <mutex>

#include "Usings.h"
#include "Order.h"
#include "OrderModify.h"
#include "OrderbookLevelInfos.h"
#include "Trade.h"

class OrderBook
{
private:
    // OrderEntry holds everything needed to manage a live order in the orderbook.
    // - ptr_ is a smart pointer to the actual Order object (with all its details).
    // - location_ is an iterator pointing to the exact position of this order in the bids or asks list at its price level.
    // This allows instant access, update, or removal of any order by its ID via the orders_ map.
    struct OrderEntry
    {
        OrderPointer ptr_{nullptr};
        OrderPointers::iterator location_;
    };

    std::map<Price, OrderPointers, std::greater<Price>> bids_;
    std::map<Price, OrderPointers, std::less<Price>> asks_;
    std::unordered_map<OrderId, OrderEntry> orders_;
    /*
        // so this map has all the information needed to track this order;
        it has a order id and corresponding to it has all the information related to order id
        like a pointer to the order class object and its exact location in the bids/asks ddl
        (exact location is obtained by using the ::iterator)
    */

    // can Match is being used for FOK order. We check if the order can be filled if it can be filled we push into the orderbook or else cancel it
    bool canMatch(Side side, Price price) const;

    Trades MatchOrders();
  
public:

    // Orderbook();
    
    Trades AddOrder(OrderPointer order);

    void CancelOrder(OrderId OrderId);
  
    Trades ModifyOrder(OrderModify order);
 
    std::size_t Size() const;

    OrderbookLevelInfos GetOrderInfos() const;

};
