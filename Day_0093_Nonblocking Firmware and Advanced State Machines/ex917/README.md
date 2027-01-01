# Exercise 917 — Wrap-safe timeout state machine

## Practical question
Implement and verify: Wrap-safe timeout state machine.

## Application requirements
Start a one-shot operation; completion wins over timeout on the same poll. Reject overlapping starts. Call within one full tick rollover.

## Complexity
O(1) per call. Fixed-size state, no heap allocation.

## API contract
Initialize state objects to zero unless explicitly configured in main.c. Valid non-null state pointers, valid callbacks and exclusive single-context access are required. Tick calculations assume elapsed time less than one full uint32_t rollover. See module.h and main.c for the API and test fixtures.

## Build and verify
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Keep assertions enabled. See output.txt for recorded host results.
