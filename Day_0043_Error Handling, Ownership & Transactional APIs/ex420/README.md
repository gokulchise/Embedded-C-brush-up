# Exercise 420 — Primary failure and secondary cleanup diagnostics

Objective: Capture acquisition/operation failure and cleanup failure independently.

Explanation: Do not overwrite the primary cause with the later cleanup status.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
