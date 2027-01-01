# Exercise 1075 — PID derivative on measurement

## Practical question
Fixed-step PD plus bounded integral state; derivative uses measurement difference to avoid setpoint kick. All input magnitudes ≤1000. Gains fixed 2,1,1. Reset before use.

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
