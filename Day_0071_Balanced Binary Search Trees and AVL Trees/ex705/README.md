# Exercise 705 — AVL ceiling and half-open range count

## Practical question
Find smallest key >= query and count keys in [lo,hi).

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
O(log N) per query.

## Recorded output
```text
31 ceiling queries; 496 intervals: PASS
```
