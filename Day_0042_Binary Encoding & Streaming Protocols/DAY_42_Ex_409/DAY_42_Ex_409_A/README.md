# Exercise 409 — Packed pairs of signed 12-bit samples

Objective: Encode and decode -365 and 1250 in three bytes; check all 4096 values in both positions.

Explanation: Mask the signed input to 12 bits and decode via subtraction rather than implementation-defined narrowing.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
