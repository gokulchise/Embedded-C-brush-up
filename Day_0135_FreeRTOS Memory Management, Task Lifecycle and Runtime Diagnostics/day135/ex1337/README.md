# Exercise 1337: Checked static stack sizing

## Practical question
Convert requested bytes to StackType_t words, rounded upward; reject zero and overflow; preserve output on rejection.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
