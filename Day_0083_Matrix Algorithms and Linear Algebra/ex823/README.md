# Exercise 823 — Gaussian elimination with partial pivoting

## Practical question
Solve a bounded 3x3 system using row swaps and pivot threshold 1e-10; preserve result on failure. Inputs finite and magnitude <= 1000.

Complexity: O(N^3) time, O(N^2) working storage.

Build: `gcc -std=c11 -Wall -Wextra -Werror main.c -lm -o exercise`

Run with assertions enabled. See output.txt for actual host results.
