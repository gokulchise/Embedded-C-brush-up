# Exercise 411 — ZigZag mapping for signed variable-length values

Objective: Map signed integers to unsigned codes and reverse the mapping, including INT32_MIN/MAX.

Explanation: Use widened negation for INT32_MIN; no signed left shift is needed.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
