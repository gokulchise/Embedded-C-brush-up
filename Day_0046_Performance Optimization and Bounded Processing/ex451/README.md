# Exercise 451 — Prefix sums for repeated range queries

**Question:** Build a prefix sum array and query half-open intervals in constant time.

**Solution:** See `main.c`.

**Explanation:** Build in O(N); query [l,r) using prefix[r]-prefix[l] in O(1). The prefix table must be built from the corresponding input.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
