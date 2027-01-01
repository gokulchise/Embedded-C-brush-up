# Exercise 1381: Bounded offline telemetry queue

## Practical question and requirements
Queue inline messages in static FreeRTOS storage; reject newest on full, preserve head until confirmed delivery. No persistent guarantee.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
