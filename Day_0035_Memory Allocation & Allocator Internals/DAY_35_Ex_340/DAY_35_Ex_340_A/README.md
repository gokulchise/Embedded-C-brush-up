# Exercise 340 — Aligned bump allocator over allocated storage

Objective and requirements: Create an arena backed by malloc. Return aligned, nonoverlapping slices; reject unsupported alignment and capacity exhaustion; reset as one lifetime domain.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
