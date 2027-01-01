# Exercise 973 — Modulo-256 sequence classification

## Practical question
Classify an incoming sequence number relative to last accepted: duplicate (delta zero), newer (delta 1..127), ambiguous (128), older (129..255). Sender/receiver must ensure a valid half-range window.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(1).

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
