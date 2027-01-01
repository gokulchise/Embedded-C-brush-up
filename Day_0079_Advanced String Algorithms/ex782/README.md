# Exercise 782 — Linear Z-function

## Practical question
Measure prefix agreement starting at each byte position in a protocol signature. Verify each Z value using direct comparison.

## Design and complexity
Maintain a half-open matching interval [l,r); O(N) time, O(N) output.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
