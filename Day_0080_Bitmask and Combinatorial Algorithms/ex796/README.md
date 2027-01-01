# Exercise 796 — Capstone: minimum diagnostic coverage planner

## Practical question
Choose a minimum-cost subset of six diagnostic checks covering a requested 4-bit fault-class mask. Costs are illustrative positive ticks. Reject unknown requirements or impossible coverage without modifying output. Tie-break by smallest selection mask.

## Design and complexity
DP across 16 coverage states, processing each check once; O(N 2^B) time and O(2^B) auxiliary state. Verify against exhaustive subsets.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
