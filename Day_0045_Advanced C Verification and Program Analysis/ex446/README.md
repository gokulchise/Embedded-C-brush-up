# Exercise 446 — Capstone: Model-based regression of a diagnostic latch

**Question:** Implement an active/latched diagnostic fault with 3 consecutive bad samples for assertion, 2 good samples for recovery, and explicit clear only while inactive. Exhaustively compare 6-event sequences against an independent history-based model.

**Explanation:** Implementation uses saturating run counters; oracle inspects recent sample history. CLEAR and TICK are not samples and do not advance qualification.

Build and run: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o exercise && ./exercise`
