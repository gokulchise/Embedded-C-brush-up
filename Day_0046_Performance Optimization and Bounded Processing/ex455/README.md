# Exercise 455 — Precomputed configuration with transactional refresh

**Question:** Precompute calibration coefficients when configuration changes; reject invalid refresh without altering previous coefficients.

**Solution:** See `main.c`.

**Explanation:** Validate parameters and calculate derived coefficients once before committing. The conversion represents (2*raw+offset)*gain.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
