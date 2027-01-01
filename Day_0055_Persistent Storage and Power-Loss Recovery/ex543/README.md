# Exercise 543 — Append-only scanning across dirty slots

## Question / requirements
Scan five slots for the highest valid generation. Skip dirty and erased slots rather than stopping at the first gap.

## Explanation
The slot classifier is supplied by the storage layer. This example uses nonwrapping generations and assumes unique committed IDs; a deployed scanner also needs modular ordering and conflict handling.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
