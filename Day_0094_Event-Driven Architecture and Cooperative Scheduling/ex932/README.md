# Exercise 932 — Budget-controlled event dispatch

## Practical question
Implement and verify: Budget-controlled event dispatch.

## Application requirements
Dispatch at most budget events from a FIFO. Callback may post new events; total calls still bounded. Callback must not recursively invoke run.

## Complexity
O(B) plus callback cost. Fixed-size state, no heap allocation.

## API contract
Initialize state objects to zero unless explicitly configured in main.c. Valid non-null state pointers, valid callbacks and exclusive single-context access are required. Tick calculations assume elapsed time less than one full uint32_t rollover. See module.h and main.c for the API and test fixtures.

## Build and verify
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Keep assertions enabled. See output.txt for recorded host results.
