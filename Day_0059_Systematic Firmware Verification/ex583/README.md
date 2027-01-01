# Exercise 583 — Reproducible generated test sequences

## Question
Generate deterministic test inputs with a fixed seed, compare a saturating decrement with a reference and show how to replay the same generated cases.

## Explanation
Generated testing extends coverage beyond hand-selected cases, but a failing input must be reproducible. A fixed unsigned 32-bit linear congruential generator uses defined modulo arithmetic. Capture the initial seed, generator algorithm and failing iteration. Here generated pairs exercise a saturating unsigned subtraction. The independent reference computes a widened signed difference and clips negative results to zero. Boundary examples should still be included explicitly.

## Verification
Compile with assertions enabled. See output.txt for recorded host output.

Source: original C_Mastery_Day_59.pdf, numbered code listings.
