# Exercise 1376: Integrated real-time sensor control supervisor

## Practical question
Single task owns controller, processes timestamped ADC from queue, computes hysteresis, inhibits on invalid or stale data; explicit healthy reset and restart. Logical output only.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
