# Exercise 780 — Streaming KMP with overlapping matches

## Practical question
Recognize a fixed nonempty pattern (1–8 bytes) in arbitrarily fragmented serial data, including overlaps. Report one match per matching byte.

## Design and complexity
Retain matched-prefix length between bytes; O(N+M) total time and O(M) state.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
