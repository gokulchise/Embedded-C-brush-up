# Exercise 730 — Floyd-Warshall all-pairs distance

**Question:** Compute all-pairs shortest distances on bounded nonnegative graphs and compare to Dijkstra.

**Explanation:** O(V³) time; O(V²) output. Negative cycles require separate handling.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
