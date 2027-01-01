# Exercise 1343: Runtime counter delta and CPU load

## Practical question
Use modular 32-bit runtime counter differences; compute busy utilization in per mille, rejecting zero elapsed or impossible busy duration.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
