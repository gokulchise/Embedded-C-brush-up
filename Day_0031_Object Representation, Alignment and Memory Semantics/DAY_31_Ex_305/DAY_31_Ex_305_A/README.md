# Exercise 305 — Overlap-safe in-place buffer compaction

**Objective:** Remove a validated prefix from a bounded byte buffer using memmove; preserve contents and length for invalid requests.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run `./exercise` with assertions enabled. See output.txt for actual host output.
