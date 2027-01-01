# Exercise 1378: Bounded network transmission progress

## Practical question and requirements
Track partial writes without skipping bytes; reject impossible backend count and require transport reconciliation. Model only, no socket driver.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
