# Exercise 1383: Network keepalive supervision

## Practical question and requirements
Model idle keepalive trigger and outstanding ping timeout; only confirmed transmit arms ping timeout. Use modular time.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
