# Exercise 255: Dirty-state tracking and debounced persistence

Objective: Save only changed configurations after a quiet interval of 100 ms. Retain dirty flag on failure. Wrap-safe tick arithmetic.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled).

Educational host model: byte programming with 1-to-0 transitions and atomic 32-byte block erase; no physical flash testing.
