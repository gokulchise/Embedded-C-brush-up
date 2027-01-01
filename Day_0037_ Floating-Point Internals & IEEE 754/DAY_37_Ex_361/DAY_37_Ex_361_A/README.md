# Exercise 361 — Control rounding with the floating-point environment

## Question
Use the floating-point environment to round 2.5 and -2.5 with all four supported rounding modes; restore the original environment.

## Explanation
Use nearbyint with the active rounding mode; volatile input and -frounding-math support the experiment on GCC. Save and restore the environment.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
