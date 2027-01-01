# Exercise 357 — Inspect binary32 sign, exponent and fraction

## Question
Inspect the IEEE 754 binary32 fields of -13.25f using memcpy. Verify the assumed host representation.

## Explanation
A binary32 word contains one sign bit, eight exponent bits and 23 fraction bits. No pointer type-punning is used.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
