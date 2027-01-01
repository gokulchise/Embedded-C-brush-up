# Exercise 781 — Verified Rabin-Karp rolling hash

## Practical question
Find a binary pattern using a rolling hash, but verify exact bytes on every hash hit. Test deliberate hash collisions.

## Design and complexity
Modulo 17 demonstration hash with base 3; O(N+M) rolling arithmetic, worst O(NM) byte checks, O(1) extra storage.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
