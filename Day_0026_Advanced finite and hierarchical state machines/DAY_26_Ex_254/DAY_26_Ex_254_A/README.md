# Exercise 254: Append-only diagnostic journal and recovery scan

Objective: Append 4-byte diagnostic entries (code, value, XOR check, commit marker) to erased slots. Skip torn entries; never overwrite programmed bytes.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled).

Educational host model: byte programming with 1-to-0 transitions and atomic 32-byte block erase; no physical flash testing.
