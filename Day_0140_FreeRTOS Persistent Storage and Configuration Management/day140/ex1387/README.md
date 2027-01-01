# Exercise 1387: Configuration cross-field validation

## Practical question and requirements
Validate low/high thresholds, sampling period and flags before publication. No side effects on invalid input.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
