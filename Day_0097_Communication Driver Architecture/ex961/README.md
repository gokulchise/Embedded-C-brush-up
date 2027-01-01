# Exercise 961 — SPI device configuration lease

## Practical question
Configure bus mode and speed before granting exclusive device access. No reconfiguration while owned; reject stale release tokens. Generation exhaustion prevents aliasing. Configure callback must not reenter.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(1) plus hardware configuration.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
