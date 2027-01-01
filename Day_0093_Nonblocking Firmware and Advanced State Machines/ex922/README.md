# Exercise 922 — Break-before-make direction interlock

## Practical question
Implement and verify: Break-before-make direction interlock.

## Application requirements
Model two mutually exclusive logical outputs. Deenergize before changing direction; hold both off for 3 ticks. STOP cancels demand. This is not a hardware safety interlock.

## Complexity
O(1). Fixed-size state, no heap allocation.

## API contract
Initialize state objects to zero unless explicitly configured in main.c. Valid non-null state pointers, valid callbacks and exclusive single-context access are required. Tick calculations assume elapsed time less than one full uint32_t rollover. See module.h and main.c for the API and test fixtures.

## Build and verify
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Keep assertions enabled. See output.txt for recorded host results.
