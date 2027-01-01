# Exercise 728 — Bounded route reconstruction

**Question:** Reconstruct a route from predecessor indices and reject unreachable targets or cycles.

**Explanation:** At most V predecessor steps; O(V) time and scratch storage.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
