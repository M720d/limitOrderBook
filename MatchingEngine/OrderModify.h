#pragma once

#include "Order.h"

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