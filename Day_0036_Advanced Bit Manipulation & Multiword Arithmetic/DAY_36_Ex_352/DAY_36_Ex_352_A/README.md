# Exercise 352 — Multiword subtraction and borrow propagation

## Question
Subtract two 64-bit values represented by two uint32_t words; report borrow.

## Explanation
Subtract the low word modulo 2^32. Include its borrow in the high-word subtraction.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
