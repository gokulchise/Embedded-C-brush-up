# Exercise 996 — Capstone: power-cut-tolerant dual-slot configuration store

## Practical question
Maintain one committed configuration while erasing and programming the other slot. A seven-byte record uses generation, value, CRC16 and a final commit marker. Simulate cuts before or after atomic erase and each byte program. Reject conflicting generations and out-of-range values. Slots represent separate erase units, not adjacent physical bytes.

## Requirements and contract
Use initialized objects and valid pointers to the documented buffer extents; calls are serialized. No dynamic allocation. Review module.h for the public API and main.c for boundary and reference tests.

## Complexity
O(SLOT) time, O(SLOT) temporary bytes.

## Build and verify
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise
./exercise
```

Host simulation only; no physical flash timing or power-loss guarantees.
