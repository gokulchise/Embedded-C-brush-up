# Exercise 991 — Dual-slot generation recovery

## Practical question
Select the newest committed record, handling generation wrap, invalid records, half-range ambiguity and same-generation conflict. Assumes records are less than half a generation space apart.

## Requirements and contract
Use initialized objects and valid pointers to the documented buffer extents; calls are serialized. No dynamic allocation. Review module.h for the public API and main.c for boundary and reference tests.

## Complexity
O(1).

## Build and verify
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise
./exercise
```

Host simulation only; no physical flash timing or power-loss guarantees.
