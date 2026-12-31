# Exercise 250: Commit marker and interrupted single-slot writes

Objective: Write the commit marker only after payload and CRC. Simulate cuts before every byte. A single-slot design cannot preserve an erased old record.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled).

Educational host model: byte programming with 1-to-0 transitions and atomic 32-byte block erase; no physical flash testing.
