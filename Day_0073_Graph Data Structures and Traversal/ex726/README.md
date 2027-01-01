# Exercise 726 — Capstone: device-network fault isolation

**Question:** Identify unreachable devices after each possible single-link failure in a five-node redundant network.

**Explanation:** Copy graph, remove link, BFS from controller; compare to transitive closure. O(EV²) for the BFS fault analysis.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
