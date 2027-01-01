# Exercise 735 — Critical path for initialization jobs

**Question:** Compute earliest finish times assuming independent tasks can execute in parallel without resource conflicts.

**Explanation:** Topological longest-path calculation O(V²). Durations are small nonnegative integers.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
