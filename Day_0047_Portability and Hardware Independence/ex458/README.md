# Exercise 458 — Portable widening before narrow multiplication

**Question:** Multiply two uint16_t values without relying on the width of int or its promotions.

**Solution:** See `main.c`.

**Explanation:** Cast operands before multiplying, not the result. The maximum unsigned 16-bit product fits uint32_t.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
