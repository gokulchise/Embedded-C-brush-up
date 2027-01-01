# Exercise 984 — Transactional TLV configuration update

## Practical question
Parse tag 1 (two-byte threshold) and tag 2 (one-byte enable). Reject duplicate/unknown tags, invalid lengths and invalid values. Preserve original state on malformed input.

## Requirements and contract
Use initialized objects and valid pointers to the documented buffer extents; calls are serialized. No dynamic allocation. Review module.h for the public API and main.c for boundary and reference tests.

## Complexity
O(N) bytes.

## Build and verify
```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise
./exercise
```

Host simulation only; no physical flash timing or power-loss guarantees.
