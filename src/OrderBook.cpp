#include "OrderBook.hpp"
#include "OrderModify.hpp"
#include "Usings.hpp"
#include <optional>

std::optional<Price> OrderBook::GetBestBid() const {
    if (bids_.empty())
        return std::nullopt;

    auto bestLevel = bids_.begin();
    return bestLevel->first;
}

std::optional<Price> OrderBook::GetBestAsk() const {
    if (asks_.empty())
        return std::nullopt;

    auto bestLevel = asks_.begin();
    return bestLevel->first;
}

Trades OrderBook::AddOrder(Order order) {
    const OrderId id = order.GetOrderId();
    if (orders_.contains(id) || order.IsFilled())
        return {};

    Trades trades = MatchOrders(order);

    if (order.IsFilled())
        return {};

    const Side side   = order.GetSide();
    const Price price = order.GetPrice();

    OrderQueue& queue = side == Side::BUY ? bids_[price] : asks_[price];

    auto it = queue.insert(queue.end(), order);
    orders_.emplace(id, it);

    return trades;
}

void OrderBook::CancelOrder(OrderId orderId) {
    if (!orders_.contains(orderId))
        return;

    auto it           = orders_[orderId];
    const Side side   = it->GetSide();
    const Price price = it->GetPrice();

    if (side == Side::BUY) {
        auto priceLevel = bids_.find(price);
        priceLevel->second.erase(it);

        if (priceLevel->second.empty())
            bids_.erase(priceLevel);
    } else if (side == Side::SELL) {
        auto priceLevel = asks_.find(price);
        priceLevel->second.erase(it);

        if (priceLevel->second.empty())
            asks_.erase(priceLevel);
    } else {
        return;
    }

    orders_.erase(orderId);
}

Trades OrderBook::ModifyOrder(const OrderModify& modify) {
    const OrderId id = modify.orderId;
    if (!orders_.contains(id))
        return {};

    Order& order = *orders_[id];

    const Price newPrice       = modify.price.value_or(order.GetPrice());
    const Quantity newQuantity = modify.quantity.value_or(order.GetTotalQuantity());
    const Quantity filled      = order.GetFilledQuantity();

    if (newQuantity == filled) {
        CancelOrder(id);
        return {};
    }

    // Based on CME Globex rules
    const bool priorityChange =
        newPrice != order.GetPrice() || newQuantity > order.GetTotalQuantity();

    // Update in place
    if (!priorityChange) {
        order.Modify(newPrice, newQuantity);
        return {};
    }

    // Changes priority - Cancel and ReAdd to insert at back
    Order toAdd = order;
    toAdd.Modify(newPrice, newQuantity);

    CancelOrder(id);
    return AddOrder(std::move(toAdd));
}

bool OrderBook::CanMatch(Side side, Price price) const {
    if (side == Side::BUY) {
        const auto bestAsk = GetBestAsk();
        return bestAsk && *bestAsk <= price;
    }

    const auto bestBid = GetBestBid();
    return bestBid && *bestBid >= price;
}

Trades OrderBook::MatchOrders(Order& order) {
    const Side side = order.GetSide();
    if (side == Side::BUY)
        return MatchAgainst(order, asks_);

    return MatchAgainst(order, bids_);
}

template <typename Book>
Trades OrderBook::MatchAgainst(Order& order, Book& opposingBook) {
    Trades trades;

    const bool isBuy = order.GetSide() == Side::BUY;

    while (!order.IsFilled() && CanMatch(order.GetSide(), order.GetPrice())) {
        auto& [price, queue] = *opposingBook.begin();
        Order& restingOrder  = queue.front();

        const Quantity executedQuantity =
            std::min(order.GetRemainingQuantity(), restingOrder.GetRemainingQuantity());

        const OrderId bidId = isBuy ? order.GetOrderId() : restingOrder.GetOrderId();
        const OrderId askId = isBuy ? restingOrder.GetOrderId() : order.GetOrderId();

        trades.emplace_back(bidId, askId, price, executedQuantity);
        order.Fill(executedQuantity);
        restingOrder.Fill(executedQuantity);

        if (restingOrder.IsFilled())
            CancelOrder(restingOrder.GetOrderId());
    }

    return trades;
}
