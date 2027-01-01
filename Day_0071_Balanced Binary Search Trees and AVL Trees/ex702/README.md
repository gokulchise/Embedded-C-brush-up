# Exercise 702 — AVL deletion and slot reuse

## Practical question
Remove alternating keys, check balancing and reuse freed slots.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
Deletion O(log N), insertion O(CAP + log N). Node identity is not preserved by two-child deletion.

## Recorded output
```text
16 deletions, 16 reused slots: PASS
```
