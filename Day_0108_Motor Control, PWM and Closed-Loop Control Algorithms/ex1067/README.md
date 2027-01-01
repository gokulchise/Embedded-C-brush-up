# Exercise 1067 — PWM compare conversion

## Practical question
Convert per-mille duty to compare count for edge-aligned upcounting PWM; model permits CCR=ARR+1 for 100% where register width permits.

## Answer
`module.h` defines the API; `module.c` implements it; `main.c` verifies the requirements. Start with initialized objects and serialize calls.

## Complexity
O(1) per operation, constant storage.

## Verification
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -lm -o exercise
./exercise
```
Keep assertions enabled. Compare with `output.txt`. Host-side logical models only; no actual actuator or motor hardware testing.
