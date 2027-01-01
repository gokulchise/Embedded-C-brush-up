# Exercise 709 — Heap extraction and sift-down

## Practical question
Drain priorities in descending order and preserve output on empty.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
O(log N).

## Recorded output
```text
16 extractions; empty rollback: PASS
```
