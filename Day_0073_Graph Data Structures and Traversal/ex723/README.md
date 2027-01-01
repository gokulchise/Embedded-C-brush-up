# Exercise 723 — Undirected cycle detection

**Question:** Detect cycles in a simple undirected graph, including self-loops.

**Explanation:** Ignore the DFS parent edge; another visited neighbor signals a cycle. O(V²).

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
