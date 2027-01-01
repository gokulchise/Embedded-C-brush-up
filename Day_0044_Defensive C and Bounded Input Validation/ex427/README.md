# Exercise 427 — Checked size arithmetic and allocation planning

**Question:** Compute header + count * element size safely. Reject overflow and preserve output.

**Explanation:** Check multiplication before addition using SIZE_MAX. No allocation is performed.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
