# Exercise 351 — Multiword addition and carry propagation

## Question
Add two unsigned 64-bit values represented as two 32-bit words, returning carry-out.

## Explanation
Compute low and high sums with uint64_t intermediates and propagate the low carry.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
