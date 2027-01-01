# Exercise 665 — Stack using a preallocated linked pool

## Practical question
Implement a LIFO stack with index links and free-list recycling. No heap allocation.

## Complexity
O(1) push/pop; O(CAP) storage.

## Complete solution
See main.c. Compile with assertions enabled. Calls are serialized; input pointers must designate valid objects.

## Recorded verification output
```text
256 histories; 2048 pool invariant checks: PASS
```
