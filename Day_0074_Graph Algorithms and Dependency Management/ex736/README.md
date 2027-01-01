# Exercise 736 — Capstone: dependency-aware firmware startup

**Question:** Validate a dependency DAG before startup; inject a failure at each initialization stage and roll back in reverse order.

**Explanation:** Kahn ordering O(V²); transactional simulation assumes successful cleanup. No physical driver operations.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
