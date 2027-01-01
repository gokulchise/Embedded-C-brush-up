# Exercise 329 — Scope, linkage and object identity

Objective and requirements: Compare internal-linkage objects with identical names across two translation units, and one shared external object.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
