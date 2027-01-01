# Exercise 1373: Control release overrun monitoring

## Practical question
Track lateness relative to scheduled release; count missed deadlines with saturation. Use modular elapsed time.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
