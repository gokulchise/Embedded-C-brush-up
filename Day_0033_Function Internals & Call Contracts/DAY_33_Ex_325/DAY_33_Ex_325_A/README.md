# Exercise 325 — Explicit continuation and resumable computation

**Question:** Sum a bounded array in budgeted iterations without recursion or blocking. Preserve an explicit continuation state and publish the result only after completion.

**Explanation:** The continuation stores the next index, partial sum and completion state. The caller keeps the input valid and unchanged until completion. The work budget counts elements, not exact execution time.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
