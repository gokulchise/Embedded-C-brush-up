# Exercise 1344: Task release latency metrics

## Practical question
Track count, maximum and total lateness in ticks; reject ambiguous modular ages and accumulator exhaustion transactionally.

## Verification
Executable host checks: assertions and recorded output. No real kernel scheduling or hardware timing verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume elapsed time shorter than a full counter cycle.
