# Exercise 1392: Flash one-to-zero programming model

## Practical question and requirements
Simulate one-byte flash programming; reject attempts to restore zero bits to one without erase. Atomic byte model only.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
