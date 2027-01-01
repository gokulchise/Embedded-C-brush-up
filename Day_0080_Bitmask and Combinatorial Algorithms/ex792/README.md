# Exercise 792 — Bitmap allocator with release validation

## Practical question
Allocate the lowest available channel among eight, reject full allocation and invalid or duplicate release.

## Design and complexity
O(N) portable bit scan, O(1) bitmap storage for N<=32; no heap allocation.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
