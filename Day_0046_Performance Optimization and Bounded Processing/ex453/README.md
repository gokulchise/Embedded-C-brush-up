# Exercise 453 — Array of structures versus structure of arrays

**Question:** Compare storage layouts and verify equivalent column-wise sensor calculations.

**Solution:** See `main.c`.

**Explanation:** AoS groups fields by record; SoA groups same-type fields together. Size and performance depend on ABI, access patterns and target; no speed benchmark is claimed.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
