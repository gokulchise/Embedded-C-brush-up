# Exercise 1351: Boot reset streak and degraded mode

## Practical question
Count consecutive unhealthy boots up to 3; enter degraded mode at 3; only explicit healthy milestone clears count. Persistent storage is outside this example.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
