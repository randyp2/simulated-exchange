#pragma once
#include <list>
#include <map>
#include <unordered_map>

#include "Order.hpp"
#include "OrderModify.hpp"
#include "Trade.hpp"

class OrderBook {
  public:
    OrderBook() = default;

    Trades AddOrder(Order order);
    void CancelOrder(OrderId orderId);

    /*
    Optionally modifies either price or quantity of an existing order

    Based on the CME Globex certain modifications effect an orders price time priority
    1) Price Change -> Loses time priority pushed to back of queue
    2) Quantity Increase -> Loses time priority pushed to back of queue
    3) Quantity Decrease -> Retains position updates in place
    */
    Trades ModifyOrder(const OrderModify& modify);

    Trades MatchOrders(Order& order);

    template <typename Book>
    Trades MatchAgainst(Order& order, Book& opposingBook);

    [[nodiscard]] std::optional<Price> GetBestBid() const;
    [[nodiscard]] std::optional<Price> GetBestAsk() const;

  private:
    using OrderQueue    = std::list<Order>;
    using OrderIterator = std::list<Order>::iterator;

    std::map<Price, OrderQueue, std::greater<Price>> bids_;
    std::map<Price, OrderQueue, std::less<Price>> asks_;
    std::unordered_map<OrderId, OrderIterator> orders_;

    bool CanMatch(Side side, Price price) const;
};
