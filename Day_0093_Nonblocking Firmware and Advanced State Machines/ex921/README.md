# Exercise 921 — Nonblocking retry and exponential backoff

## Practical question
Implement and verify: Nonblocking retry and exponential backoff.

## Application requirements
Attempt one idempotent operation per eligible call; at most four attempts, with 2, 4 and 8 tick gaps. Backend itself must be bounded.

## Complexity
O(1) plus one backend call. Fixed-size state, no heap allocation.

## API contract
Initialize state objects to zero unless explicitly configured in main.c. Valid non-null state pointers, valid callbacks and exclusive single-context access are required. Tick calculations assume elapsed time less than one full uint32_t rollover. See module.h and main.c for the API and test fixtures.

## Build and verify
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Keep assertions enabled. See output.txt for recorded host results.
