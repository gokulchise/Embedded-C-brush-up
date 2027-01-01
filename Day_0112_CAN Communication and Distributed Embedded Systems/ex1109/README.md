# Exercise 1109 — CAN telemetry payload codec

## Practical question
Implement and verify the module.

## Requirements
Encode a sequence byte and 12-bit sample with big-endian payload; validate identifier, length and sample range.

## Complexity
O(1) time and auxiliary storage for the fixed-size interface.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
