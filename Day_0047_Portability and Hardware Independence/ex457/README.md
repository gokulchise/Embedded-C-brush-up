# Exercise 457 — Plain char signedness and binary octets

**Question:** Inspect whether plain char is signed; use uint8_t for binary data and verify under both GCC char modes.

**Solution:** See `main.c`.

**Explanation:** Plain char signedness is implementation-defined. Use uint8_t for octets when available and unsigned char for examining object representations.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
