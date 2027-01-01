# Exercise 448 — Lookup tables and compact channel calibration

**Question:** Use a compact channel map to select per-channel gain and offset; reject absent channels and overflow.

**Solution:** See `main.c`.

**Explanation:** A direct map gives constant-work lookup; the calibration table contains only enabled channels.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
