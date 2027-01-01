# Exercise 344 — Allocator metadata invariants and corruption checks

Objective and requirements: Validate metadata for a bounded run allocator: start tags encode run length and interior blocks use a continuation tag.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
