# Exercise 777 — Length-bounded binary pattern search

## Practical question
Find the first occurrence of a binary sync word, including embedded zero bytes. Return n if absent; empty pattern matches at zero.

## Design and complexity
Compare at each candidate offset; O(NM) time, O(1) extra space.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
