# Limit Order
- Enforces price constraint

**Buy Limit Order:** Can only execute an order if there is an ask that is <= price of buy order
**Sell Limit Order:** Can only execute an order if there is a buy that is >= price of buy order

This does not gaurantee an order will be executed. Any unfilled quantities can sit in the orderbook

# Market Order
- No price constraints are enforced
- Will execute orders as long as there are available quantities left
- Unfilled quantities are not added to the order book

# Other order types to consider in future
- Stop
- Stop-limit
- Pegged
