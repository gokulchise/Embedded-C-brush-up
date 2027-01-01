# Exercise 1110 — Standard CAN arbitration model

## Practical question
Implement and verify the module.

## Requirements
Choose lower numeric identifier among pending standard data frames; ties select first for this software queue model.

## Complexity
O(N) time for N pending IDs, O(1) extra storage.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
