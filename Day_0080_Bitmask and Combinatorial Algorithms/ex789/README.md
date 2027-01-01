# Exercise 789 — Submask enumeration

## Practical question
Enumerate every subset of an eight-bit capability mask exactly once, including zero.

## Design and complexity
Use (s-1)&mask until zero; O(2^K) time, O(1) algorithm storage.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
