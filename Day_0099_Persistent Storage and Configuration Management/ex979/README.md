# Exercise 979 — CRC-protected configuration record

## Practical question
Use CRC-16/CCITT-FALSE to protect a two-byte value. Check the standard vector and reject each single-bit corruption.

## Requirements and contract
Use initialized objects and valid pointers to the documented buffer extents; calls are serialized. No dynamic allocation. Review module.h for the public API and main.c for boundary and reference tests.

## Complexity
O(N) CRC; fixed record O(1).

## Build and verify
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise
./exercise
```

Host simulation only; no physical flash timing or power-loss guarantees.
