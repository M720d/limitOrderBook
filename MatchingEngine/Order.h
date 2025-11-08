#pragma once

#include <list>
#include <exception>
#include <format>

#include "OrderType.h"
#include "Side.h"
#include "Usings.h"
#include "Constants.h"
#include <stdexcept>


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
    OrderType GetOrderType() const { return orderType_; }
    Quantity GetInitialQuantity() const { return initialQuantity_; }
    Quantity GetRemainingQuantity() const { return remainingQuantity_; }
    Quantity GetFilledQuantity() const { return GetInitialQuantity() - GetRemainingQuantity(); }
    bool IsFilled() const { return (GetRemainingQuantity() == 0); }

    // ending note 25 oct 2025 why not use the reference here(&)?
    // -> we are not using the reference because the return type is only a int/double not a big return like an array/vector
    // so we dont use & operator

    // Fill function : fills the order and updates the remaining quantity to buy
    void Fill(Quantity quantity)
    {
        if (quantity > GetRemainingQuantity())
        {
            // throw std::logic_error(std::format("Order ({}) cannot be filled for more than its remaining Quantity.", GetOrderId()));
            throw std::logic_error("Order cannot be filled for more than its remaining Quantity.");

        }
        remainingQuantity_ -= quantity;
    }

    // bool IsFilled(){
    //     return (remainingQuantity_==0);
    // }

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
using OrderPointer = std::shared_ptr<Order>;   // OrderPointer points to a order class object. Everywhere you see an OrderPointer, it's a smart pointer that points to the actual Order class object which holds all info about the order.
using OrderPointers = std::list<OrderPointer>; // it is a collection of the OrderPointer
