# Exercise 408 — MSB-first bit writer with exact field-fit checks

Objective: Write 5 in 3 bits and 294 in 9 bits, preserve neighboring bits, reject 8 in 3 bits.

Explanation: Check fit and capacity before any write; width 32 is a separate case.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
