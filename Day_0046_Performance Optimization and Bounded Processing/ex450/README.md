# Exercise 450 — Constant-work rolling sum over a fixed window

**Question:** Maintain a rolling sum for four uint16_t samples, including startup and replacement.

**Solution:** See `main.c`.

**Explanation:** Subtract the oldest sample and add the new one. Each update uses O(1) work and O(window size) storage.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
