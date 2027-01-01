# Exercise 963 — Side-effect-aware retry admission

## Practical question
Retry only a backend result explicitly marked no effect, or ambiguous failures when command is idempotent. Permit at most three total attempts. No retry after permanent failure or success.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(1) with at most three calls; synchronous teaching model.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
