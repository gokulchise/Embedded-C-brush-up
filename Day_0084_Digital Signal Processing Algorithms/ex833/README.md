# Exercise 833 — Bounded autocorrelation

## Practical question
Calculate unnormalized autocorrelation for lags 0 through 7 of an eight-sample block.

Complexity: O(N^2) for all lags; O(1) auxiliary excluding output.

Build: `gcc -std=c11 -Wall -Wextra -Werror main.c -lm -o exercise`

Run with assertions enabled. See output.txt for actual host results.
