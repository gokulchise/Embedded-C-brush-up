# Exercise 299 — Overflow-safe alignment of storage offsets

**Objective:** Round an offset up to a power-of-two alignment, rejecting zero, non-power-of-two, overflow and null output; preserve output on failure.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run `./exercise` with assertions enabled. See output.txt for actual host output.
