#pragma once

#include <cstdint>

enum class Side : std::uint8_t { BUY, SELL };
enum class OrderType : std::uint8_t { LIMIT, MARKET };
// Time in force policy
