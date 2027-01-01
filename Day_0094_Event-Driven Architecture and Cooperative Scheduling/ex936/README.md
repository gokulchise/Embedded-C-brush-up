# Exercise 936 — Integrated cooperative event loop

## Practical question
Implement and verify: Integrated cooperative event loop.

## Application requirements
Three independent event queues, each capacity 2. Channel 0 urgent; channels 1 and 2 alternate when ordinary service is selected. Limit consecutive urgent dispatches to 3 while ordinary work waits. Each run processes at most the supplied budget. Reject full queue without loss of accepted work; saturate rejected count. Single-context, no blocking callbacks.

## Complexity
O(B) for fixed three channels; O(1) enqueue. Fixed-size state, no heap allocation.

## API contract
Initialize state objects to zero unless explicitly configured in main.c. Valid non-null state pointers, valid callbacks and exclusive single-context access are required. Tick calculations assume elapsed time less than one full uint32_t rollover. See module.h and main.c for the API and test fixtures.

## Build and verify
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Keep assertions enabled. See output.txt for recorded host results.
