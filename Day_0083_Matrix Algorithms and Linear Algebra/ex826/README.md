# Exercise 826 — Capstone: Three-axis affine sensor calibration

## Practical question
Apply a validated 3x3 calibration matrix and bias to three raw signed sensor counts. Reject invalid coefficients and out-of-range inputs without changing output. This is an affine transform, not automatic calibration fitting.

Complexity: O(D^2) time, O(D) scratch; D=3.

Build: `gcc -std=c11 -Wall -Wextra -Werror main.c -lm -o exercise`

Run with assertions enabled. See output.txt for actual host results.
