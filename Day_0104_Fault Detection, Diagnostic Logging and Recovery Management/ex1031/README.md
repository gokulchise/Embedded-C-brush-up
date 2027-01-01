# Exercise 1031: Per-fault diagnostic rate limiter

## Practical question
Admit first report per fault, then one per five elapsed ticks. Count suppressed requests with saturation.

## Complexity
O(1).

## Contract
Use initialized objects and serialized calls. Ticks are monotonic modulo 2^32; observe before a full counter wrap. Hardware effects are modeled only. See main.c for boundary tests.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise` and compare with output.txt. Keep assertions enabled.
