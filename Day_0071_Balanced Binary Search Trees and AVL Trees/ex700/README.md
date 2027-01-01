# Exercise 700 — Fixed-capacity AVL insertion

## Practical question
Insert 32 sorted keys, reject duplicates and full insertions.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
Search O(log N), insertion O(CAP + log N) with linear free-slot scan.

## Recorded output
```text
32 sorted insertions; height=6; full and duplicate rejected: PASS
```
