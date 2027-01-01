# Exercise 1096 — Integrated energy monitor and low-power admission

## Practical question
Sample nonnegative power in microwatts, using zero-order hold for previous sample over elapsed milliseconds. Reject invalid sample or gap >1000 ms; invalidate baseline to avoid integrating unknown intervals. Energy remains valid for covered intervals only. Sleep requires valid baseline, no pending work/leases, and enough time until next sample. No actual sleep or power hardware.

## Answer
`module.h` defines the public API; `module.c` implements it; `main.c` verifies its behavior. Initialize state to zero unless specified. Call with valid pointers and serialized execution; do not mutate internal state directly. Tick inputs must be chronological modulo uint32 and observed before a full rollover.

## Complexity
O(1) per invocation and constant auxiliary space.

## Verification
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -lm -o exercise
./exercise
```
Keep assertions enabled. Compare with `output.txt`. All power-stage values are illustrative logical models, not validated hardware settings.
