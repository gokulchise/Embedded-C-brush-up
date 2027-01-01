# Exercise 697 — Single right rotation

## Practical question
Build descending keys 30,20,10; confirm root 20 and preserved membership.

## Implementation
See complete standalone main.c. The shared implementation is included to permit isolated builds; focus on the test in main and its relevant helper functions. All objects are initialized; APIs require valid pointers and serialized access.

## Complexity
Rotation O(1); insertion uses O(CAP + H) including pool scan.

## Recorded output
```text
Right rotation: root=20; PASS
```
