# Exercise 540 — Modular record generations and ambiguity

## Question / requirements
Compare unsigned 32-bit generations using modular half-range ordering; explicitly report equal and ambiguous cases.

## Explanation
The comparison assumes valid records differ by less than half the counter range. Ambiguous or inconsistent generations require a recovery policy.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
