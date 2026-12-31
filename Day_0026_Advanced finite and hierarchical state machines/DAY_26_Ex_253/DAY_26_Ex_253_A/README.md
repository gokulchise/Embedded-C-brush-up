# Exercise 253: Rotating erase blocks and wear accounting

Objective: Rotate successive configuration writes through four blocks and count erase operations. Educational distribution strategy, not a complete wear-leveling controller.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled).

Educational host model: byte programming with 1-to-0 transitions and atomic 32-byte block erase; no physical flash testing.
