# Exercise 347 — Width-aware masks without invalid shifts

## Question
Implement mask(width,out) for widths 0–32. Reject invalid widths without changing output. Test every valid width.

## Explanation
Handle 32 separately: shifting a 32-bit value by 32 is undefined.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
