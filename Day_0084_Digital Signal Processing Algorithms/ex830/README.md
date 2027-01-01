# Exercise 830 — First-order IIR high-pass filter

## Practical question
Implement y=a*(previous_y+x-previous_x) with a=0.8; zero initial states.

Complexity: O(1) time and memory per sample.

Build: `gcc -std=c11 -Wall -Wextra -Werror main.c -lm -o exercise`

Run with assertions enabled. See output.txt for actual host results.
