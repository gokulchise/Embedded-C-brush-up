# Exercise 462 — Build-time target requirements and configurable limits

**Question:** Validate octet width, target clock and channel capacity during compilation.

**Solution:** See `main.c`.

**Explanation:** Static assertions reject unsupported build settings. The clock limits are exercise policy, not a claim that every frequency is supported by a specific MCU.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
