# Exercise 793 — Subset DP assignment feasibility

## Practical question
Assign four jobs to distinct compatible channels using subset dynamic programming, rather than recursion. Compare with permutation enumeration.

## Design and complexity
O(N 2^N) time, O(2^N) state for N=4.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
