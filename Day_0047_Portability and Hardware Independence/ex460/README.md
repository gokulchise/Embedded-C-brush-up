# Exercise 460 — Explicit 24-bit wire fields independent of endianness

**Question:** Encode and decode unsigned 24-bit integers in big-endian order, rejecting out-of-range inputs.

**Solution:** See `main.c`.

**Explanation:** Encode fields with shifts and masks, never by copying the native integer representation into the wire buffer.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
