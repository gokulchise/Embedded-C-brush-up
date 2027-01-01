# Exercise 986 — Capstone: versioned persistent configuration service

## Practical question
Encode version 1, threshold and period with CRC16. Restore valid records or report failure without changing RAM configuration. Use a separate restore decision for defaults.

## Requirements and contract
Use initialized objects and valid pointers to the documented buffer extents; calls are serialized. No dynamic allocation. Review module.h for the public API and main.c for boundary and reference tests.

## Complexity
O(1) fixed seven-byte record.

## Build and verify
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise
./exercise
```

Host simulation only; no physical flash timing or power-loss guarantees.
