# Exercise 722 — Transitive closure

**Question:** Compute all-pairs reachability, then compare with independent BFS.

**Explanation:** Warshall closure O(V³) time and O(V²) output; includes self-reachability.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
