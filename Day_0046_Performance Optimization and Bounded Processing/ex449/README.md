# Exercise 449 — Sparse bitmask processing with set-bit removal

**Question:** Visit each set bit of a 32-bit mask using lowest-set-bit removal; test every 16-bit mask.

**Solution:** See `main.c`.

**Explanation:** Unsigned negation isolates the least-significant set bit; mask & (mask-1) removes it. Work is proportional to population count, not mask width.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
