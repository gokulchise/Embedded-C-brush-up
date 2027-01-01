# Exercise 1074 — PI controller with conditional integration

## Practical question
Compute fixed-step PI duty in per mille; integral limited 0–1000, conditional integration prevents growth into saturation. Error range ±1000, kp/ki 0–10.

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
