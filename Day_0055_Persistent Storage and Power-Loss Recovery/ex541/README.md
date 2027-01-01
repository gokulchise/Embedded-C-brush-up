# Exercise 541 — Versioned record codec with integrity validation

## Question / requirements
Encode a 6-byte configuration record: magic, version, 16-bit big-endian period, CRC-8, commit byte. Accept periods 10–1000. Reject every single-bit corruption.

## Explanation
Explicit encoding avoids native structure padding and byte order dependence. CRC-8 detects these test corruptions but does not authenticate the data.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
