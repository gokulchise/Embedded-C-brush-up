# Exercise 1116 — Distributed CAN sensor service capstone

## Practical question
Implement and verify the module.

## Requirements
Three nodes, IDs 0x180..0x182, payload [sequence,raw MSB,raw LSB], 12-bit raw, sequence forward 1..127 while fresh. Reject duplicates and malformed frames. After age >=10 ticks allow new sequence baseline. Expose fresh values only. Calls serialized; clock observed before full wrap.

## Complexity
O(1) time and auxiliary storage for the fixed-size interface.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
