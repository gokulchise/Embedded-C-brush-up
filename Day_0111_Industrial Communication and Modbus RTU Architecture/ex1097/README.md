# Exercise 1097 — Modbus CRC-16

## Practical question
Implement and verify the module.

## Requirements
Calculate reflected CRC-16/MODBUS; initial FFFF, polynomial A001, low byte first on wire.

## Complexity
O(N) time, O(1) auxiliary storage.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
