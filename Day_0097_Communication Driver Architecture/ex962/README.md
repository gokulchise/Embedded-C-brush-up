# Exercise 962 — I2C combined register read

## Practical question
Read one 16-bit big-endian register through a combined write/read callback. Only 7-bit unreserved device addresses 0x08 through 0x77 are accepted. Require exactly two received bytes and preserve output on failure.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(1) adapter work; one combined transaction.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
