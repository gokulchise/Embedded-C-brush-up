# Exercise 316 — Capstone: Bounded interleaved sample processor

**Question:** Implement a zero-copy read-only interleaved uint16_t sample view and compute rounded per-channel averages. Check layout and channel indices, preserve output on invalid input, and test all 1,024 two-sample combinations in both channel positions.

**Explanation:** The sample view stores a pointer, capacity, frame count and channel count. Validate frames <= capacity/channels and a uint64_t sum bound before indexing. Compute round-to-nearest (ties up) with quotient and remainder, avoiding addition overflow. Caller guarantees actual array extent and lifetime.

**Build:** `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

**Run:** `./exercise`

See `output.txt` for actual verification output.
