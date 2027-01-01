# Exercise 335 — Explicit reset domains and retained-state validation

Objective and requirements: Simulate cold/warm resets. Retain a bounded boot counter only when magic and integrity fields validate; reset volatile state every boot.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread *.c -o exercise`

Run: `./exercise` (keep assertions enabled). See main.c for full solution and tests.
