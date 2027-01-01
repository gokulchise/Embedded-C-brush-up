# Exercise 332 — Compound literals and storage duration

Objective and requirements: Use a file-scope compound literal and a block-scope compound literal only during their valid lifetimes. Copy a value for retention.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
