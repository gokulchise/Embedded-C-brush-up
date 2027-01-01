# Exercise 1107 — Classical CAN frame validation

## Practical question
Implement and verify the module.

## Requirements
Validate standard 11-bit identifier and data length 0..8; data frames only.

## Complexity
O(1) time and auxiliary storage for the fixed-size interface.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
