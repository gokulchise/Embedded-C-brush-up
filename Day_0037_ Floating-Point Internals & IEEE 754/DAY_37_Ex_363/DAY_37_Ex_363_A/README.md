# Exercise 363 — Fused multiply-add and intermediate rounding

## Question
Compare separately rounded multiplication plus addition with fmaf for a cancellation-sensitive example.

## Explanation
For a=1+2^-23, b=1-2^-23, c=-1, the exact result is -2^-46. A separately rounded product becomes 1. Volatile storage forces the intermediate rounding.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
