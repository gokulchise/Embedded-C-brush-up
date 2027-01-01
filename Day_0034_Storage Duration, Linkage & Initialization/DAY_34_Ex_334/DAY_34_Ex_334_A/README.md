# Exercise 334 — Static storage and executable section inspection

Objective and requirements: Inspect initialized, zero-initialized and const global storage with nm and readelf; verify initial values.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
