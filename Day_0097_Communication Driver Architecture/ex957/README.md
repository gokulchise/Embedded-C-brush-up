# Exercise 957 — Bounded partial UART transmitter

## Practical question
Transmit a borrowed buffer through a nonblocking backend. The backend returns the number accepted, zero for stall, or a negative value for error. Reject overreported progress; preserve offset on error. The source must remain valid until completion.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(1) adapter work per call plus backend work of at most B bytes.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
