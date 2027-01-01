# Exercise 1359: Request correlation and stale response rejection

## Practical question
Accept only a matching in-flight identifier, never reuse a generation in the current instance.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
