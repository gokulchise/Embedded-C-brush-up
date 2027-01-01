# Exercise 407 — MSB-first bit reader with transactional cursor

Objective: Read 3 and 9 bits from B2 60; reject overrun without changing cursor or result.

Explanation: Read bits from bit 7 toward bit 0; validate the entire range before reading.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
