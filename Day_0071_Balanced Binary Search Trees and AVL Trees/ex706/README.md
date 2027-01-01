# Exercise 706 — Capstone: dynamic sensor threshold registry

## Practical question
Maintain unique thresholds with insertion, deletion, rank and select; compare with membership array over all six-step histories of four keys and two operations.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
Lookup, rank, select and delete O(log N); insertion O(CAP + log N) due to pool scan.

## Recorded output
```text
262144 histories; 1572864 registry states: PASS
```
