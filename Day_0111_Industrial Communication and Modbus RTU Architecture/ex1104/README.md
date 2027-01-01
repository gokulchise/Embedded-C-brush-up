# Exercise 1104 — RTU silence timing

## Practical question
Implement and verify the module.

## Requirements
Calculate rounded-up t1.5 and t3.5 in microseconds for 11-bit characters; use fixed 750/1750 us above 19200 baud.

## Complexity
O(1) time and auxiliary storage for the fixed-size interface.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
