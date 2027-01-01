# Exercise 725 — Bipartite graph coloring

**Question:** Decide whether an undirected graph can be split into two groups with no within-group edge.

**Explanation:** BFS two-coloring O(V²); test against exhaustive color assignments.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
