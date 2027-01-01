# Exercise 929 — Static publish-subscribe registry

## Practical question
Implement and verify: Static publish-subscribe registry.

## Application requirements
Register up to three callback/context pairs with event masks. Deliver an event to all matching subscribers in order. Callback reentry and registry changes during publication are rejected.

## Complexity
O(S) plus callbacks. Fixed-size state, no heap allocation.

## API contract
Initialize state objects to zero unless explicitly configured in main.c. Valid non-null state pointers, valid callbacks and exclusive single-context access are required. Tick calculations assume elapsed time less than one full uint32_t rollover. See module.h and main.c for the API and test fixtures.

## Build and verify
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Keep assertions enabled. See output.txt for recorded host results.
