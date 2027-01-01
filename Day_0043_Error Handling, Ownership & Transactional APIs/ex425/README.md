# Exercise 425 — Strong failure guarantee for multi-output APIs

Objective: Decode minimum/maximum from a bounded binary record, reject invalid bounds and output aliasing.

Explanation: Compute both results into temporaries before committing; caller provides distinct valid output objects.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
