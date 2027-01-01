# Exercise 1111 — CAN bit timing search

## Practical question
Implement and verify the module.

## Requirements
Find exact bit rate and closest sample point to 87.5% for a simplified bxCAN timing model: prescaler 1..1024, BS1 1..16, BS2 1..8, SJW 1.

## Complexity
128 segment combinations, O(1) auxiliary storage.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
