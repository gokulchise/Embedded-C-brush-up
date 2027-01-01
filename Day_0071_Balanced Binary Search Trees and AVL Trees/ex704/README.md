# Exercise 704 — Order-statistic selection

## Practical question
Return zero-based kth smallest key, reject invalid ranks without changing output.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
O(log N).

## Recorded output
```text
32 order statistics and invalid ranks: PASS
```
