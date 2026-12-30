# Orderbook

> [!NOTE]
> For now the focus of this project will be building a limit order Orderbook
> Other types such as:
>  * GoodTillCancel
>  * FillAndKill
>  * FillOrKill
>  * GoodForDay
>  * Market
> will be implemented later on and be made as an extension to this Orderbook

**LIMIT ORDERBOOK**

Data structure responsible for maintaining outstanding buy and sell
limit orders and keeping track of the best bids and asks.

**LIMIT ORDERS**

Instruction to buy or sell an asset at a specified price or better.
* Buy: Executes at the specified price or lower.
* Sell: Executes at the specified price or higher.

**BID AND ASK**

* Bid: Price at which someone is willing to buy an asset.
* Ask: Price at which someone is willing to sell an asset.
* Best Bid: Highest bid in the Orderbook.
* Best Ask: Lowest ask in the Orderbook.
* Spread: Difference between the best ask and best bid.

**PRICE-TIME PRIORITY**

Determines which orders have priority when executing a trade.
* Price Priority: Orders with better prices are prioritized.
* Time Priority: Orders at the same price are prioritized based
  on which order arrived first (FIFO).

## Initial Implementation

### Order

Responsible for holding the properties of an individual order.
* Order ID
* Side (Buy or Sell)
* Price
* Quantity

### Orderbook

Responsible for storing and organizing outstanding orders.

Initial functionality:
* Add an order
* Cancel an order
* Retrieve the best bid
* Retrieve the best ask

Matching, partial fills, order modification, and performance
optimizations will be introduced in later iterations.

## Role of Order Books
Usually there are two types of orderbooks keeping track of bids and asks

1) Exchange side order book
- Source of truth
- Exchange executes the trades that are incoming

2) Client side order book
- Local copy
- Needed because now we have a local copy without making a network round trip
- Client sends trades based on its order book

