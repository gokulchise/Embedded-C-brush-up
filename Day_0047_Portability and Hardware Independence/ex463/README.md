# Exercise 463 — Ceiling conversion from milliseconds to target ticks

**Question:** Convert a requested delay into ticks, rounding up and rejecting overflow and zero clock rate.

**Solution:** See `main.c`.

**Explanation:** Use quotient plus remainder instead of adding 999 to a potentially maximal product. Quantized ticks do not account for scheduling jitter or timer phase.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
