# Exercise 988 — One-way flash programming model

## Practical question
Model eight bytes initially erased to 0xFF. Program only 1-to-0 bit transitions. Validate entire input before writing; atomicity is a model property, not hardware.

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
