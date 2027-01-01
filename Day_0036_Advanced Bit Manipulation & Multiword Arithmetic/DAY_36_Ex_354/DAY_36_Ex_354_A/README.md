# Exercise 354 — Widened multiplication using partial products

## Question
Multiply two uint32_t operands using four 16-bit partial products to obtain a 64-bit result.

## Explanation
Split operands into 16-bit halves; shift cross products into position. Each partial multiplication fits uint32_t.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
