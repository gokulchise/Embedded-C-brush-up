# Exercise 919 — Short and long press classifier

## Practical question
Implement and verify: Short and long press classifier.

## Application requirements
Consume already debounced button input. Emit LONG once at 5 ticks, SHORT only on earlier release. A release at or after threshold emits LONG if not yet reported.

## Complexity
O(1) per sample. Fixed-size state, no heap allocation.

## API contract
Initialize state objects to zero unless explicitly configured in main.c. Valid non-null state pointers, valid callbacks and exclusive single-context access are required. Tick calculations assume elapsed time less than one full uint32_t rollover. See module.h and main.c for the API and test fixtures.

## Build and verify
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Keep assertions enabled. See output.txt for recorded host results.
