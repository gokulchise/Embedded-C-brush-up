# Exercise 434 — Defensive validation of backend progress reports

**Question:** Validate a backend accepted-byte count before advancing transmission progress.

**Explanation:** Reject impossible counts and unknown status codes. A partial I/O error can still report valid accepted bytes.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
