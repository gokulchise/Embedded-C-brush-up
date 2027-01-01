# Exercise 1084 — Bounded squared-current accumulator

## Practical question
Accumulate modeled excess I squared per sample above reference 10, cool by 20 below reference, saturate at 1000. Educational thermal proxy, not a calibrated I2t protection law.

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
