# Exercise 353 — Multiword left shift with a lost-bit flag

## Question
Shift a two-word unsigned value left by 0–64 bits; report any discarded nonzero bit.

## Explanation
Use repeated single-bit shifts to avoid invalid shift counts. Propagate the top bit of the low word into the high word.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
