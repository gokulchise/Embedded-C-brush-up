# Exercise 418 — Capture errno at the failure boundary

Objective: Capture an injected POSIX-style failure errno before diagnostics change it; ignore errno on success.

Explanation: An errno value is meaningful only when the call reports failure; copy it before any other calls.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise`

Actual output is recorded in output.txt.
