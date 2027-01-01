# Exercise 716 — Capstone: stable priority event dispatcher

## Practical question
Compare priority heap against independent unsorted FIFO reference across every eight-event history of low push, high push and pop; enforce capacity 4 in test policy.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
O(log N) enqueue/dequeue, O(1) peek. Serialized use only; no starvation or hard real-time guarantees.

## Recorded output
```text
6561 histories; 52488 dispatch states; physical full rejection: PASS
```
