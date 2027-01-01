# Exercise 964 — DMA descriptor admission

## Practical question
Validate a modeled DMA memory window [base,base+size), aligned address, element width 1/2/4, nonzero count up to 65535. Prevent arithmetic overflow by using offset and division; no actual DMA access.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(1).

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
