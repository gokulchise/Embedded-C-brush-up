# Exercise 533 — Capped exponential retry backoff

## Question / requirements
Start at 100 ms; double after each retry up to 800 ms, with five retry delays total. Reject exhausted budget.

## Explanation
Cap before multiplying to avoid overflow. Retry only operations whose side effects are known or safe to repeat.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
