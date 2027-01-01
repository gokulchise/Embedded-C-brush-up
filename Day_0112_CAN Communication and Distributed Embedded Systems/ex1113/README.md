# Exercise 1113 — CAN heartbeat freshness

## Practical question
Implement and verify the module.

## Requirements
Track last heartbeat for four nodes; missing or stale heartbeat is offline; wrap-safe age checks.

## Complexity
O(1) time and auxiliary storage for the fixed-size interface.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
