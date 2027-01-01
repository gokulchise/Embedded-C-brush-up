# Exercise 423 — Partial progress and status as independent results

Objective: Accept up to two bytes then report I/O failure; resume from confirmed offset without duplication.

Explanation: An error does not imply zero progress. Report confirmed acceptance and status separately.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
