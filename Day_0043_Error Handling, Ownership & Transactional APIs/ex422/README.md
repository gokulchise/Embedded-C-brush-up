# Exercise 422 — Explicit ownership transfer with a move contract

Objective: Move a heap buffer to an empty owner; reject occupied destination and self-move.

Explanation: Transfer ownership only on success; invalidate source after move; stale aliases remain forbidden.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
