# Exercise 1068 — Timer divider selection

## Practical question
Find prescaler in 1–256 and period in 1–65536 minimizing absolute frequency error in integer rounded hertz. Tie favors smaller prescaler. Model only.

## Answer
`module.h` defines the API; `module.c` implements it; `main.c` verifies the requirements. Start with initialized objects and serialize calls.

## Complexity
O(256) divider search, constant storage.

## Verification
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -lm -o exercise
./exercise
```
Keep assertions enabled. Compare with `output.txt`. Host-side logical models only; no actual actuator or motor hardware testing.
