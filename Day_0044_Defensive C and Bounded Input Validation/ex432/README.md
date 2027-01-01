# Exercise 432 — Bounded index-chain traversal and cycle rejection

**Question:** Traverse a table of next indices until sentinel SIZE_MAX; reject cycles and invalid indices.

**Explanation:** At most n valid nodes can be visited without repetition. A larger traversal necessarily repeats a node.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
