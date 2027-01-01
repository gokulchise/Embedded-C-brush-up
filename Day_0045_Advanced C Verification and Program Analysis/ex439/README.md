# Exercise 439 — Metamorphic tests for a bounded sensor statistic

**Question:** Compute integer mean of 1–16 uint16_t measurements and test permutation and translation properties.

**Explanation:** With floor division, adding the same nonoverflowing integer to each sample increases the mean by that integer. Reversal preserves mean.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
