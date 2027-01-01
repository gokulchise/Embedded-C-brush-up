# Exercise 732 — DAG shortest paths

**Question:** Use topological order to relax even negative edges in an acyclic graph.

**Explanation:** Topological sort and matrix relaxation O(V²).

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
