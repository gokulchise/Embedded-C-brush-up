# Exercise 1070 — Stepper phase sequence

## Practical question
Generate logical full-step two-coil phase sequence for either direction. No bridge gate control; phase codes only.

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
