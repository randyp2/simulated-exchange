# Internal Data Structures

**VECTOR**
* Good spatial locality since elements are stored contiguously.
* Sorted insertion and deletion are O(N) due to shifting elements.
* Reallocation invalidates existing pointers and iterators.

**SET**
* Automatically maintains orders in sorted order.
* Insertion is O(log N) and deletion by iterator is O(1).
* Poor spatial locality due to its node-based structure.
* Our price time priority makes this need Order objects to contain an additional
member variable to keep track of a sequence.

## Decision
**MAP + LIST**
For now we will use a map for each side of the Orderbook.
* Bids: Sorted in descending order by price.
* Asks: Sorted in ascending order by price.
* Each price level contains a list of orders at that price.
* The list is effectively a queue to satisfy that time priority requirement

* Insertion: O(log P), where P is the number of price levels.
* Best bid and ask: O(1).
* List insertion and deletion by iterator: O(1).
* Inserting into a list does not invalidate existing iterators.
* Still poor cache performance since no contiguous data strcuture is being used here

**UNORDERED MAP**
Maps an OrderId to the location of its order in the Orderbook.
* Average O(1) lookup by OrderId.
* Cancellation O(1) if we store both the list
  iterator and price-level iterator.

## Multithreading

> [!NOTE]
> For now the Orderbook will be single-threaded.
> Will explore multithreaded options later on especially when introducing
> different order types that may require multiple threads.

## Future Optimizations

After benchmarking my initial implementation I want to explore
a C++23 feature flat_map due to its contiguous nature. Maybe implement 
a custom data strcuture.

The goal is to improve cache locality, reduce memory allocations,
and minimize pointer chasing.
