# Exercise 428 — Bounds-first copy with hostile offsets

**Question:** Copy a subrange into a bounded destination; support overlap and reject invalid offsets.

**Explanation:** Validate offset before subtraction; memmove supports overlap. Both extents must describe actual storage.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
