# Exercise 1357: Typed peripheral request validation

## Practical question
Validate bus address, operation, length and nonzero request ID. No hardware side effects.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
