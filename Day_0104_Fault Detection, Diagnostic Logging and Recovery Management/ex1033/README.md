# Exercise 1033: Bounded recovery backoff

## Practical question
Attempt recovery at elapsed deadlines 2, 4 and 8 ticks after previous failure. Stop after three failed attempts; never spin or catch up.

## Complexity
O(1) per poll.

## Contract
Use initialized objects and serialized calls. Ticks are monotonic modulo 2^32; observe before a full counter wrap. Hardware effects are modeled only. See main.c for boundary tests.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise` and compare with output.txt. Keep assertions enabled.
