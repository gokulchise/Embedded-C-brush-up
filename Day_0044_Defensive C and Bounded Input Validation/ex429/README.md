# Exercise 429 — Signed external indices and safe table access

**Question:** Read a table using a signed external index, rejecting negative and oversized values.

**Explanation:** Check negativity before converting to an unsigned index.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
