# CAS Lock vs Ticket Lock

## CAS Lock
- Uses compare-and-swap
- Not fair
- Threads may enter in random order

## Ticket Lock
- Uses ticket system
- Fair (FIFO order)
- Threads execute one by one in order

## Result
- CAS Lock: Random execution order
- Ticket Lock: Ordered execution

## Conclusion
Ticket lock ensures fairness and prevents starvation.
