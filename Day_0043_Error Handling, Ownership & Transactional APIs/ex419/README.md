# Exercise 419 — Layered error context without losing the cause

Objective: Propagate timeout through driver, service and application layers while preserving native cause.

Explanation: Attach bounded context entries while retaining the original cause.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
