# Exercise 539 — Erased, dirty and committed slot classification

## Question / requirements
Classify a four-byte slot as erased (all FF), committed (magic, payload, checksum, marker all valid), or dirty otherwise.

## Explanation
A commit marker alone is insufficient; validate record contents too. XOR is only a simple teaching checksum.

## Build and verification
Run `cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise && ./exercise`. The included main function checks the stated cases. See output.txt for the recorded host output.
