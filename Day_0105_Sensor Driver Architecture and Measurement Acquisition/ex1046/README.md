# Exercise 1046 — Periodic multi-channel acquisition service

## Practical question
Three channels sampled in round-robin order, at most one read per due call, preserve last valid per channel; failures saturate; no catch-up bursts. Initialized zero state with last set to start tick. Call before full tick rollover.

## Implementation
Implement the API in `module.h` using `module.c`. Test through `main.c`. All objects must be initialized; calls are serialized; callback output is valid only upon reported success.

Complexity: O(1) per operation.

## Verification
Compile with C11 and keep assertions enabled. Run the program and compare against `output.txt`.

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -lm -o exercise
./exercise
```

Host model only; sensor-specific electrical and timing behavior is not tested.
