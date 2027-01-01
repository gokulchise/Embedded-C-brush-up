# Exercise 424 — Retry decisions based on side-effect certainty

Objective: Classify definite nonexecution, uncertain completion, permanent error and success; enforce attempt budget.

Explanation: Retry uncertain completion only when repetition is explicitly safe.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
