# Exercise 924 — State entry and exit ordering

## Practical question
Implement and verify: State entry and exit ordering.

## Application requirements
Invoke exit, transition action, then entry. Self transition is internal (no callbacks). Reject invalid target. Hooks must not reenter.

## Complexity
O(1) plus hooks. Fixed-size state, no heap allocation.

## API contract
Initialize state objects to zero unless explicitly configured in main.c. Valid non-null state pointers, valid callbacks and exclusive single-context access are required. Tick calculations assume elapsed time less than one full uint32_t rollover. See module.h and main.c for the API and test fixtures.

## Build and verify
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Keep assertions enabled. See output.txt for recorded host results.
