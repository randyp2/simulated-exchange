#pragma once

#include "Usings.hpp"
#include <optional>

struct OrderModify {
    OrderId orderId;
    std::optional<Price> price;
    std::optional<Quantity> quantity;
};
