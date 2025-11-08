#include "Orderbook.h"

#include <numeric>
#include <stdexcept>
#include <chrono>
#include <ctime>

bool OrderBook::canMatch(Side side, Price price) const
{

    /*
    its a limit buy order so this is the max price we can buy a stock at if the best ask is above our price we are not interested and will kill the order
    but if the price is less than or equal to bestAsk we execute it.
    */

    if (side == Side::Buy)
    {
        if (asks_.empty())
        { // no sellers
            return false;
        }

        const auto &[bestAsk, _] = *asks_.begin();

        // - asks_ is a std::map where each entry is a pair: (Price, OrderPointers).
        // - asks_.begin() gives an iterator to the lowest ask price (the "best ask").
        // - Dereferencing that iterator (*) gets the actual pair: {best ask price, orders at that price}.
        // - const auto& [bestAsk, _] unpacks the pair:
        //      - bestAsk holds the lowest ask price in the book (the best available price to buy from).
        //      - _ holds the list of orders at that price (unused here, so named underscore).
        // This allows us to directly access the best ask price for matching logic.

        // if (price>=bestAsk){
        //     return true;
        // }
        // else{
        //     false;
        // }

        return price >= bestAsk; // match condition
    }

    else if (side == Side::Sell)
    {
        /*
        this is a limit sell so the price we gave is the last price we at which willing to sell.
        if bidAsk>= sell price that means someone is buying our stock at a higher price than our price the trade will exectue
        else fail (cancel)
        */
        if (bids_.empty())
        { // no buyers
            return false;
        }

        const auto &[bestBid, _] = *bids_.begin();
        // unpacking the bids_ data

        return price <= bestBid; // match condition
    }

    return false;
}

Trades OrderBook::MatchOrders()
{

    Trades trades;
    trades.reserve(orders_.size());

    while (true)
    {

        // empty list
        if (bids_.empty() || asks_.empty())
        {
            break;
        }

        // unpack : price, orderpointers(collection of all orderpointer -> orderpointer is a pointer to order class object)
        // so bids/asks in unpacking will have the orderpointers which is a collection of orderpointer that points to the orderclass object
        auto &[bidPrice, bids] = *bids_.begin();
        auto &[askPrice, asks] = *asks_.begin();

        // cannot match
        if (bidPrice > askPrice)
        {
            break;
        }

        while (bids_.size() && asks_.size())
        {
            auto &bid = bids.front();
            auto &ask = asks.front();

            // get the quantity can can be filled
            Quantity quantity = std::min(bid->GetRemainingQuantity(), ask->GetRemainingQuantity());

            // update the quantities for that order
            bid->Fill(quantity);
            ask->Fill(quantity);

            // if the order is filled remove it from the bids;
            // bids has the orderPointers from unpacking
            if (bid->IsFilled())
            {
                // orders_.find(Price(bid->GetOrderId()));
                // order is filled move to next order in orderpointers stored in bids from unpacking
                bids.pop_front();
                // erase the order from orders once filled
                orders_.erase(bid->GetOrderId());
            }

            // if the order is filled remove it from the asks;
            // asks has the orderPointers from unpacking
            if (ask->IsFilled())
            {
                // order is filled move to next order in orderpointers stored in asks from unpacking
                asks.pop_front();
                // erase the order from orders once filled
                orders_.erase(ask->GetOrderId());
            }

            // if there are no more orderpointers for that bidprice remove it form  bids_  that is a map of prices and their order`
            if (bids.empty())
            {
                bids_.erase(bidPrice);
            }

            // if there are no more orderpointers for that bidprice remove it form  asks_ that is a map of prices and their order`
            if (asks.empty())
            {
                asks_.erase(askPrice);
            }

            // ISSUE IF THE FOK IS NOT FILLED IN THIS LOOP ALL PARTIAL TRADES WILL BE MARKED AS BOOKED BUT IN FACT THEY WILL BE CANCELLED SINCE ITS A FOK; SEE HOW WE HANDLE THAT?->ANSWERED IN WHEN WE CREATE A ORDER
            //  keep track of all the trades
            //  we are matching so the person is buying from a seller, this mean the is buying at from the seller at askPrice
            trades.push_back(Trade{
                TradeInfo{bid->GetOrderId(), bid->GetPrice(), quantity},
                TradeInfo{ask->GetOrderId(), ask->GetPrice(), quantity}});
        }
    }

    if (!bids_.empty())
    {
        const auto &[_, bids] = *bids_.begin();
        auto &order = bids.front();
        auto orderType = order->GetOrderType();
        if (orderType == OrderType::FillAndKill)
        {
            CancelOrder(order->GetOrderId());
        }
    }

    if (!asks_.empty())
    {
        const auto &[_, asks] = *asks_.begin();
        auto &order = asks.front();
        auto orderType = order->GetOrderType();
        if (orderType == OrderType::FillAndKill)
        {
            CancelOrder(order->GetOrderId());
        }
    }
    return trades;
}

Trades OrderBook::AddOrder(OrderPointer order)
{
    // Cannot add order with same OrderID; duplicate order found
    if (orders_.find(order->GetOrderId()) != orders_.end())
    {
        return {};
    }

    /*
    -> Answer to the some comment above related to FOK order
    BEFORE WE MAKE AN ORDER OF FOK WE CHECK IF IT CAN BE FULLFILLLED ; we check that by using canMatch Order
    */
    if (order->GetOrderType() == OrderType::FillAndKill && !canMatch(order->GetSide(), order->GetPrice()))
    {
        // if order cannot be matched that is it cannot be filled then it must be cancelled
        return {};
    }

    OrderPointers::iterator iterator;

    if (order->GetSide() == Side::Buy)
    {
        // this will create a bid level if 1 doesnt exists
        auto &orders = bids_[order->GetPrice()];
        orders.push_back(order);
        // std::next(it, n) moves the iterator it forward by n steps.
        iterator = std::next(orders.begin(), orders.size() - 1);
    }

    else
    {
        auto &orders = asks_[order->GetPrice()];
        orders.push_back(order);
        iterator = std ::next(orders.begin(), orders.size() - 1);
    }
    // keeps track of the order id with its exact location
    orders_.insert({order->GetOrderId(), OrderEntry{order, iterator}});

    return MatchOrders();
}

void OrderBook ::CancelOrder(OrderId orderId)
{

    // order not found
    if (orders_.find(orderId) == orders_.end())
    {
        return;
    }

    // order filled partially in GoodTillCancel then what?
    //  close the remaining amount of open order?
    const auto [order_Id, orderDetails] = orders_.at(orderId);
    orders_.erase(orderId);

    if (order_Id->GetSide() == Side::Buy)
    {
        // get the respective order price for the given orderID
        auto price = order_Id->GetPrice();
        // get all the active bids for that price
        auto &ordersForThatPrice = bids_.at(price);
        // pass the order details to remove it from the list
        ordersForThatPrice.erase(orderDetails);

        // if no more orders for that price then it cannot stay in bids_
        //  cannot store prices that have no order

        if (ordersForThatPrice.empty())
        {
            bids_.erase(price);
        }
    }

    else
    {
        // get price for that order
        auto price = order_Id->GetPrice();
        // get all active orders for that given price
        auto &ordersForThatPrice = asks_.at(price);
        // now delete the order with given order details
        ordersForThatPrice.erase(orderDetails);

        // if no more orders for that price then it cannot stay in asks_
        //  cannot store prices that have no order

        if (ordersForThatPrice.empty())
        {
            asks_.erase(price);
        }
    }
}

Trades OrderBook::ModifyOrder(OrderModify order)
{
    // order here is direct object not "POINTER TO OBJECT USE (.) TO ACCESS MEMEBER FUNC (->) WONT WORK"

    /*
    ======================================================================================================
    Another Valid logic but not that safe
    key Difference : Simpler, but more trust is placed on the passed-in pointer: may not double-check types.

    Slightly more streamlined, but less type-protective.
    My method

    better technique :
    Safer if the new order type and side should exactly match the existing order.

    More flexibility: can change the OrderType if needed, always using the current stored type.
    ======================================================================================================

            Trades MatchOrder(OrderPointer order)

            //get ordreId
            auto const&orderId = order->GetOrderId();

            // if order not present cannot modify it :)
            if(orders_.find(orderId)==orders_.end()){
                return {};
            }

            // modify logic : so when you modify your order its like you cancel your existing order and then create a new one
            // so i am looking at the problem like this and following it


            // cancel the order with orderId
            CancelOrder(orderId);

            return AddOrder(order);
            ======================================================================================================
    */

    // if order not present cannot modify it :)
    // get ordreId
    auto const &orderId = order.GetOrderId();
    if (orders_.find(orderId) == orders_.end())
    {
        return {};
    }

    const auto &[existingOrder, _] = orders_.at(order.GetOrderId());
    CancelOrder(order.GetOrderId());
    // since AddOrder takes a pointer and out ModifyOrder object is a direct object and not a pointer to the object
    // we have to first make a pointer to the object using the member func of ModifyOrder class and pass it to AddOrder
    return AddOrder(order.ToOrderPointer(existingOrder->GetOrderType()));
}

std::size_t OrderBook::Size() const
{
    // std::scoped_lock ordersLock{ ordersMutex_ };
    return orders_.size();
}

OrderbookLevelInfos OrderBook::GetOrderInfos() const
{
    LevelInfos bidInfos, askInfos;
    bidInfos.reserve(orders_.size());
    askInfos.reserve(orders_.size());

    auto CreateOrderLevelInfos = [](Price price, const OrderPointers &orders)
    {
        return LevelInfo{price, std::accumulate(orders.begin(), orders.end(), (Quantity)0,
                                                [](Quantity runningSum, const OrderPointer &order)
                                                {
                                                    return runningSum + order->GetRemainingQuantity();
                                                })};
    };

    for (const auto &[price, orders] : bids_)
    {
        bidInfos.push_back(CreateOrderLevelInfos(price, orders));
    }

    for (const auto &[price, orders] : asks_)
    {
        askInfos.push_back(CreateOrderLevelInfos(price, orders));
    }

    return OrderbookLevelInfos{bidInfos, askInfos};
}
