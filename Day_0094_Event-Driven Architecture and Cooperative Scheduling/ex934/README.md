# Exercise 934 — Fixed-capacity one-shot timer bank

## Practical question
Implement and verify: Fixed-capacity one-shot timer bank.

## Application requirements
Arm four independent timers, reject invalid durations, replace a timer on rearm, cancel by ID; return a mask of expirations exactly once.

## Complexity
O(T) poll; O(1) arm/cancel. Fixed-size state, no heap allocation.

## API contract
Initialize state objects to zero unless explicitly configured in main.c. Valid non-null state pointers, valid callbacks and exclusive single-context access are required. Tick calculations assume elapsed time less than one full uint32_t rollover. See module.h and main.c for the API and test fixtures.

## Build and verify
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Keep assertions enabled. See output.txt for recorded host results.
