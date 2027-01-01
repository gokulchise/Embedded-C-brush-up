# Exercise 454 — Power-of-two circular indexing and mask equivalence

**Question:** Verify that modulo and mask indexing agree for power-of-two capacities, including counter wrap.

**Solution:** See `main.c`.

**Explanation:** For nonzero power-of-two capacities, x % cap equals x & (cap-1). A wrapped unsigned counter remains suitable for power-of-two indexing.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
