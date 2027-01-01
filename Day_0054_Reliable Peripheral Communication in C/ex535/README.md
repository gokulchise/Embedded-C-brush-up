# Exercise 535 — Duplicate request replay and conflict detection

## Question / requirements
Cache the last request ID, argument and response. Replay an exact duplicate without executing again; reject the same ID with a different argument, and older IDs.

## Explanation
A bounded replay cache uses monotonically increasing IDs within one session. It is not durable across reset; IDs must not wrap or be reused in that session.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
