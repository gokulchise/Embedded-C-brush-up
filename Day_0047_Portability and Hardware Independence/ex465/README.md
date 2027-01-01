# Exercise 465 — Capability-aware hardware abstraction interface

**Question:** Create an optional temperature and voltage reader interface; validate capabilities and callbacks before attempting access.

**Solution:** See `main.c`.

**Explanation:** Expose capabilities explicitly. A supported operation must also have a compatible callback; preserve output if the callback reports failure.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
