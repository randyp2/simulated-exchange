#pragma once

#include "OrderType.hpp"
#include "Usings.hpp"
#include <stdexcept>

class Order {
  public:
    Order(OrderId id, Side side, Price price, Quantity totalQuantity, Quantity remainingQuantity,
          OrderType type)
        : id_{ id },
          price_{ price },
          totalQuantity_{ totalQuantity },
          remainingQuantity_{ remainingQuantity },
          type_{ type },
          side_{ side } {}

    OrderId GetOrderId() const noexcept { return id_; }
    Side GetSide() const noexcept { return side_; }
    Price GetPrice() const noexcept { return price_; }
    Quantity GetTotalQuantity() const noexcept { return totalQuantity_; }
    Quantity GetRemainingQuantity() const noexcept { return remainingQuantity_; }
    Quantity GetFilledQuantity() const noexcept { return totalQuantity_ - remainingQuantity_; }
    OrderType GetOrderType() const noexcept { return type_; }

    /*
    Quantity Semantics:
    TotalQuantity = Cumulative Quantity + Filled Quantity

    When modifying an order's quantity it cannot be below the filled quantity
    since that falsely represents that we filled an order more that what it could store
    */
    void Modify(Price price, Quantity quantity) {
        const Quantity filled = GetFilledQuantity();

        if (filled > quantity)
            throw std::invalid_argument("Modify quantity cannot go below filled");

        totalQuantity_ = quantity;
        price_         = price;
    }

    bool IsFilled() const noexcept { return remainingQuantity_ == 0; }
    void Fill(Quantity quantity) {
        if (quantity > remainingQuantity_)
            std::logic_error("Fill exceeds the remaining quantity");

        remainingQuantity_ -= quantity;
    }

  private:
    OrderId id_;                 // 8 Bytes
    Price price_;                // 8 Bytes
    Quantity totalQuantity_;     // 8 Bytes
    Quantity remainingQuantity_; // 8 Bytes
    OrderType type_;             // 1 Byte
    Side side_;                  // 1 Byte
                                 // 6 Bytes of padding
};
