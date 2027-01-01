# Exercise 1043 — Timestamped measurement freshness

## Practical question
Return a cached measurement only when valid and age is within limit; assume observations less than one full tick wrap.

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
