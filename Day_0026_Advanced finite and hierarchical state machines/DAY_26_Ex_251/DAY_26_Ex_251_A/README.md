# Exercise 251: Dual-slot configuration and power-cut simulation

Objective: Store records in separate erase blocks and erase only inactive slot. Test each interruption boundary including cut immediately after erase.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled).

Educational host model: byte programming with 1-to-0 transitions and atomic 32-byte block erase; no physical flash testing.
