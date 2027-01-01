# Exercise 1066 — Actuator supervisor capstone

## Practical question
Model actuator requests with duty ramp, fault inhibit and explicit reset then start. Output is a logical command, not a safety-rated driver. Each call changes duty by at most 100 except stop/fault, which force zero.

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
