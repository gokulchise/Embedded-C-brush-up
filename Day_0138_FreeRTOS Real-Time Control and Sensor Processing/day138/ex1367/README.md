# Exercise 1367: Timestamped ADC sample validation

## Practical question
Reject invalid ADC, stale timestamps or invalid channel; age limit 8 ticks exclusive.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
