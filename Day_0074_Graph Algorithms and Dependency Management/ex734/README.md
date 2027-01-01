# Exercise 734 — Kruskal minimum spanning tree

**Question:** Choose a minimum-cost set of undirected links connecting every device.

**Explanation:** Insertion-sort edge list O(E²), followed by union-find. Report disconnected graph.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
