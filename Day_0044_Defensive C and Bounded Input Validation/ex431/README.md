# Exercise 431 — Reserved bits and semantic validation of wire flags

**Question:** Validate enabled, automatic and manual flags; reject reserved bits and contradictory modes.

**Explanation:** Only bits 0–2 are defined. Enabled must have exactly one mode; disabled must have neither.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
