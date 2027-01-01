# Exercise 1100 — Holding register range

## Practical question
Implement and verify the module.

## Requirements
Read from a fixed eight-register map; zero quantity and out-of-range addresses rejected without modifying output.

## Complexity
O(Q) time for Q registers, O(1) auxiliary storage.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
