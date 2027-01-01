# Exercise 968 — Checked serialization cursor

## Practical question
Write a tag and a 16-bit big-endian value into a caller buffer. Validate remaining capacity before modifying bytes or cursor. Capacity and offset are in bytes.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(1) per record.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
