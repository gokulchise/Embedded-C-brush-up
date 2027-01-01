# Exercise 714 — Priority update at a known heap index

## Practical question
Raise and lower priorities while preserving the heap property.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
O(log N) with known current index; lookup by ID is O(N) without an index map.

## Recorded output
```text
Raise, lower, invalid index: PASS
```
