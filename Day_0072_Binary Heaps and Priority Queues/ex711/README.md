# Exercise 711 — Stable tie-breaking and sequence exhaustion

## Practical question
Preserve admission order for equal priorities; reject exhausted sequence without mutation.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
O(log N) push/pop. Sequence resets only under external safe empty-queue policy.

## Recorded output
```text
16 equal-priority events; sequence exhaustion: PASS
```
