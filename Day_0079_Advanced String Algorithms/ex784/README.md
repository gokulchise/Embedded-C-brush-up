# Exercise 784 — Fixed-pool command trie

## Practical question
Store uppercase command names (1–8 characters), reject invalid or oversized insertion atomically, and distinguish exact keys from prefixes.

## Design and complexity
26-way static trie; O(L) lookup; O(L) insertion plus fixed-size initialization. No heap allocation.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
