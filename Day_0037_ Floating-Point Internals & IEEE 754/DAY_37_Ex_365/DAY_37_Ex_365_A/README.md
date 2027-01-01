# Exercise 365 — Scaled root-mean-square for bounded sensor arrays

## Question
Implement RMS for 1–256 finite float samples without overflow in the sum of squares. Reject invalid inputs transactionally.

## Explanation
Find maximum absolute magnitude, divide samples by it in double precision, average the normalized squares, then scale the square root back. An all-zero array is handled separately.

## Build
`gcc -std=c11 -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -frounding-math main.c -lm -o exercise`

Run `./exercise`. See output.txt for the recorded result.
