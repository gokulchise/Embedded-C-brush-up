# Exercise 1105 — Client response timeout

## Practical question
Implement and verify the module.

## Requirements
Model one outstanding request; timeout takes precedence at deadline; mismatched responses ignored.

## Complexity
O(1) time and auxiliary storage for the fixed-size interface.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
