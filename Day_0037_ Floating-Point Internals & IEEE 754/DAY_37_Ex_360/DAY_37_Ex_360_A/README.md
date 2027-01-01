# Exercise 360 — Signed zero and explicit normalization policy

## Question
Detect negative zero and normalize any floating-point zero to positive zero before publishing data. Preserve nonzero finite values.

## Explanation
Both signed zeros compare equal but signbit distinguishes them; normalization is a deliberate interface policy.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
