# Exercise 1371: Fixed-point low-pass filter

## Practical question
Q8 state, alpha 1/4, signed division truncates toward zero. First sample initializes filter.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
