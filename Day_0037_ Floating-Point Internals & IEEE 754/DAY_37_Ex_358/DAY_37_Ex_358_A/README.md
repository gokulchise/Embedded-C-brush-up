# Exercise 358 — Classify raw IEEE 754 words before conversion

## Question
Classify raw binary32 words as zero, subnormal, normal, infinity or NaN without performing floating-point operations.

## Explanation
Classify using the exponent and fraction fields; avoid materializing signaling NaNs.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
