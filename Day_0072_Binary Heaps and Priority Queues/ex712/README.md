# Exercise 712 — Bounded top-K stream selection

## Practical question
Retain three smallest integer measurements by replacing max root.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
O(N log K) time; O(K) logical storage, fixed CAP in example.

## Recorded output
```text
729 top-3 streams: PASS
```
