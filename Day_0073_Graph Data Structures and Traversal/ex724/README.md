# Exercise 724 — Directed cycle detection

**Question:** Detect back edges with white, gray and black DFS states.

**Explanation:** An edge to a gray vertex is a cycle; O(V²). Compare with topological feasibility.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
