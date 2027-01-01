# Exercise 1380: Connection state and bounded reconnect backoff

## Practical question and requirements
On failure schedule retry at 1,2,4,8,16 ticks, saturated; reset exponent on connection. Use unsigned modular time.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
