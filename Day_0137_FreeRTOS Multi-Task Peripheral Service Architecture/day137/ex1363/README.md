# Exercise 1363: I2C retry admission with uncertain side effects

## Practical question
Retry read-only requests after transient error, or writes only when no side effect is confirmed. Bound to three attempts.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
