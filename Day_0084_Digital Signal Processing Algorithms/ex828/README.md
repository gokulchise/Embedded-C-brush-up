# Exercise 828 — Rolling moving-average filter

## Practical question
Maintain a four-sample rolling sum using circular indexing; publish startup average over actual count. Inputs int16_t.

Complexity: O(1) per sample; O(W) storage.

Build: `gcc -std=c11 -Wall -Wextra -Werror main.c -lm -o exercise`

Run with assertions enabled. See output.txt for actual host results.
