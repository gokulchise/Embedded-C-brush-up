# Exercise 785 — Bounded wildcard matching

## Practical question
Match complete command strings against patterns with ? for one byte and * for zero or more bytes. Both lengths <= 8.

## Design and complexity
Rolling-row dynamic programming; O(NM) time and O(M) storage.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
