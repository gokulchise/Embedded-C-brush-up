# Exercise 348 — Portable sign extension of variable-width fields

## Question
Decode a two’s-complement field of width 1–32 into int32_t. Reject high bits outside the field.

## Explanation
Use 64-bit subtraction of 2^width when the sign bit is set, avoiding implementation-defined narrowing.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
