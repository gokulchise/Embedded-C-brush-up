# Exercise 933 — Priority service with starvation bound

## Practical question
Implement and verify: Priority service with starvation bound.

## Application requirements
Serve urgent events first, but after three urgent dispatches while ordinary work waits, service an ordinary event. Reset streak when ordinary is absent.

## Complexity
O(1). Fixed-size state, no heap allocation.

## API contract
Initialize state objects to zero unless explicitly configured in main.c. Valid non-null state pointers, valid callbacks and exclusive single-context access are required. Tick calculations assume elapsed time less than one full uint32_t rollover. See module.h and main.c for the API and test fixtures.

## Build and verify
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Keep assertions enabled. See output.txt for recorded host results.
