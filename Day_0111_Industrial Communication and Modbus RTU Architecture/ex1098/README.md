# Exercise 1098 — Function 03 request encoder

## Practical question
Implement and verify the module.

## Requirements
Encode unit 1..247, zero-based register address and quantity 1..125; reject address overflow.

## Complexity
O(1) time and auxiliary storage for the fixed-size interface.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
