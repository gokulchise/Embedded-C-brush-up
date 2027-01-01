# Exercise 466 — Capstone: Board-neutral measurement telemetry

**Question:** Build a common telemetry encoder for 10-bit and 12-bit ADC backends, normalized measurement, stable wire IDs and checksum.

**Solution:** See `main.c`.

**Explanation:** The board interface supplies resolution and a read callback. Explicit normalization and byte encoding make the frame independent of native layout. The XOR checksum is illustrative, not a security mechanism.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror main.c -o exercise`

**Verification:** Run `./exercise`; checks remain enabled with NDEBUG. See `output.txt` for recorded results.
