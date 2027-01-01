# Exercise 783 — Minimum repeating period

## Practical question
Detect the smallest repeating unit of a nonempty binary signature of at most eight bytes. Return full length if it is not an exact repetition.

## Design and complexity
Compute longest border via KMP; if N divides candidate period, use it. O(N) time and O(N) storage.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
