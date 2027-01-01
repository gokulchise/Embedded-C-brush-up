# Exercise 927 — Bounded event FIFO

## Practical question
Implement and verify: Bounded event FIFO.

## Application requirements
Queue four event IDs. Reject new events on full; leave output unchanged on empty. Single execution context.

## Complexity
O(1) per operation. Fixed-size state, no heap allocation.

## API contract
Initialize state objects to zero unless explicitly configured in main.c. Valid non-null state pointers, valid callbacks and exclusive single-context access are required. Tick calculations assume elapsed time less than one full uint32_t rollover. See module.h and main.c for the API and test fixtures.

## Build and verify
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Keep assertions enabled. See output.txt for recorded host results.
