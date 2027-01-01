# Exercise 447 — Early-exit scanning and worst-case work

**Question:** Find the first sample above a threshold and count comparisons; demonstrate first, last and absent matches.

**Solution:** See `main.c`.

**Explanation:** Best case O(1), worst case O(N). Return n as the not-found sentinel; caller provides a valid array for n elements.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
