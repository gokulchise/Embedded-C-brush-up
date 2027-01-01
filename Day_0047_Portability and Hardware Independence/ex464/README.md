# Exercise 464 — ADC normalization across hardware resolutions

**Question:** Normalize unsigned 8-, 10-, 12- and 16-bit ADC readings to a common 0–10000 scale.

**Solution:** See `main.c`.

**Explanation:** Use each ADC resolution's full-scale code and rounded integer scaling. Normalized units are not voltage until a reference voltage or calibration is supplied.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
