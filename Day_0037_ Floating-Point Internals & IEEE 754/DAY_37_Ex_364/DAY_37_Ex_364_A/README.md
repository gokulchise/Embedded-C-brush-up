# Exercise 364 — Avoid intermediate overflow with hypotf

## Question
Calculate a vector magnitude for two large finite float components without overflowing the intermediate squares.

## Explanation
hypotf computes the Euclidean norm without undue intermediate overflow or underflow, when the true result is representable.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
