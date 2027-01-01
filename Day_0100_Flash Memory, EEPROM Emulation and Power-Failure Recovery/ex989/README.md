# Exercise 989 — Interrupted flash programming

## Practical question
Simulate programming a four-byte record with a cut after k complete byte operations. Return the exact programmed prefix.

## Requirements and contract
Use initialized objects and valid pointers to the documented buffer extents; calls are serialized. No dynamic allocation. Review module.h for the public API and main.c for boundary and reference tests.

## Complexity
O(N) time.

## Build and verify
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise
./exercise
```

Host simulation only; no physical flash timing or power-loss guarantees.
