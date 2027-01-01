# Exercise 1115 — Distributed sequence supervision

## Practical question
Implement and verify the module.

## Requirements
Track modulo-256 sequence, accept only forward distance 1..127; count missed frames, saturate; reject duplicate and ambiguous distances.

## Complexity
O(1) time and auxiliary storage for the fixed-size interface.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
