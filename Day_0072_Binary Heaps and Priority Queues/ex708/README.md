# Exercise 708 — Heap insertion and sift-up

## Practical question
Insert increasing priorities, enforce full rejection and root maximum.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
O(log N).

## Recorded output
```text
16 pushes; full rejection: PASS
```
