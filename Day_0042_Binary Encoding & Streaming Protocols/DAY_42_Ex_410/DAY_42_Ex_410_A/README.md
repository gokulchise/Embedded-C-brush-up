# Exercise 410 — Canonical unsigned LEB128 decoding

Objective: Decode 300 and UINT32_MAX; reject truncated, overlong and overflowing encodings.

Explanation: Each byte carries seven payload bits; canonical encodings end without redundant high zero groups.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
