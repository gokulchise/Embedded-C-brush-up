# Exercise 247: Flash programming model and erase boundaries

Objective: Simulate 4 erase blocks of 32 bytes. Enforce 1-to-0 programming and preserve adjacent blocks.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled).

Educational host model: byte programming with 1-to-0 transitions and atomic 32-byte block erase; no physical flash testing.
