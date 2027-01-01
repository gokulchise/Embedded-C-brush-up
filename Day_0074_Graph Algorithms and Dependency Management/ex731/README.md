# Exercise 731 — Topological ordering

**Question:** Find initialization order for dependencies, rejecting cycles.

**Explanation:** Kahn algorithm with matrix representation O(V²).

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
