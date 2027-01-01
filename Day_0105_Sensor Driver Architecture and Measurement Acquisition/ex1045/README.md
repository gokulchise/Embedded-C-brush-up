# Exercise 1045 — Bounded acquisition retry

## Practical question
Read at most three times with separate foreground invocations; publish only valid samples.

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
