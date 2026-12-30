#pragma once

#include "Usings.hpp"
struct Trade {
    OrderId bidsId;
    OrderId asksId;
    Price price;
    Quantity executedQuantity;
};

using Trades = std::vector<Trade>;
