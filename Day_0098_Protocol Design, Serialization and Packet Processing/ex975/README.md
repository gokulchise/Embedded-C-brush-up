# Exercise 975 — Versioned CRC-protected telemetry frame

## Practical question
Encode/decode fixed seven-byte telemetry: version 1, sensor ID 0..3, sequence, 12-bit ADC high and low bytes, CRC16 high and low bytes. CRC-16/CCITT-FALSE over first five bytes. Reject invalid length, version, sensor ID, range or CRC. No overlap.

## Implementation
Read `module.h` for the interface, `module.c` for the solution and `main.c` for the reference tests. All state objects must be initialized before use. Caller-owned buffers must have the documented capacity and must not overlap unless specified. Single-context host model; no actual peripheral access.

## Complexity
O(1) for seven-byte frame.

## Run
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

## Verification
See `output.txt`. Keep assertions enabled.
