# Exercise 710 — Bottom-up heap construction

## Practical question
Heapify all ternary arrays of length six; check extraction against descending order.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
O(N) heapify; O(N log N) full extraction.

## Recorded output
```text
729 bulk heaps: PASS
```
