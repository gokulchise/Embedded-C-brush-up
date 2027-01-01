# Exercise 720 — Depth-first reachability

**Question:** Compare recursive DFS and BFS reachability for every directed graph on three vertices (embedded in five).

**Explanation:** DFS visits each reachable vertex once; matrix O(V²), call stack O(V).

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
