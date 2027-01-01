# Exercise 972 — Timeout-aware length-prefixed frame collector

## Practical question
Recognize sync 0xA5, a length 1..8, then that many payload bytes. A gap of five ticks resets an incomplete frame; current byte is reconsidered as potential sync. Output borrowed until next call. No checksum; length framing alone cannot detect corrupted payload.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(1) per byte; timeout measured between observed bytes.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
