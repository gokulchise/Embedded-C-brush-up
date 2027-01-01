# Exercise 713 — Heap-based sorted stream merge

## Practical question
Merge three descending sorted streams using a heap of stream heads.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
O(N log K) for K streams.

## Recorded output
```text
12 merged samples in descending order: PASS
```
