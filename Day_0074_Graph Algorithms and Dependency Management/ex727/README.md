# Exercise 727 — Dijkstra shortest paths

**Question:** Calculate minimum nonnegative routing cost; reject negative edges before changing output.

**Explanation:** Array-based Dijkstra O(V²), O(V) auxiliary. INF is a sentinel, not an edge.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
