# Exercise 413 — CRC-8 lookup table versus bitwise recurrence

Objective: Generate CRC-8 polynomial 0x07 table; compare all state/byte pairs and check 123456789.

Explanation: A table replaces eight bitwise iterations per byte; initial value and final XOR are zero.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
