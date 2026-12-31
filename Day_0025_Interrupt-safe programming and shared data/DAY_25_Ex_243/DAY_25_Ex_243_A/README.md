# Exercise 243: Open-addressed hash map with tombstones

Objective: Implement fixed-capacity integer-key map using linear probing. Preserve probe chains after deletion and reuse tombstones; operations bounded by capacity.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

Run: `./exercise` (keep assertions enabled).
