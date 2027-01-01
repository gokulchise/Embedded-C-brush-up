# Exercise 435 — Binary diagnostic rendering without control characters

**Question:** Render arbitrary binary bytes as uppercase hex text separated by spaces.

**Explanation:** Preflight 3*n bytes including NUL for nonempty input. Source and destination must not overlap.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
