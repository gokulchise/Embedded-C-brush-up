# Exercise 970 — Transactional TLV configuration decoder

## Practical question
Parse tag-length-value records. Tag 1 is a two-byte threshold (0..4095), tag 2 is a one-byte enable flag (0/1). Skip well-formed unknown tags; reject duplicates of known tags, malformed lengths and invalid values. Commit only after entire message validates.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(N) input bytes.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
