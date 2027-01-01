# Exercise 930 — Fair ready-mask selection

## Practical question
Implement and verify: Fair ready-mask selection.

## Application requirements
Choose next ready channel from a rotating cursor, skipping unavailable channels. Four channels. Preserve cursor on no work.

## Complexity
O(C). Fixed-size state, no heap allocation.

## API contract
Initialize state objects to zero unless explicitly configured in main.c. Valid non-null state pointers, valid callbacks and exclusive single-context access are required. Tick calculations assume elapsed time less than one full uint32_t rollover. See module.h and main.c for the API and test fixtures.

## Build and verify
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Keep assertions enabled. See output.txt for recorded host results.
