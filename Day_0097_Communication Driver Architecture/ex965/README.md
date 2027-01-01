# Exercise 965 — Fair shared-bus arbitration

## Practical question
Choose one requesting client from four using a rotating cursor; skip inactive clients and hold cursor when nobody requests. Caller serializes access and applies a separate lease mechanism.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(C), four channel checks maximum.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
