# Exercise 461 — Stable wire identifiers versus native enum representation

**Question:** Translate native command enum values to fixed protocol identifiers and back.

**Solution:** See `main.c`.

**Explanation:** Explicit IDs remain stable even if the compiler changes the enum representation. Do not serialize a native enum by copying its bytes.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
