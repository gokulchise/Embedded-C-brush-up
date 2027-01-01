# Exercise 718 — Fixed adjacency list

**Question:** Store directed edges in a bounded pool; reject duplicates and overflow.

**Explanation:** Insertion checks the source chain O(outdegree); storage O(V+E).

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise` then `./exercise`. Keep the parent graph.h file in place.

**Verification:** Run the assertions in main and compare with output.txt.
