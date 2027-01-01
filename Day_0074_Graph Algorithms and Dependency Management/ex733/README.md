# Exercise 733 — Disjoint-set union

**Question:** Track device connectivity using path compression and union by size.

**Explanation:** Amortized near-constant time per union/find; O(V) storage.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
