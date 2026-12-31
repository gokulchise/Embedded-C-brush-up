# Exercise 252: Versioned record migration and safe defaults

Objective: Migrate a legacy version-0 record (interval stored in seconds) to milliseconds after validating CRC and fields. Use safe disabled defaults for invalid data.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled).

Educational host model: byte programming with 1-to-0 transitions and atomic 32-byte block erase; no physical flash testing.
