# Exercise 1052 — Fixed-point IIR low-pass

## Practical question
Q8 internal state, alpha 1/4, initialize with first sample. Output rounded counts; internal division truncates toward zero.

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
