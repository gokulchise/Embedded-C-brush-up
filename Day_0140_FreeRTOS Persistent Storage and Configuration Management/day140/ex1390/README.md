# Exercise 1390: Configuration compare-and-swap publication

## Practical question and requirements
Single owner checks expected revision before updating; reject stale updates or exhausted revision, never wrap.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
