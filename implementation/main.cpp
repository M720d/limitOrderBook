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
using OrderId = std::uint64_t; // holds a 64 bit positive integer

/*
using Price = std::int32_t is similar to int x = 5 -> here x can only store integer values with Price = std::int32_t
we can use Price as a new data type (custom datatype) 
when we think of orderbook it mainly consits of levels that shows quantity and price
*/

struct LevelInfo{
    Price price; 
    Quantity quantity;
};

using levelInfos = std::vector<LevelInfo>;
/*
levelInfos stores struct LevelInfo at levelInfos[0]
*/

int main()
{

    return 0;
}