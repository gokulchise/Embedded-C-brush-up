# Exercise 1091 — Coulomb counter with remainder

## Practical question
Accumulate charge in microampere-hours from positive mA and milliseconds (divide mA-ms by 3600). Preserve fractional remainder; reject uint64 overflow.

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
