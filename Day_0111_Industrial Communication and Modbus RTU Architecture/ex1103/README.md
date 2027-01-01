# Exercise 1103 — Modbus exception encoder

## Practical question
Implement and verify the module.

## Requirements
Build 5-byte RTU exception response with function MSB set and CRC.

## Complexity
O(1) time and auxiliary storage for the fixed-size interface.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
