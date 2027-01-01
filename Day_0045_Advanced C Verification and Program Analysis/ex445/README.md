# Exercise 445 — Sanitizer-assisted validation of checked arithmetic

**Question:** Implement checked signed 32-bit addition, subtraction and multiplication, then compare against a widened oracle at boundary values.

**Explanation:** All intermediate arithmetic fits int64_t. Reject out-of-range results before narrowing. Optional injected UB is isolated in a separate negative executable.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
