# Exercise 350 — Checked bit-field extraction and replacement

## Question
Extract and replace fields in a 32-bit register. Reject invalid offset, width and value; preserve other bits.

## Explanation
Validate width against 32-offset before shifting. Use a 64-bit intermediate to form a full-width mask.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
