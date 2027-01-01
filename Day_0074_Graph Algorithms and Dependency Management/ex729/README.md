# Exercise 729 — Bellman-Ford and negative cycles

**Question:** Compute shortest paths with signed costs; reject a negative cycle reachable from the source.

**Explanation:** V-1 passes over matrix edges, O(V³); on failure distances are not usable.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
