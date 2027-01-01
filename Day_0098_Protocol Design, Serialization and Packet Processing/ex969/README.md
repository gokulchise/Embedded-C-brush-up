# Exercise 969 — Incremental CRC-16/CCITT-FALSE

## Practical question
Implement polynomial 0x1021, initial value 0xFFFF, no reflection and no final XOR. Prove that splitting a message across updates does not change the result.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(N), constant state.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
