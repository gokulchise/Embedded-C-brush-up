# Exercise 778 — KMP prefix-function construction

## Practical question
For each pattern position calculate the longest proper prefix that is also a suffix. Compare against direct prefix/suffix enumeration.

## Design and complexity
Reuse previous border lengths; O(M) time and O(M) output storage.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
