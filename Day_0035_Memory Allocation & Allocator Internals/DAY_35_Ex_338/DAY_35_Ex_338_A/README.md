# Exercise 338 — Over-aligned allocation and size rounding

Objective and requirements: Round byte counts safely for aligned_alloc; test 64-byte alignment on the host, and reject invalid alignments and overflow.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
