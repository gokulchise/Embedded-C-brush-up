# Exercise 327 — Automatic object instances and recursive lifetime

Objective and requirements: Verify that simultaneously live recursive automatic objects have distinct addresses and preserve local values. Limit recursion to 4 calls.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
