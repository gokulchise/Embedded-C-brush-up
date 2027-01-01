# Exercise 794 — Subset zeta transform

## Practical question
For each capability mask compute the sum of counts belonging to all its submasks. Use 4 feature bits and bounded counts.

## Design and complexity
O(B 2^B) time, O(2^B) table; in-place transform of initialized counts.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
