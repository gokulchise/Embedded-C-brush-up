# Exercise 349 — Explicit arithmetic right-shift semantics

## Question
Implement arithmetic right shift of signed int32_t for counts 0–31 without shifting a negative signed operand.

## Explanation
Divide in int64_t and adjust negative nonintegral quotients downward to implement floor division.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
