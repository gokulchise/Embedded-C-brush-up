# Exercise 719 — Breadth-first hop distance

**Question:** Compute minimum hop distance from node 0, leaving disconnected vertices at -1.

**Explanation:** BFS marks at enqueue, so at most V entries; matrix version O(V²).

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
