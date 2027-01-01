# Exercise 324 — Nested callback calls and reentrancy policy

**Question:** Implement a synchronous callback dispatcher that permits a nested dispatch to a separate dispatcher instance but rejects recursive dispatch to the same instance.

**Explanation:** A per-instance busy flag blocks reentry while executing callbacks. This is a single-threaded policy, not a concurrency lock. Contexts must remain valid and callbacks must return normally.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
