# Exercise 330 — Static initializers and address constants

Objective and requirements: Initialize static lookup entries from addresses of static objects and functions; verify pointer offset and dispatch.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
