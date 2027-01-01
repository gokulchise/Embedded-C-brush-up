# Exercise 452 — Resumable processing with a per-call work budget

**Question:** Sum seven samples using at most three elements per call; ensure zero-budget calls make no progress.

**Solution:** See `main.c`.

**Explanation:** Store the next index and partial sum. The input remains alive and unchanged until completion; this demonstration has a fixed bounded input.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
