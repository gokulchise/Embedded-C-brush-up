# Exercise 1072 — Encoder speed estimation

## Practical question
Compute rounded RPM from count difference, pulses per revolution, and elapsed milliseconds; bound output and reject zero denominator.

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
