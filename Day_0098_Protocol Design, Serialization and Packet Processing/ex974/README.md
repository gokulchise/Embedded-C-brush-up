# Exercise 974 — Idempotent command replay cache

## Practical question
Remember most recent successful command sequence, argument and response. Same sequence and argument replays without backend call; same sequence with different argument conflicts. A different sequence is treated as new, so this is only for a stop-and-wait session, not general replay protection. Backend false means no side effect.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(1) plus backend call for new commands.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
