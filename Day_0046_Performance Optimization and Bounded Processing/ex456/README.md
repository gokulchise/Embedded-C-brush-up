# Exercise 456 — Capstone: Budgeted rolling sensor-energy monitor

**Question:** Process uint16_t sensor samples in batches of at most two; maintain a four-sample rolling sum of squares and compare with a mean-square threshold.

**Solution:** See `main.c`.

**Explanation:** Energy here means sum of squares, not physical joules. Compare sum against threshold times window length to avoid division. The alarm is valid only for a full window; processing is single-threaded.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
