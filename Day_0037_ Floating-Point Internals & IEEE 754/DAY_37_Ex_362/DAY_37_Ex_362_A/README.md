# Exercise 362 — Explore subnormal values and gradual underflow

## Question
Inspect the smallest normal and subnormal positive float. Show that halving FLT_MIN produces a nonzero subnormal on a gradual-underflow host.

## Explanation
Subnormals have exponent bits zero and nonzero fraction, allowing magnitudes below the smallest normal number at reduced precision.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
