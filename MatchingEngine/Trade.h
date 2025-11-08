#pragma once

#include "TradeInfo.h"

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