# Exercise 538 — One-way programming and preflight validation

## Question / requirements
Simulate programming four bytes into erased flash. Reject any attempted 0-to-1 bit transition before altering any byte.

## Explanation
Preflight validation prevents predictable illegal writes in the model. Real flash operations can still fail or be interrupted partway through.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
