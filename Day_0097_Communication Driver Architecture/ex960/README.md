# Exercise 960 — Segmented SPI transaction

## Practical question
Execute up to four nonempty SPI segments under one chip-select assertion. Attempt release on transfer failure; report cleanup failure separately. Backend select failure is assumed not to assert chip select. Buffers must be valid for segment length; backend synchronous and bounded.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(S) backend calls; at most four transfers.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
