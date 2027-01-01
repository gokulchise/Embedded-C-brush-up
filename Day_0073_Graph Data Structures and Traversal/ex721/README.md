# Exercise 721 — Connected components

**Question:** Count isolated groups in an undirected device graph.

**Explanation:** Start a DFS only at an unvisited vertex; O(V²) matrix time.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
