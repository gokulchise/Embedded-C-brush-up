# Exercise 1076 — Closed-loop motor speed supervisor capstone

## Practical question
Use fixed-period proportional-integral control and explicit start/stop/reset. Missing or invalid speed feedback latches fault and commands zero. Duty 0–1000, speed 0–1000 modeled RPM; gains Kp=2, Ki=1 per sample. No physical motor safety guarantee.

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
