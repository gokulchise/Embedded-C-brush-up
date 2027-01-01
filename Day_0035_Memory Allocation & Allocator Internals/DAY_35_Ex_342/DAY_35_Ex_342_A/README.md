# Exercise 342 — Contiguous allocation and external fragmentation

Objective and requirements: Measure total free blocks and largest free run in a fixed bitmap. Demonstrate failure when total capacity is sufficient but contiguous space is not.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
