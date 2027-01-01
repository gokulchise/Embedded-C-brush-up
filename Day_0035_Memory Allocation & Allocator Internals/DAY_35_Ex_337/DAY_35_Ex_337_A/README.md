# Exercise 337 — Checked flexible-array allocation

Objective and requirements: Allocate a variable-length measurement packet with checked size calculation, initialized length and elements, and overflow rejection.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
