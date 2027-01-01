# Exercise 1101 — Function 06 register update

## Practical question
Implement and verify the module.

## Requirements
Apply a single holding register write to a four-register map; return success or an exception code for invalid address; the RTU echo is implemented in Exercise 1106.

## Complexity
O(1) time and auxiliary storage for the fixed-size interface.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
