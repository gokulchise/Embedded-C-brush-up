# Exercise 1349: Windowed watchdog permission

## Practical question
Classify elapsed ticks as too early, permitted or expired; window [3,10). No real watchdog hardware accessed.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
