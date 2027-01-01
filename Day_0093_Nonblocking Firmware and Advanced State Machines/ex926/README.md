# Exercise 926 — Asynchronous sensor transaction supervisor

## Practical question
Implement and verify: Asynchronous sensor transaction supervisor.

## Application requirements
Inject start, poll and cancel functions. Launch on request, timeout after 5 ticks, validate sample <=4095, preserve previous valid reading on failure. Timeout wins at deadline. Failed start and terminal polls must leave backend idle; cancel must synchronously quiesce.

## Complexity
O(1) plus one bounded backend call. Fixed-size state, no heap allocation.

## API contract
Initialize state objects to zero unless explicitly configured in main.c. Valid non-null state pointers, valid callbacks and exclusive single-context access are required. Tick calculations assume elapsed time less than one full uint32_t rollover. See module.h and main.c for the API and test fixtures.

## Build and verify
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Keep assertions enabled. See output.txt for recorded host results.
