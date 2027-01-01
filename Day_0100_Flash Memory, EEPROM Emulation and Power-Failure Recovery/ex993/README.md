# Exercise 993 — Copy-before-erase journal compaction

## Practical question
Transfer the latest committed record to a separate erased destination, verify, and only then erase the source. Cut budget counts one byte program or one whole erase operation.

## Requirements and contract
Use initialized objects and valid pointers to the documented buffer extents; calls are serialized. No dynamic allocation. Review module.h for the public API and main.c for boundary and reference tests.

## Complexity
O(SLOT) time.

## Build and verify
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise
./exercise
```

Host simulation only; no physical flash timing or power-loss guarantees.
