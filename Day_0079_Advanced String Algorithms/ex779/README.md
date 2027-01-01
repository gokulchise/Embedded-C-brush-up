# Exercise 779 — Knuth-Morris-Pratt first-match search

## Practical question
Search a bounded binary pattern in a sensor stream, with no reinspection of earlier input bytes. Pattern length at most 8.

## Design and complexity
O(N+M) time, O(M) prefix storage. Oversized pattern is rejected with not-found sentinel.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
