# Exercise 1094 — Earliest wake deadline

## Practical question
Compute minimum remaining delay from a set of up to four relative timers. Timers use elapsed uint32 arithmetic, durations <= half range, checked before a full wrap. No active timer returns configured maximum.

## Answer
`module.h` defines the public API; `module.c` implements it; `main.c` verifies its behavior. Initialize state to zero unless specified. Call with valid pointers and serialized execution; do not mutate internal state directly. Tick inputs must be chronological modulo uint32 and observed before a full rollover.

## Complexity
O(N) time, O(1) auxiliary space; N <= 4.

## Verification
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -lm -o exercise
./exercise
```
Keep assertions enabled. Compare with `output.txt`. All power-stage values are illustrative logical models, not validated hardware settings.
