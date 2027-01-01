# Exercise 1369: Rolling moving average with warmup

## Practical question
Maintain four-sample moving average with running sum; reject invalid input, use actual sample count during startup.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
