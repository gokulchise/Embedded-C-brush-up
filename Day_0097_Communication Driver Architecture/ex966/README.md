# Exercise 966 — Asynchronous communication supervisor

## Practical question
Start one transaction with a monotonically increasing token, poll until completion or five-tick timeout, ignore stale completions, cancel on timeout. Cancel failure enters quarantined state until external recovery (not modeled). Completion status implies backend quiescence. Start failure is assumed side-effect free. Preserve last valid payload.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(1) per request/poll, excluding bounded backend work.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
