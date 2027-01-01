# Exercise 701 — Independent AVL invariant checker

## Practical question
Detect corrupted height, ordering and shared child links.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
O(CAP + N) time, O(CAP + H) auxiliary storage.

## Recorded output
```text
3 corrupted trees rejected: PASS
```
