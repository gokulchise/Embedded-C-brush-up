# Exercise 791 — Bitset intersection and difference

## Practical question
Represent 96 peripheral capability flags and compute common, union and missing capabilities.

## Design and complexity
Three 32-bit words; O(W) word operations, O(W) result storage.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
