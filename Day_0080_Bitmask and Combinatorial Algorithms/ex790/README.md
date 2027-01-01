# Exercise 790 — Fixed-cardinality combinations

## Practical question
Generate every K-of-N channel mask in increasing numeric order, for N<=8. Handle K=0 and invalid requests.

## Design and complexity
Gosper successor with a nonzero unsigned mask; O(1) per combination, O(1) state.

## Build and verify
Run `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror main.c -o exercise && ./exercise`. Keep assertions enabled. See `output.txt` for captured host output.

All buffers must have their stated valid extents. Serialized host exercise, not a hardware driver.
