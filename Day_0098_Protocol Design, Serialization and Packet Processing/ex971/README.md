# Exercise 971 — Bounded COBS codec

## Practical question
Encode up to 16 bytes using Consistent Overhead Byte Stuffing, without frame delimiter. Encoded body has no zero bytes. Decode with transactional output; reject malformed codes, embedded zero bytes and insufficient capacity. Non-overlapping buffers.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(N) time, fixed scratch storage.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
