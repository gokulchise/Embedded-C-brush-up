# Exercise 459 — Portable format specifiers and object sizes

**Question:** Print fixed-width integer values, size_t and ptrdiff_t using their matching format specifiers.

**Solution:** See `main.c`.

**Explanation:** Use PRIu32 and PRId32 from inttypes.h, %zu for size_t and %td for ptrdiff_t; enable format warnings.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
