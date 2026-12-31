# Exercise 302 — Semantic equality versus object-byte equality

**Objective:** Compare meaningful members rather than padding. Show why memcmp is not a general semantic struct comparator.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Run `./exercise` with assertions enabled. See output.txt for actual host output.
