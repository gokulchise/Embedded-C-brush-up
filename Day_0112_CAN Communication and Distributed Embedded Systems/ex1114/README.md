# Exercise 1114 — CAN bus-off recovery admission

## Practical question
Implement and verify the module.

## Requirements
Software policy only: latch bus-off, require minimum delay plus explicit backend recovery success; no automatic transmit restart.

## Complexity
O(1) time and auxiliary storage for the fixed-size interface.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
