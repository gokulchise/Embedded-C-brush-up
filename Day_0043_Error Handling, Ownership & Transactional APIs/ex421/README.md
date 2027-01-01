# Exercise 421 — Compensating rollback and unknown hardware state

Objective: Change two simulated registers; on second write failure attempt compensation, mark unknown on failure.

Explanation: A software rollback cannot guarantee hardware rollback. Block updates until reconciliation.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
