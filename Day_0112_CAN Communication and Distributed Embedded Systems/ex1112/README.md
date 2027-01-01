# Exercise 1112 — CAN transmit priority queue

## Practical question
Implement and verify the module.

## Requirements
Bounded four-frame queue; lower identifier first, FIFO among equal IDs; reject full or malformed input.

## Complexity
O(N) dequeue, O(1) enqueue, four frame slots.

## Build and verification
`gcc -std=c11 -Wall -Wextra -Wpedantic module.c main.c -o exercise && ./exercise`

See `output.txt` for actual test results. Tests assume initialized objects, valid buffer extents, serialized access and bounded clock observation. Host model only.
