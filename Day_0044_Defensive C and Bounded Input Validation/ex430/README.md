# Exercise 430 — Count-prefixed records and exact extent validation

**Question:** Decode a count byte followed by big-endian uint16_t readings. Reject trailing or missing bytes.

**Explanation:** Validate exact length and capacity before committing any readings. Source and destination must not overlap.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
