# Exercise 339 — Reallocation and offset-based references

Objective and requirements: Resize a heap buffer with realloc while retaining offsets rather than derived pointers; reject shrinking below the referenced extent.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
