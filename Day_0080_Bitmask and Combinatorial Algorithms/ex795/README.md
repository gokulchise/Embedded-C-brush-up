# Exercise 795 — Bitset subset-sum reachability

## Practical question
Track reachable load totals from 0 to 63 using one uint64_t bitmap. Each item may be chosen once. Ignore items above the maximum.

## Design and complexity
One shift and OR per item; O(N) time and O(1) extra words for the fixed bound.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
