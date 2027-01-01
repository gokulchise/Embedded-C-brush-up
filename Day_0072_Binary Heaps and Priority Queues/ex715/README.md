# Exercise 715 — Cancellation at a known heap index

## Practical question
Delete arbitrary pending events; repair heap in either direction.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
O(log N) at known current index.

## Recorded output
```text
8 cancellation positions: PASS
```
