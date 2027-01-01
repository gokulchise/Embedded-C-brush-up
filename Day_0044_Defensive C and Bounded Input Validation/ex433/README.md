# Exercise 433 — Resource admission with independent byte and job quotas

**Question:** Admit jobs under 16-byte and 3-job limits; release using an active slot ID.

**Explanation:** Check both quotas before committing. IDs are valid only until release; no stale-handle protection.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
