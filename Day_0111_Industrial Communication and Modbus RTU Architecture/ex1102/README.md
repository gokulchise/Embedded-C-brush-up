# Exercise 1102 — Function 16 transactional register write

## Practical question
Implement and verify the module.

## Requirements
Validate address, quantity and all application values (0..1000) before applying a multiple-register update.

## Complexity
O(Q) time and at most four temporary registers.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
