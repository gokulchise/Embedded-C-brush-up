# Exercise 249: Generation counters and selecting the newest record

Objective: Select the newest committed record using modular 32-bit generation comparison. Reject half-range ambiguity and conflicting equal generations.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled).

Educational host model: byte programming with 1-to-0 transitions and atomic 32-byte block erase; no physical flash testing.
