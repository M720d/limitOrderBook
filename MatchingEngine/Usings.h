#pragma once

#include <vector>

using Price = std::int32_t;
using Quantity = std::uint32_t; // holds a 32 bit positive integer
using OrderId = std::uint64_t;  // holds a 64 bit positive integer

/*
using Price = std::int32_t is similar to int x = 5 -> here x can only store integer values with Price = std::int32_t
we can use Price as a new data type (custom datatype)
when we think of orderbook it mainly consits of levels that shows quantity and price
*/

