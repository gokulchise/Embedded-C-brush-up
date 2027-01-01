# Exercise 787 — Population count of event flags

## Practical question
Count active flags in a 32-bit event register. Verify against a bit-by-bit reference.

## Design and complexity
Clear the lowest set bit each iteration. O(K) time for K set bits; O(1) storage.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
