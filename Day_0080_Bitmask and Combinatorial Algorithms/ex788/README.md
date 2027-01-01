# Exercise 788 — Sparse event-bit enumeration

## Practical question
Dispatch set flags in ascending bit order without processing absent flags. Return event bit values to a bounded output array.

## Design and complexity
Isolate lowest bit with unsigned modular subtraction; O(K) time and O(K) output.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
