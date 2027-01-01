# Exercise 415 — Incremental length-prefixed frame collector

Objective: Feed a length byte then payload bytes; reject invalid lengths and protect ready frame until consumed.

Explanation: An explicit transport reset is required after loss of framing; length alone cannot guarantee synchronization.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
