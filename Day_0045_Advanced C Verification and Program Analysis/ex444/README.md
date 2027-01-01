# Exercise 444 — Minimizing a failing input into a regression fixture

**Question:** Shrink a failing sensor vector for a deliberately defective maximum implementation until no single element can be removed without losing the failure.

**Explanation:** Greedy deletion gives a 1-minimal fixture, not necessarily the globally shortest one. Verify the repaired implementation against the minimized fixture.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
