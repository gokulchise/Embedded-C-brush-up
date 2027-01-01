# Exercise 1099 — Function 03 response decoder

## Practical question
Implement and verify the module.

## Requirements
Validate exact response length, unit, function, byte count and CRC before publishing up to four registers.

## Complexity
O(N) time for CRC and decoding; O(1) extra storage.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
