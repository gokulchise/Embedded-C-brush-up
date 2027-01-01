# Exercise 355 — Bitset rank and select for compact channel maps

## Question
Implement rank (number of set bits before index) and zero-based select (position of kth set bit) on a 32-bit channel mask.

## Explanation
Scan the fixed 32-bit domain; reject out-of-range indices and unavailable ranks.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
