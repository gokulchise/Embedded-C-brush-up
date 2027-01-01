# Exercise 1352: Bounded service recovery backoff

## Practical question
Schedule retry at 1,2,4,8,16 ticks with explicit successful recovery resetting exponent. Use wrap-safe elapsed time.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
