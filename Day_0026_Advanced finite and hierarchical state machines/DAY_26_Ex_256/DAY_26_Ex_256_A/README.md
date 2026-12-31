# Exercise 256: Capstone: CRC-protected dual-slot configuration store

Objective: Integrate portable records, CRC, modular generations, independent erase slots and power-cut recovery. Reject invalid input, preserve previous committed record, return safe defaults if no valid slot.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled).

Educational host model: byte programming with 1-to-0 transitions and atomic 32-byte block erase; no physical flash testing.
